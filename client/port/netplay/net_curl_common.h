/* net_curl_common.h - what the web requests and the WebSocket on Linux share (net_http_curl.cpp, net_ws_curl.cpp). */
#ifndef PORT_NETPLAY_NET_CURL_COMMON_H
#define PORT_NETPLAY_NET_CURL_COMMON_H

#include <curl/curl.h>
#include <openssl/crypto.h>
#include <unistd.h>

#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <mutex>
#include <string>
#include <utility>

namespace netcurl {

inline CURLcode EnsureCurlInit() {
    static CURLcode init_rc = CURLE_FAILED_INIT;
    static std::once_flag once;
    std::call_once(once, [] {
        // OpenSSL would tidy up at the end of the program, before our own threads have stopped: a player who quits while the game
        // connects would crash it. The system takes the memory back anyway.
        // And no settings from the PC's openssl.cnf: they can name code to load, and what they ask for may not be built in here.
        // This has to come before anything else that starts OpenSSL: the first call decides both.
        OPENSSL_init_crypto(OPENSSL_INIT_NO_ATEXIT | OPENSSL_INIT_NO_LOAD_CONFIG, nullptr);
        init_rc = curl_global_init(CURL_GLOBAL_DEFAULT);
    });
    return init_rc;
}

// The system's list of trusted certificates; "" leaves libcurl's own setting. Never a way to trust less.
// Never destroyed: a thread can still be connecting when the program ends.
inline const std::string &SystemCaFile() {
    static const std::string &found = *new std::string([] {
        const char *named = std::getenv("SSL_CERT_FILE"); // what OpenSSL itself reads
        if (named && *named) return std::string(named);
#if LIBCURL_VERSION_NUM >= 0x075400
        if (CURL *h = curl_easy_init()) {
            char *built_in = nullptr;
            curl_easy_getinfo(h, CURLINFO_CAINFO, &built_in);
            const bool readable = built_in && access(built_in, R_OK) == 0;
            curl_easy_cleanup(h);
            if (readable) return std::string();
        }
#endif
        for (const char *file : {"/etc/ssl/certs/ca-certificates.crt", // Debian, Ubuntu, Arch, SteamOS
                                 "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem", // Fedora
                                 "/etc/pki/tls/certs/ca-bundle.crt",   // Fedora before it moved
                                 "/etc/ssl/ca-bundle.pem",             // openSUSE
                                 "/etc/ssl/cert.pem"}) {               // Alpine
            if (access(file, R_OK) == 0) return std::string(file);
        }
        return std::string();
    }());
    return found;
}

struct CurlUrl {
    CURLU *u = nullptr;
    CurlUrl() : u(curl_url()) {}
    ~CurlUrl() {
        if (u) curl_url_cleanup(u);
    }
    CurlUrl(const CurlUrl &) = delete;
    CurlUrl &operator=(const CurlUrl &) = delete;
};

inline std::string AsciiLower(std::string s) {
    for (char &c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

inline bool StartsWithIgnoreCase(const std::string &s, const char *prefix) {
    for (size_t i = 0; prefix[i] != '\0'; ++i) {
        if (i >= s.size()) return false;
        if (std::tolower(static_cast<unsigned char>(s[i])) !=
            std::tolower(static_cast<unsigned char>(prefix[i]))) {
            return false;
        }
    }
    return true;
}

inline bool HasControlChars(const std::string &s) {
    for (unsigned char c : s) {
        if (c == '\r' || c == '\n' || c == '\0') return true;
    }
    return false;
}

inline bool GetUrlPart(CURLU *u, CURLUPart part, unsigned int flags, std::string &out) {
    char *raw = nullptr;
    const CURLUcode rc = curl_url_get(u, part, &raw, flags);
    if (rc != CURLUE_OK || !raw) {
        if (raw) curl_free(raw);
        out.clear();
        return false;
    }
    out.assign(raw);
    curl_free(raw);
    return true;
}

} // namespace netcurl

#endif
