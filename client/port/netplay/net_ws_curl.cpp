/*
 * net_ws_curl.cpp - libcurl WebSocket client for Linux.
 *
 * Matches sloppi_client.cpp and rmgk_lobby.cpp's WinHTTP WebSocket behavior:
 *   - Uses CURLOPT_CONNECT_ONLY = 2L for the HTTP(S) -> WebSocket upgrade, then
 *     curl_ws_recv / curl_ws_send driven by a dedicated worker thread using poll()
 *     on the active socket and an eventfd wakeup descriptor.
 *   - Timeouts: 5 s to connect (CURLOPT_CONNECTTIMEOUT_MS = 5000L), 10 s more
 *     for the upgrade response (CURLOPT_LOW_SPEED_LIMIT = 1L with
 *     CURLOPT_LOW_SPEED_TIME = 10L and CURLOPT_TIMEOUT_MS = 15000L during the
 *     handshake, cleared once upgraded so idle connections do not time out).
 *     TCP keepalive is enabled.
 *   - TLS: CURLOPT_SSL_VERIFYPEER = 1L and CURLOPT_SSL_VERIFYHOST = 2L are
 *     always set. `test_ca_cert_path` (for tests only) sets CURLOPT_CAINFO and
 *     clears CURLOPT_CAPATH so only that PEM file is trusted.
 *   - Privacy: URLs, query strings, and tokens are stripped from error text.
 *   - Limits: a message over 64 MB closes the connection, and so do unread ones that
 *     reach that together: the game reads all the time, so then something is wrong.
 */
#ifdef SLOPPI_CURL // the Linux build with the online service. The game's build takes every file in this folder.

#include "net_ws.h"

#include "net_curl_common.h"

#include <curl/curl.h>
#include <poll.h>
#include <sys/eventfd.h>
#include <unistd.h>

#include <atomic>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

using namespace netcurl;

constexpr size_t kMaxMessageBytes = 64u * 1024u * 1024u;
constexpr size_t kRecvChunkBytes = 16384u;
constexpr long kConnectTimeoutMs = 5000L;
constexpr long kUpgradeLowSpeedTimeSec = 10L;
constexpr long kHandshakeTotalTimeoutMs = 15000L;
constexpr int kCloseFlushMs = 2000;

bool BuildWsUrl(const std::string &input_url,
                std::string &ws_url_out,
                std::string &query_out,
                std::string &error) {
    ws_url_out.clear();
    query_out.clear();

    if (HasControlChars(input_url) ||
        (!StartsWithIgnoreCase(input_url, "ws://") &&
         !StartsWithIgnoreCase(input_url, "wss://") &&
         !StartsWithIgnoreCase(input_url, "http://") &&
         !StartsWithIgnoreCase(input_url, "https://"))) {
        error = "Invalid WebSocket URL";
        return false;
    }

    CurlUrl cu;
    if (!cu.u || curl_url_set(cu.u, CURLUPART_URL, input_url.c_str(), 0) != CURLUE_OK) {
        error = "Invalid WebSocket URL";
        return false;
    }

    std::string scheme;
    std::string host;
    if (!GetUrlPart(cu.u, CURLUPART_SCHEME, 0, scheme) ||
        !GetUrlPart(cu.u, CURLUPART_HOST, 0, host) || host.empty()) {
        error = "Invalid WebSocket URL";
        return false;
    }

    scheme = AsciiLower(std::move(scheme));
    if (scheme == "http") {
        if (curl_url_set(cu.u, CURLUPART_SCHEME, "ws", 0) != CURLUE_OK) {
            error = "Invalid WebSocket URL";
            return false;
        }
    } else if (scheme == "https") {
        if (curl_url_set(cu.u, CURLUPART_SCHEME, "wss", 0) != CURLUE_OK) {
            error = "Invalid WebSocket URL";
            return false;
        }
    } else if (scheme != "ws" && scheme != "wss") {
        error = "Unsupported URL scheme";
        return false;
    }

    // WebSocket URIs must not carry a fragment.
    curl_url_set(cu.u, CURLUPART_FRAGMENT, nullptr, 0);
    (void)GetUrlPart(cu.u, CURLUPART_QUERY, 0, query_out);

    if (!GetUrlPart(cu.u, CURLUPART_URL, 0, ws_url_out)) {
        error = "Invalid WebSocket URL";
        return false;
    }
    return true;
}

void RedactAll(std::string &msg, const std::string &needle, const char *replacement) {
    if (needle.empty()) return;
    const size_t rep_len = std::char_traits<char>::length(replacement);
    size_t pos = 0;
    while ((pos = msg.find(needle, pos)) != std::string::npos) {
        msg.replace(pos, needle.size(), replacement);
        pos += rep_len;
    }
}

std::string SanitizeError(std::string msg,
                          const std::string &raw_url,
                          const std::string &ws_url,
                          const std::string &query) {
    RedactAll(msg, raw_url, "[REDACTED_URL]");
    RedactAll(msg, ws_url, "[REDACTED_URL]");
    if (query.size() >= 4) {
        RedactAll(msg, query, "[REDACTED]");
    }

    // Redact individual query values (e.g. sign-in tokens) if they appear alone.
    size_t qpos = 0;
    while (qpos < query.size()) {
        size_t amp = query.find('&', qpos);
        if (amp == std::string::npos) amp = query.size();
        const std::string pair = query.substr(qpos, amp - qpos);
        const size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            const std::string key = AsciiLower(pair.substr(0, eq));
            const std::string val = pair.substr(eq + 1);
            const bool sensitive_key = (key == "token" || key == "auth" || key == "secret" || key == "key");
            if ((sensitive_key && val.size() >= 2) || val.size() >= 6) {
                RedactAll(msg, val, "[REDACTED]");
            }
        }
        qpos = amp + 1;
    }

    // Strip any scheme://... URL tokens that libcurl may include.
    for (const char *scheme : {"wss://", "ws://", "https://", "http://"}) {
        size_t pos = 0;
        while (pos < msg.size()) {
            if (StartsWithIgnoreCase(msg.substr(pos), scheme)) {
                size_t end = pos;
                while (end < msg.size()) {
                    const char c = msg[end];
                    if (c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
                        c == '"' || c == '\'' || c == ')' || c == '>' || c == ',') {
                        break;
                    }
                    ++end;
                }
                msg.replace(pos, end - pos, "[REDACTED_URL]");
                pos += 14;
            } else {
                ++pos;
            }
        }
    }

    // Strip any remaining ?query substrings.
    size_t i = 0;
    while (i < msg.size()) {
        if (msg[i] == '?') {
            size_t end = i;
            while (end < msg.size()) {
                const char c = msg[end];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
                    c == '"' || c == '\'' || c == ')' || c == '>' || c == ',') {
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

void DrainWakeFd(int fd) {
    if (fd < 0) return;
    uint64_t val = 0;
    for (;;) {
        const ssize_t rd = read(fd, &val, sizeof(val));
        if (rd < 0) {
            if (errno == EINTR) continue;
            break;
        }
        if (rd == 0) break;
    }
}

enum class RxMsgKind { None, Text, Binary };

struct RxState {
    RxMsgKind kind = RxMsgKind::None;
    size_t msg_bytes = 0;
    std::string accum;
};

struct OutFrame {
    std::string data;
    size_t offset = 0;
    unsigned int flags = CURLWS_TEXT;
};

bool FlushTx(CURL *h, std::deque<OutFrame> &tx_local, bool &send_blocked) {
    send_blocked = false;
    while (!tx_local.empty()) {
        OutFrame &f = tx_local.front();
        const char *ptr = f.data.empty() ? "" : (f.data.data() + f.offset);
        const size_t rem = f.data.size() - f.offset;
        size_t sent = 0;
        const CURLcode rc = curl_ws_send(h, ptr, rem, &sent, 0, f.flags);
        if (sent > 0 && sent <= rem) {
            f.offset += sent;
        }
        if (rc == CURLE_OK) {
            if (f.offset >= f.data.size()) {
                tx_local.pop_front();
                continue;
            }
            if (sent == 0) {
                send_blocked = true;
                return true;
            }
            continue;
        }
        if (rc == CURLE_AGAIN) {
            send_blocked = true;
            return true;
        }
        return false;
    }
    return true;
}

} // namespace

struct NetWs::Impl {
    std::mutex close_mu;
    std::mutex mu;
    std::condition_variable rx_cv;

    CURL *curl = nullptr;
    curl_socket_t sockfd = CURL_SOCKET_BAD;
    int wake_fd = -1;

    bool connected = false;
    bool closing = false;
    bool ended = true;
    std::atomic<bool> stop_requested{false};

    std::deque<std::string> tx_queue;
    std::deque<std::string> rx_queue;
    size_t rx_waiting = 0; // bytes in rx_queue
    std::thread io_thread;

    void CleanupHandles() {
        if (curl) {
            curl_easy_cleanup(curl);
            curl = nullptr;
        }
        sockfd = CURL_SOCKET_BAD;
        if (wake_fd >= 0) {
            close(wake_fd);
            wake_fd = -1;
        }
    }

    bool DrainRecv(CURL *h, std::vector<char> &rx_buf, RxState &rx) {
        for (;;) {
            if (stop_requested.load(std::memory_order_relaxed)) {
                return true;
            }
            size_t nread = 0;
            const struct curl_ws_frame *meta = nullptr;
            const CURLcode rc = curl_ws_recv(h, rx_buf.data(), rx_buf.size(), &nread, &meta);
            if (rc == CURLE_AGAIN) {
                return true;
            }
            if (rc != CURLE_OK || !meta) {
                return false;
            }
            if (meta->flags & CURLWS_CLOSE) {
                return false;
            }
            if (meta->flags & (CURLWS_PING | CURLWS_PONG)) {
                // libcurl replies to PING frames automatically; ignore control frames
                // without disturbing a fragmented data message in progress.
                continue;
            }
            if (rx.kind == RxMsgKind::None) {
                if (meta->flags & CURLWS_BINARY) {
                    rx.kind = RxMsgKind::Binary;
                } else if (meta->flags & CURLWS_TEXT) {
                    rx.kind = RxMsgKind::Text;
                } else {
                    return false;
                }
                rx.msg_bytes = 0;
                rx.accum.clear();
            }
            if (nread > kMaxMessageBytes - rx.msg_bytes) {
                return false;
            }
            rx.msg_bytes += nread;
            if (meta->bytesleft > 0 &&
                static_cast<uint64_t>(meta->bytesleft) > static_cast<uint64_t>(kMaxMessageBytes - rx.msg_bytes)) {
                return false;
            }
            if (rx.kind == RxMsgKind::Text && nread > 0) {
                rx.accum.append(rx_buf.data(), nread);
            }
            if (meta->bytesleft == 0 && (meta->flags & CURLWS_CONT) == 0) {
                if (rx.kind == RxMsgKind::Text) {
                    {
                        std::lock_guard<std::mutex> lk(mu);
                        if (rx.accum.size() > kMaxMessageBytes - rx_waiting) return false;
                        rx_waiting += rx.accum.size();
                        rx_queue.push_back(std::move(rx.accum));
                    }
                    rx_cv.notify_one();
                }
                rx.kind = RxMsgKind::None;
                rx.msg_bytes = 0;
                rx.accum.clear();
            }
        }
    }

    void IoLoop() {
        CURL *h = nullptr;
        curl_socket_t sfd = CURL_SOCKET_BAD;
        int wfd = -1;
        {
            std::lock_guard<std::mutex> lk(mu);
            h = curl;
            sfd = sockfd;
            wfd = wake_fd;
        }

        std::vector<char> rx_buf(kRecvChunkBytes);
        RxState rx;
        std::deque<OutFrame> tx_local;
        bool send_blocked = false;
        bool close_queued = false;
        bool has_close_deadline = false;
        std::chrono::steady_clock::time_point close_deadline{};

        for (;;) {
            DrainWakeFd(wfd);

            bool is_closing = false;
            {
                std::lock_guard<std::mutex> lk(mu);
                while (!tx_queue.empty()) {
                    tx_local.push_back(OutFrame{std::move(tx_queue.front()), 0, CURLWS_TEXT});
                    tx_queue.pop_front();
                }
                is_closing = closing;
            }

            if (is_closing) {
                if (!close_queued) {
                    tx_local.push_back(OutFrame{std::string(), 0, CURLWS_CLOSE});
                    close_queued = true;
                }
                if (!has_close_deadline) {
                    close_deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(kCloseFlushMs);
                    has_close_deadline = true;
                }
                if (!FlushTx(h, tx_local, send_blocked)) {
                    break;
                }
                if (tx_local.empty()) {
                    break;
                }
                const auto now = std::chrono::steady_clock::now();
                if (now >= close_deadline) {
                    break;
                }
                int timeout_ms = static_cast<int>(
                    std::chrono::duration_cast<std::chrono::milliseconds>(close_deadline - now).count());
                if (timeout_ms <= 0) {
                    timeout_ms = 1;
                }
                struct pollfd pfd{};
                pfd.fd = static_cast<int>(sfd);
                pfd.events = POLLOUT;
                const int prc = poll(&pfd, 1, timeout_ms);
                if (prc < 0) {
                    if (errno == EINTR) continue;
                    break;
                }
                if (prc == 0) {
                    break;
                }
                if (pfd.revents & (POLLERR | POLLNVAL)) {
                    break;
                }
                if ((pfd.revents & POLLHUP) && !(pfd.revents & POLLOUT)) {
                    break;
                }
                continue;
            }

            // Always receive until CURLE_AGAIN before poll() so TLS-buffered bytes are drained.
            if (!DrainRecv(h, rx_buf, rx)) {
                break;
            }

            {
                std::lock_guard<std::mutex> lk(mu);
                while (!tx_queue.empty()) {
                    tx_local.push_back(OutFrame{std::move(tx_queue.front()), 0, CURLWS_TEXT});
                    tx_queue.pop_front();
                }
                if (closing) {
                    continue;
                }
            }

            if (!FlushTx(h, tx_local, send_blocked)) {
                break;
            }

            {
                std::lock_guard<std::mutex> lk(mu);
                if (closing || !tx_queue.empty()) {
                    continue;
                }
            }

            struct pollfd fds[2]{};
            fds[0].fd = static_cast<int>(sfd);
            fds[0].events = static_cast<short>(POLLIN | (send_blocked ? POLLOUT : 0));
            fds[1].fd = wfd;
            fds[1].events = POLLIN;

            const int prc = poll(fds, 2, -1);
            if (prc < 0) {
                if (errno == EINTR) continue;
                break;
            }

            if (fds[0].revents & (POLLERR | POLLNVAL)) {
                (void)DrainRecv(h, rx_buf, rx);
                break;
            }
            if ((fds[0].revents & POLLHUP) && !(fds[0].revents & POLLIN)) {
                (void)DrainRecv(h, rx_buf, rx);
                break;
            }
        }

        {
            std::lock_guard<std::mutex> lk(mu);
            connected = false;
            ended = true;
            curl = nullptr;
            sockfd = CURL_SOCKET_BAD;
        }
        if (h) {
            curl_easy_cleanup(h);
        }
        rx_cv.notify_all();
    }
};

NetWs::NetWs() : impl_(std::make_unique<Impl>()) {}

NetWs::~NetWs() {
    Close();
}

bool NetWs::Connect(const std::string &url,
                    const char *user_agent,
                    std::string &error,
                    const std::string &test_ca_cert_path) {
    error.clear();
    Close();

    if (EnsureCurlInit() != CURLE_OK) {
        error = "libcurl initialization failed";
        return false;
    }
    if (user_agent && HasControlChars(user_agent)) {
        error = "Invalid user agent";
        return false;
    }
    if (!test_ca_cert_path.empty() && access(test_ca_cert_path.c_str(), R_OK) != 0) {
        error = "Test CA certificate file is not readable";
        return false;
    }

    std::string ws_url;
    std::string query;
    if (!BuildWsUrl(url, ws_url, query, error)) {
        error = SanitizeError(std::move(error), url, ws_url, query);
        return false;
    }

    const int efd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    if (efd < 0) {
        error = "Failed to create wakeup descriptor";
        return false;
    }

    CURL *h = curl_easy_init();
    if (!h) {
        close(efd);
        error = "libcurl easy init failed";
        return false;
    }

    char errbuf[CURL_ERROR_SIZE] = {};
    curl_easy_setopt(h, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(h, CURLOPT_ERRORBUFFER, errbuf);
    if (user_agent && *user_agent) {
        curl_easy_setopt(h, CURLOPT_USERAGENT, user_agent);
    }
    curl_easy_setopt(h, CURLOPT_URL, ws_url.c_str());

    // http/https/ws/wss only (normalized to ws/wss), and no redirects.
    curl_easy_setopt(h, CURLOPT_PROTOCOLS_STR, "ws,wss");
    curl_easy_setopt(h, CURLOPT_FOLLOWLOCATION, 0L);

    // Certificates and host names are always verified.
    curl_easy_setopt(h, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(h, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(h, CURLOPT_PROXY_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(h, CURLOPT_PROXY_SSL_VERIFYHOST, 2L);
    if (!test_ca_cert_path.empty()) {
        curl_easy_setopt(h, CURLOPT_CAINFO, test_ca_cert_path.c_str());
        curl_easy_setopt(h, CURLOPT_CAPATH, nullptr);
    } else if (!SystemCaFile().empty()) {
        curl_easy_setopt(h, CURLOPT_CAINFO, SystemCaFile().c_str());
    }

    curl_easy_setopt(h, CURLOPT_CONNECTTIMEOUT_MS, kConnectTimeoutMs);
#if LIBCURL_VERSION_NUM >= 0x075700
    curl_easy_setopt(h, CURLOPT_QUICK_EXIT, 1L);
#endif
    curl_easy_setopt(h, CURLOPT_LOW_SPEED_LIMIT, 1L);
    curl_easy_setopt(h, CURLOPT_LOW_SPEED_TIME, kUpgradeLowSpeedTimeSec);
    curl_easy_setopt(h, CURLOPT_TIMEOUT_MS, kHandshakeTotalTimeoutMs);

    curl_easy_setopt(h, CURLOPT_TCP_KEEPALIVE, 1L);
    curl_easy_setopt(h, CURLOPT_CONNECT_ONLY, 2L);

    const CURLcode rc = curl_easy_perform(h);
    if (rc != CURLE_OK) {
        const std::string detail = errbuf[0] ? std::string(errbuf) : std::string(curl_easy_strerror(rc));
        error = SanitizeError("WebSocket connect failed: " + detail + " (curl " + std::to_string(static_cast<int>(rc)) + ")",
                              url, ws_url, query);
        curl_easy_cleanup(h);
        close(efd);
        return false;
    }

    long status = 0;
    curl_easy_getinfo(h, CURLINFO_RESPONSE_CODE, &status);
    if (status != 101L) {
        error = "WebSocket upgrade failed with HTTP status " + std::to_string(status);
        curl_easy_cleanup(h);
        close(efd);
        return false;
    }

    curl_socket_t sock = CURL_SOCKET_BAD;
    if (curl_easy_getinfo(h, CURLINFO_ACTIVESOCKET, &sock) != CURLE_OK || sock == CURL_SOCKET_BAD) {
        error = "WebSocket socket unavailable after upgrade";
        curl_easy_cleanup(h);
        close(efd);
        return false;
    }

    // No timeouts while idle after the upgrade completes.
    curl_easy_setopt(h, CURLOPT_TIMEOUT_MS, 0L);
    curl_easy_setopt(h, CURLOPT_LOW_SPEED_LIMIT, 0L);
    curl_easy_setopt(h, CURLOPT_LOW_SPEED_TIME, 0L);
    curl_easy_setopt(h, CURLOPT_ERRORBUFFER, nullptr);

    {
        std::lock_guard<std::mutex> lk(impl_->mu);
        impl_->curl = h;
        impl_->sockfd = sock;
        impl_->wake_fd = efd;
        impl_->tx_queue.clear();
        impl_->rx_queue.clear();
        impl_->rx_waiting = 0;
        impl_->connected = true;
        impl_->closing = false;
        impl_->ended = false;
        impl_->stop_requested.store(false, std::memory_order_relaxed);
    }

    Impl *impl_ptr = impl_.get();
    impl_->io_thread = std::thread([impl_ptr] { impl_ptr->IoLoop(); });
    return true;
}

bool NetWs::SendText(const std::string &text) {
    std::lock_guard<std::mutex> lk(impl_->mu);
    if (!impl_->connected || impl_->closing || impl_->ended) {
        return false;
    }
    impl_->tx_queue.push_back(text);
    if (impl_->wake_fd >= 0) {
        const uint64_t one = 1;
        const ssize_t wr = write(impl_->wake_fd, &one, sizeof(one));
        (void)wr;
    }
    return true;
}

bool NetWs::Receive(std::string &text) {
    text.clear();
    std::unique_lock<std::mutex> lk(impl_->mu);
    impl_->rx_cv.wait(lk, [this] {
        return impl_->closing || !impl_->rx_queue.empty() || impl_->ended;
    });
    if (impl_->closing || impl_->rx_queue.empty()) {
        return false;
    }
    text = std::move(impl_->rx_queue.front());
    impl_->rx_waiting -= text.size();
    impl_->rx_queue.pop_front();
    return true;
}

void NetWs::Close() {
    std::lock_guard<std::mutex> close_lk(impl_->close_mu);
    {
        std::lock_guard<std::mutex> lk(impl_->mu);
        impl_->closing = true;
        impl_->connected = false;
        impl_->stop_requested.store(true, std::memory_order_relaxed);
        if (impl_->wake_fd >= 0) {
            const uint64_t one = 1;
            const ssize_t wr = write(impl_->wake_fd, &one, sizeof(one));
            (void)wr;
        }
        impl_->rx_cv.notify_all();
    }
    if (impl_->io_thread.joinable()) {
        impl_->io_thread.join();
    }
    std::lock_guard<std::mutex> lk(impl_->mu);
    impl_->ended = true;
    impl_->tx_queue.clear();
    impl_->rx_queue.clear();
    impl_->rx_waiting = 0;
    impl_->CleanupHandles();
}

#endif // SLOPPI_CURL
