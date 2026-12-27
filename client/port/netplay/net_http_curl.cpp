/*
 * net_http_curl.cpp - libcurl implementation of HttpRequest.
 *
 * Matches sloppi_client.cpp's WinHTTP HttpRequest behavior:
 *   - Timeouts: WinHTTP sets 5 s resolve, 5 s connect, 10 s send, 10 s receive.
 *     libcurl combines DNS resolution and TCP/TLS connect into a single
 *     CURLOPT_CONNECTTIMEOUT_MS (set to 5000 ms), and has no separate per-call
 *     send/receive timers, so we use CURLOPT_LOW_SPEED_LIMIT=1 with
 *     CURLOPT_LOW_SPEED_TIME=10 (aborts if no data moves for 10 s).
 *   - TLS: CURLOPT_SSL_VERIFYPEER=1 and CURLOPT_SSL_VERIFYHOST=2 are always set
 *     and cannot be disabled. `test_ca_cert_path` (for tests only) sets
 *     CURLOPT_CAINFO and clears CURLOPT_CAPATH so only that PEM file is trusted.
 *   - Redirects: WinHTTP follows up to 10 redirects by default and blocks
 *     https -> http downgrades (WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP).
 *     We enforce http/https only and block https -> http downgrades. Another host or
 *     port never gets the sign-in token, the upload permission or a request body.
 *   - Name lookup: CURLOPT_QUICK_EXIT, or cleaning up would wait for a slow resolver
 *     long after the 5 s are over.
 *   - Certificates: the system's own list. A libcurl that we build ourselves does not know
 *     where that is, so the usual places are tried. If there is none, https fails.
 *   - Limits & privacy: Responses larger than 64 MB fail with an error. Error
 *     messages never include the bearer token or any URL query string.
 */
#ifdef SLOPPI_CURL // the Linux build with the online service. The game's build takes every file in this folder.

#include "net_http.h"

#include "net_curl_common.h"

#include <curl/curl.h>
#include <unistd.h>

#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <mutex>
#include <string>

namespace {

using namespace netcurl;

constexpr size_t kMaxResponseBytes = 64u * 1024u * 1024u;
constexpr int kMaxRedirects = 10;
constexpr long kConnectTimeoutMs = 5000L;
constexpr long kLowSpeedTimeSec = 10L;

struct CurlEasy {
    CURL *h = nullptr;
    curl_slist *headers = nullptr;
    char err[CURL_ERROR_SIZE] = {};
    CurlEasy() : h(curl_easy_init()) {}
    ~CurlEasy() {
        if (headers) curl_slist_free_all(headers);
        if (h) curl_easy_cleanup(h);
    }
    CurlEasy(const CurlEasy &) = delete;
    CurlEasy &operator=(const CurlEasy &) = delete;
};

bool IsValidMethod(const std::string &method) {
    if (method.empty()) return false;
    for (unsigned char c : method) {
        if (c <= 0x20 || c >= 0x7f) return false;
    }
    return true;
}

struct ParsedOriginUrl {
    std::string full_url;
    std::string scheme;
    std::string host;
    std::string port;
};

bool BuildInitialUrl(const std::string &base_url,
                     const std::string &path,
                     ParsedOriginUrl &out,
                     std::string &error) {
    if ((!StartsWithIgnoreCase(base_url, "http://") && !StartsWithIgnoreCase(base_url, "https://")) ||
        HasControlChars(base_url) || HasControlChars(path)) {
        error = "Invalid Sloppi server URL";
        return false;
    }
    CurlUrl cu;
    if (!cu.u || curl_url_set(cu.u, CURLUPART_URL, base_url.c_str(), 0) != CURLUE_OK) {
        error = "Invalid Sloppi server URL";
        return false;
    }
    std::string scheme;
    std::string host;
    if (!GetUrlPart(cu.u, CURLUPART_SCHEME, 0, scheme) ||
        !GetUrlPart(cu.u, CURLUPART_HOST, 0, host) || host.empty()) {
        error = "Invalid Sloppi server URL";
        return false;
    }
    scheme = AsciiLower(std::move(scheme));
    if (scheme != "http" && scheme != "https") {
        error = "Unsupported URL scheme";
        return false;
    }

    std::string base_path;
    (void)GetUrlPart(cu.u, CURLUPART_PATH, 0, base_path);
    while (!base_path.empty() && base_path.back() == '/') {
        base_path.pop_back();
    }

    // Replace base_url's path/query/fragment cleanly before applying `path` so
    // `path` (e.g. "//other") can never override scheme, host, or port.
    curl_url_set(cu.u, CURLUPART_PATH, "/", 0);
    curl_url_set(cu.u, CURLUPART_QUERY, nullptr, 0);
    curl_url_set(cu.u, CURLUPART_FRAGMENT, nullptr, 0);

    std::string joined;
    if (path.empty()) {
        joined = base_path.empty() ? "/" : base_path;
    } else if (path[0] == '/') {
        joined = base_path + path;
    } else if (path[0] == '?') {
        joined = (base_path.empty() ? "/" : base_path) + path;
    } else {
        joined = base_path + "/" + path;
    }

    const size_t hash_pos = joined.find('#');
    std::string before_frag = (hash_pos == std::string::npos) ? joined : joined.substr(0, hash_pos);
    const size_t q_pos = before_frag.find('?');
    std::string path_part = (q_pos == std::string::npos) ? before_frag : before_frag.substr(0, q_pos);
    if (path_part.empty()) path_part = "/";

    if (curl_url_set(cu.u, CURLUPART_PATH, path_part.c_str(), 0) != CURLUE_OK) {
        error = "Invalid request path";
        return false;
    }
    if (q_pos != std::string::npos) {
        const std::string query_part = before_frag.substr(q_pos + 1);
        if (curl_url_set(cu.u, CURLUPART_QUERY, query_part.c_str(), 0) != CURLUE_OK) {
            error = "Invalid request query";
            return false;
        }
    }
    if (hash_pos != std::string::npos) {
        const std::string frag_part = joined.substr(hash_pos + 1);
        if (curl_url_set(cu.u, CURLUPART_FRAGMENT, frag_part.c_str(), 0) != CURLUE_OK) {
            error = "Invalid request fragment";
            return false;
        }
    }

    if (!GetUrlPart(cu.u, CURLUPART_URL, 0, out.full_url) ||
        !GetUrlPart(cu.u, CURLUPART_SCHEME, 0, out.scheme) ||
        !GetUrlPart(cu.u, CURLUPART_HOST, 0, out.host) ||
        !GetUrlPart(cu.u, CURLUPART_PORT, CURLU_DEFAULT_PORT, out.port)) {
        error = "Invalid Sloppi server URL";
        return false;
    }
    out.scheme = AsciiLower(std::move(out.scheme));
    out.host = AsciiLower(std::move(out.host));
    return true;
}

bool ResolveRedirectUrl(const std::string &current_url,
                        const std::string &location,
                        ParsedOriginUrl &out,
                        std::string &error) {
    if (location.empty() || HasControlChars(location)) {
        error = "Invalid redirect location";
        return false;
    }
    CurlUrl cu;
    if (!cu.u ||
        curl_url_set(cu.u, CURLUPART_URL, current_url.c_str(), 0) != CURLUE_OK ||
        curl_url_set(cu.u, CURLUPART_URL, location.c_str(), CURLU_NON_SUPPORT_SCHEME) != CURLUE_OK) {
        error = "Invalid redirect URL";
        return false;
    }
    if (!GetUrlPart(cu.u, CURLUPART_SCHEME, 0, out.scheme)) {
        error = "Invalid redirect URL";
        return false;
    }
    out.scheme = AsciiLower(std::move(out.scheme));
    if (out.scheme != "http" && out.scheme != "https") {
        error = "Redirect to unsupported URL scheme";
        return false;
    }
    if (!GetUrlPart(cu.u, CURLUPART_HOST, 0, out.host) || out.host.empty() ||
        !GetUrlPart(cu.u, CURLUPART_PORT, CURLU_DEFAULT_PORT, out.port) ||
        !GetUrlPart(cu.u, CURLUPART_URL, 0, out.full_url)) {
        error = "Invalid redirect URL";
        return false;
    }
    out.host = AsciiLower(std::move(out.host));
    return true;
}

std::string SanitizeError(std::string msg, const std::string &bearer_token) {
    if (!bearer_token.empty()) {
        size_t pos = 0;
        while ((pos = msg.find(bearer_token, pos)) != std::string::npos) {
            msg.replace(pos, bearer_token.size(), "[REDACTED]");
            pos += 10;
        }
    }
    // Strip any query/fragment attached to URLs or paths in error text.
    size_t i = 0;
    while (i < msg.size()) {
        if (msg[i] == '?') {
            size_t end = i;
            while (end < msg.size()) {
                const char c = msg[end];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
                    c == '"' || c == '\'' || c == ')' || c == '>') {
                    break;
                }
                ++end;
            }
            msg.erase(i, end - i);
            continue;
        }
        ++i;
    }
    return msg;
}

struct TransferState {
    std::string body;
    std::string location;
    bool overflow = false;
    CURL *h = nullptr;
    const HttpSink *sink = nullptr;
};

size_t WriteCallback(char *ptr, size_t size, size_t nmemb, void *userdata) {
    auto *state = static_cast<TransferState *>(userdata);
    if (size != 0 && nmemb > (std::numeric_limits<size_t>::max)() / size) {
        state->overflow = true;
        return 0;
    }
    const size_t total = size * nmemb;
    if (total == 0) return 0;
    long status = 0;
    if (*state->sink && curl_easy_getinfo(state->h, CURLINFO_RESPONSE_CODE, &status) == CURLE_OK && status == 200) {
        return (*state->sink)(ptr, total) ? total : 0;
    }
    if (state->body.size() > kMaxResponseBytes || total > kMaxResponseBytes - state->body.size()) {
        state->overflow = true;
        return 0;
    }
    state->body.append(ptr, total);
    return total;
}

size_t HeaderCallback(char *buffer, size_t size, size_t nitems, void *userdata) {
    auto *state = static_cast<TransferState *>(userdata);
    const size_t total = size * nitems;
    std::string line(buffer, total);
    constexpr const char kLocationPrefix[] = "location:";
    if (StartsWithIgnoreCase(line, kLocationPrefix)) {
        std::string val = line.substr(sizeof(kLocationPrefix) - 1);
        while (!val.empty() && (val.back() == '\r' || val.back() == '\n' ||
                                val.back() == ' ' || val.back() == '\t')) {
            val.pop_back();
        }
        size_t start = 0;
        while (start < val.size() && (val[start] == ' ' || val[start] == '\t')) {
            ++start;
        }
        state->location = val.substr(start);
    }
    return total;
}

bool AppendHeader(CurlEasy &e, const std::string &line) {
    curl_slist *next = curl_slist_append(e.headers, line.c_str());
    if (!next) return false;
    e.headers = next;
    return true;
}

} // namespace

HttpResp HttpRequest(const std::string &base_url,
                     const std::string &method,
                     const std::string &path,
                     const std::string &bearer_token,
                     const std::string &content_type,
                     const std::string &body_bytes,
                     const std::string &permission,
                     const std::string &test_ca_cert_path,
                     const HttpSink &sink) {
    HttpResp res;
    if (EnsureCurlInit() != CURLE_OK) {
        res.error = "libcurl initialization failed";
        return res;
    }
    if (!IsValidMethod(method)) {
        res.error = "Invalid HTTP method";
        return res;
    }
    if (HasControlChars(content_type) || HasControlChars(bearer_token) || HasControlChars(permission)) {
        res.error = "Invalid HTTP header value";
        return res;
    }
    if (!test_ca_cert_path.empty() && access(test_ca_cert_path.c_str(), R_OK) != 0) {
        res.error = "Test CA certificate file is not readable";
        return res;
    }

    ParsedOriginUrl orig;
    if (!BuildInitialUrl(base_url, path, orig, res.error)) {
        res.error = SanitizeError(std::move(res.error), bearer_token);
        return res;
    }

    ParsedOriginUrl current = orig;
    std::string cur_method = method;
    std::string cur_token = bearer_token;
    std::string cur_permission = permission;
    std::string cur_content_type = content_type;
    std::string cur_body = body_bytes;

    for (int hop = 0;; ++hop) {
        CurlEasy e;
        if (!e.h) {
            res.error = "libcurl easy init failed";
            return res;
        }

        TransferState state;
        state.h = e.h;
        state.sink = &sink;
        curl_easy_setopt(e.h, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(e.h, CURLOPT_ERRORBUFFER, e.err);
        curl_easy_setopt(e.h, CURLOPT_USERAGENT, "SloppiClient/0.1");
        curl_easy_setopt(e.h, CURLOPT_URL, current.full_url.c_str());

#if LIBCURL_VERSION_NUM >= 0x075500
        curl_easy_setopt(e.h, CURLOPT_PROTOCOLS_STR, "http,https");
#else
        curl_easy_setopt(e.h, CURLOPT_PROTOCOLS, static_cast<long>(CURLPROTO_HTTP | CURLPROTO_HTTPS));
#endif
        curl_easy_setopt(e.h, CURLOPT_FOLLOWLOCATION, 0L);

        // Certificates and host names are always verified.
        curl_easy_setopt(e.h, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(e.h, CURLOPT_SSL_VERIFYHOST, 2L);
        curl_easy_setopt(e.h, CURLOPT_PROXY_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(e.h, CURLOPT_PROXY_SSL_VERIFYHOST, 2L);
        if (!test_ca_cert_path.empty()) {
            curl_easy_setopt(e.h, CURLOPT_CAINFO, test_ca_cert_path.c_str());
            curl_easy_setopt(e.h, CURLOPT_CAPATH, nullptr);
        } else if (!SystemCaFile().empty()) {
            curl_easy_setopt(e.h, CURLOPT_CAINFO, SystemCaFile().c_str());
        }

        curl_easy_setopt(e.h, CURLOPT_CONNECTTIMEOUT_MS, kConnectTimeoutMs);
#if LIBCURL_VERSION_NUM >= 0x075700
        curl_easy_setopt(e.h, CURLOPT_QUICK_EXIT, 1L);
#endif
        curl_easy_setopt(e.h, CURLOPT_LOW_SPEED_LIMIT, 1L);
        curl_easy_setopt(e.h, CURLOPT_LOW_SPEED_TIME, kLowSpeedTimeSec);

        curl_easy_setopt(e.h, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(e.h, CURLOPT_WRITEDATA, &state);
        curl_easy_setopt(e.h, CURLOPT_HEADERFUNCTION, HeaderCallback);
        curl_easy_setopt(e.h, CURLOPT_HEADERDATA, &state);

        bool headers_ok = true;
        if (!cur_content_type.empty()) {
            headers_ok = headers_ok && AppendHeader(e, "Content-Type: " + cur_content_type);
        } else {
            // Suppress libcurl's default application/x-www-form-urlencoded on POST.
            headers_ok = headers_ok && AppendHeader(e, "Content-Type:");
        }
        if (!cur_token.empty()) {
            headers_ok = headers_ok && AppendHeader(e, "Authorization: Bearer " + cur_token);
        }
        if (!cur_permission.empty()) {
            headers_ok = headers_ok && AppendHeader(e, "X-Sloppi-Permission: " + cur_permission);
        }
        headers_ok = headers_ok && AppendHeader(e, "Expect:");
        if (!headers_ok) {
            res.error = "Out of memory building HTTP headers";
            return res;
        }
        curl_easy_setopt(e.h, CURLOPT_HTTPHEADER, e.headers);

        if (cur_method == "HEAD") {
            curl_easy_setopt(e.h, CURLOPT_NOBODY, 1L);
        } else if (cur_method == "GET" && cur_body.empty()) {
            curl_easy_setopt(e.h, CURLOPT_HTTPGET, 1L);
        } else {
            curl_easy_setopt(e.h, CURLOPT_POSTFIELDS, cur_body.empty() ? "" : cur_body.data());
            curl_easy_setopt(e.h, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(cur_body.size()));
            curl_easy_setopt(e.h, CURLOPT_CUSTOMREQUEST, cur_method.c_str());
        }

        const CURLcode rc = curl_easy_perform(e.h);
        if (state.overflow) {
            res.status = 0;
            res.body.clear();
            res.error = "HTTP response exceeded 64 MB limit";
            return res;
        }
        if (rc != CURLE_OK) {
            res.status = 0;
            res.body.clear();
            const std::string detail = e.err[0] ? std::string(e.err) : std::string(curl_easy_strerror(rc));
            res.error = SanitizeError("HTTP request failed: " + detail + " (curl " + std::to_string(static_cast<int>(rc)) + ")",
                                      bearer_token);
            return res;
        }

        long status = 0;
        curl_easy_getinfo(e.h, CURLINFO_RESPONSE_CODE, &status);

        const bool is_redirect =
            (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) &&
            !state.location.empty();
        if (!is_redirect) {
            res.status = static_cast<int>(status);
            res.body = std::move(state.body);
            return res;
        }

        if (hop >= kMaxRedirects) {
            res.status = 0;
            res.body.clear();
            res.error = "Too many HTTP redirects";
            return res;
        }

        ParsedOriginUrl next;
        std::string redir_err;
        if (!ResolveRedirectUrl(current.full_url, state.location, next, redir_err)) {
            res.status = 0;
            res.body.clear();
            res.error = SanitizeError(std::move(redir_err), bearer_token);
            return res;
        }
        if (current.scheme == "https" && next.scheme == "http") {
            res.status = 0;
            res.body.clear();
            res.error = "HTTPS to HTTP redirect is not allowed";
            return res;
        }

        if (status == 301 || status == 302 || status == 303) {
            if (cur_method != "GET" && cur_method != "HEAD") {
                cur_method = "GET";
                cur_body.clear();
                cur_content_type.clear();
            }
        }

        // Another host or port gets nothing that belongs to the player: no token, no permission, and no body (a
        // sign-in code or a replay, which only a 307 or 308 would send again).
        if (next.host != orig.host || next.port != orig.port) {
            cur_token.clear();
            cur_permission.clear();
            if (!cur_body.empty()) {
                res.status = 0;
                res.body.clear();
                res.error = "Redirect of a request body to another host is not allowed";
                return res;
            }
        }
        current = std::move(next);
    }
}

#endif // SLOPPI_CURL
