#include "viewer_server.h"

#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iterator>
#include <list>
#include <random>
#include <string_view>
#include <system_error>
#include <vector>

namespace sloppi::viewer {
namespace {
#ifdef _WIN32
using Socket = SOCKET;
constexpr Socket kNone = INVALID_SOCKET;
constexpr int kSendFlags = 0;
void Close(Socket s) { closesocket(s); }
bool Later() { return WSAGetLastError() == WSAEWOULDBLOCK; }
int Poll(std::vector<pollfd> &on, int ms) { return WSAPoll(on.data(), (ULONG)on.size(), ms); }
bool NoWaiting(Socket s) {
    u_long yes = 1;
    SetHandleInformation(reinterpret_cast<HANDLE>(s), HANDLE_FLAG_INHERIT, 0); // programs that the game starts don't get it
    return ioctlsocket(s, FIONBIO, &yes) == 0;
}
void EndSending(Socket s) { shutdown(s, SD_SEND); }
#else
using Socket = int;
constexpr Socket kNone = -1;
#ifdef MSG_NOSIGNAL
constexpr int kSendFlags = MSG_NOSIGNAL; // a browser that goes away must not end the game
#else
constexpr int kSendFlags = 0;
#endif
void Close(Socket s) { close(s); }
bool Later() { return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR; }
int Poll(std::vector<pollfd> &on, int ms) { return poll(on.data(), (nfds_t)on.size(), ms); }
bool NoWaiting(Socket s) {
#ifdef SO_NOSIGPIPE
    int yes = 1;
    setsockopt(s, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof(yes));
#endif
    return fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK) == 0 && fcntl(s, F_SETFD, FD_CLOEXEC) == 0;
}
void EndSending(Socket s) { shutdown(s, SHUT_WR); }
#endif

constexpr size_t kLongestRequest = 8192, kPiece = 256 * 1024, kVisitors = 32;
constexpr uint64_t kPatienceMs = 15000; // without any progress
constexpr int kTurnMs = 200;            // how long Stop() may have to wait

constexpr const char *kHtml = "text/html; charset=utf-8", *kCss = "text/css; charset=utf-8", *kJs = "text/javascript; charset=utf-8",
                     *kWasm = "application/wasm", *kJson = "application/json", *kText = "text/plain; charset=utf-8", *kBytes = "application/octet-stream";

// Everything that the server gives out.
struct Entry {
    const char *folder, *name, *kind;
};
constexpr Entry kFiles[] = {
    {"page", "index.html", kHtml},       {"page", "page.css", kCss},          {"page", "page.mjs", kJs},
    {"page", "inputs.mjs", kJs},         {"page", "marks.mjs", kJs},          {"page", "match.mjs", kJs},
    {"page", "samples.mjs", kJs},        {"page", "tools.mjs", kJs},          {"engine", "game.html", kHtml},
    {"engine", "game.mjs", kJs},         {"engine", "game-frame.mjs", kJs},   {"engine", "gl-state.mjs", kJs},
    {"engine", "files.mjs", kJs},        {"engine", "made-up.mjs", kJs},      {"engine", "refused.mjs", kJs},
    {"wasm", "sloppi64.js", kJs},        {"wasm", "sloppi64.wasm", kWasm},    {"game", "Sloppi64.o2r", kBytes},
    {"game", "Sloppi64.o2r.recipe", kBytes}, {"game", "f3d.o2r", kBytes},     {"game", "config.yml", kBytes},
    {"game", "gamecontrollerdb.txt", kBytes},
};

const Entry *Listed(std::string_view address) {
    for (const Entry &e : kFiles) {
        const std::string_view folder = e.folder, name = e.name;
        if (address.size() == folder.size() + name.size() + 2 && address[0] == '/' && address.substr(1, folder.size()) == folder &&
            address[folder.size() + 1] == '/' && address.substr(folder.size() + 2) == name)
            return &e;
    }
    return nullptr;
}

// A name that needs no care in JSON, in an address or as a file name, and that only the game gives to its files.
bool IsReplayName(std::string_view name) {
    constexpr std::string_view head = "replay_", tail = ".slrp";
    if (name.size() <= head.size() + tail.size() || name.size() > 100 || name.substr(0, head.size()) != head ||
        name.substr(name.size() - tail.size()) != tail)
        return false;
    name = name.substr(head.size(), name.size() - head.size() - tail.size());
    return std::all_of(name.begin(), name.end(), [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '-' || c == '.'; });
}

// 128 bits as text. std::random_device asks the system's own generator with the compilers we use (rand_s, getrandom).
std::string Secret() {
    std::random_device random;
    std::string text;
    for (int i = 0; i < 4; ++i) {
        const uint32_t part = random();
        for (int k = 28; k >= 0; k -= 4) text += "0123456789abcdef"[(part >> k) & 15];
    }
    return text;
}

// Takes equally long wherever the first difference is.
bool Same(std::string_view a, std::string_view b) {
    if (a.size() != b.size() || a.empty()) return false;
    unsigned differ = 0;
    for (size_t i = 0; i < a.size(); ++i) differ |= (unsigned char)a[i] ^ (unsigned char)b[i];
    return differ == 0;
}

std::string_view Trim(std::string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
    return s;
}

// The values of one header line, whatever its case.
std::vector<std::string_view> Header(std::string_view request, std::string_view name) {
    std::vector<std::string_view> found;
    size_t at = request.find("\r\n");
    while (at != std::string_view::npos) {
        at += 2;
        const size_t end = request.find("\r\n", at);
        const std::string_view line = request.substr(at, end == std::string_view::npos ? end : end - at);
        if (line.size() > name.size() && line[name.size()] == ':' && std::equal(name.begin(), name.end(), line.begin(), [](char a, char b) {
                return a == (b >= 'A' && b <= 'Z' ? char(b + 32) : b);
            }))
            found.push_back(Trim(line.substr(name.size() + 1)));
        at = end;
    }
    return found;
}

bool HasCookie(std::string_view request, std::string_view name, std::string_view value) {
    for (std::string_view line : Header(request, "cookie")) {
        while (!line.empty()) {
            const size_t end = line.find(';');
            const std::string_view one = Trim(line.substr(0, end));
            if (one.size() > name.size() && one.substr(0, name.size()) == name && one[name.size()] == '=' && Same(one.substr(name.size() + 1), value))
                return true;
            line = end == std::string_view::npos ? std::string_view() : line.substr(end + 1);
        }
    }
    return false;
}

const char *Reason(int code) {
    switch (code) {
    case 200: return "OK";
    case 303: return "See Other";
    case 400: return "Bad Request";
    case 403: return "Forbidden";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    default: return "Request Header Fields Too Large";
    }
}
} // namespace

std::vector<Replay> ListReplays(const std::vector<std::filesystem::path> &folders) {
    namespace fs = std::filesystem;
    std::vector<Replay> list;
    std::error_code error;
    const auto file_now = fs::file_time_type::clock::now();
    const int64_t now = (int64_t)std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    for (const fs::path &folder : folders) {
        for (fs::directory_iterator at(folder, error), end; !error && at != end; at.increment(error)) {
            std::error_code no;
            if (at->symlink_status(no).type() != fs::file_type::regular) continue;
            const auto wide = at->path().filename().native(); // a name with other letters is none of ours, and may have no plain form
            if (std::any_of(wide.begin(), wide.end(), [](auto c) { return c <= 32 || c >= 127; })) continue;
            Replay r;
            r.name.assign(wide.begin(), wide.end());
            if (!IsReplayName(r.name) || std::any_of(list.begin(), list.end(), [&](const Replay &known) { return known.name == r.name; })) continue;
            r.path = at->path();
            r.size = at->file_size(no);
            const auto written = no ? file_now : at->last_write_time(no);
            if (no) continue;
            r.time = now - (int64_t)std::chrono::duration_cast<std::chrono::seconds>(file_now - written).count();
            list.push_back(std::move(r));
        }
    }
    std::sort(list.begin(), list.end(), [](const Replay &a, const Replay &b) { return a.time != b.time ? a.time > b.time : a.name < b.name; });
    if (list.size() > 500) list.resize(500);
    return list;
}

struct Server::Answer {
    int code = 200;
    const char *kind = kText;
    std::string body, more; // more: header lines
    std::filesystem::path file; // sent in place of the body
};

struct Server::Visitor {
    Socket socket = kNone;
    std::string in, out;
    std::ifstream file;
    uint64_t left = 0, since = 0; // bytes of the file to send; time of the last progress
    size_t sent = 0;
    enum { Asking, Sending, Leaving } state = Asking;
};

Server::Server(Folders folders, std::function<uint64_t()> now_ms, int first_port)
    : folders_(std::move(folders)), now_(std::move(now_ms)), first_port_(first_port) {
    if (!now_)
        now_ = [] {
            return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        };
}

Server::~Server() { Stop(); }

bool Server::Start() {
    if (running()) return true;
#ifdef _WIN32
    WSADATA unused;
    if (WSAStartup(MAKEWORD(2, 2), &unused) != 0) return false;
#endif
    for (const int port : {first_port_, 0}) { // 0: any free one
        const Socket s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        sockaddr_in at{};
        at.sin_family = AF_INET;
        at.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1: other computers can't reach it
        at.sin_port = htons((uint16_t)port);
        socklen_t size = sizeof(at);
#ifdef _WIN32
        const BOOL yes = TRUE; // else another program could take the same port over
        constexpr int option = SO_EXCLUSIVEADDRUSE;
#else
        const int yes = 1; // else the port stays taken for a minute after the game was closed. It doesn't let two programs listen
        constexpr int option = SO_REUSEADDR;
#endif
        const bool ok = s != kNone && NoWaiting(s) && setsockopt(s, SOL_SOCKET, option, reinterpret_cast<const char *>(&yes), sizeof(yes)) == 0 &&
                        bind(s, reinterpret_cast<sockaddr *>(&at), sizeof(at)) == 0 && listen(s, 16) == 0 &&
                        getsockname(s, reinterpret_cast<sockaddr *>(&at), &size) == 0;
        if (ok) {
            try {
                pass_ = Secret();
                listener_ = (intptr_t)s;
                port_ = ntohs(at.sin_port);
                stop_ = false;
                thread_ = std::thread([this] { Run(); });
                return true;
            } catch (const std::exception &) { // no random numbers or no thread
                port_ = 0;
                listener_ = -1;
            }
        }
        if (s != kNone) Close(s);
    }
#ifdef _WIN32
    WSACleanup();
#endif
    return false;
}

void Server::Stop() {
    if (!running()) return;
    stop_ = true;
    thread_.join();
    Close((Socket)listener_);
    listener_ = -1;
    port_ = 0;
    std::lock_guard<std::mutex> lock(mu_);
    key_.clear();
#ifdef _WIN32
    WSACleanup();
#endif
}

std::string Server::NewLink() {
    if (!running()) return "";
    std::lock_guard<std::mutex> lock(mu_);
    try {
        key_ = Secret();
    } catch (const std::exception &) {
        key_.clear();
        return "";
    }
    made_ = now_();
    return "http://127.0.0.1:" + std::to_string(port_) + "/open/" + key_;
}

bool Server::UseKey(const std::string &key) {
    std::lock_guard<std::mutex> lock(mu_);
    if (!Same(key, key_) || now_() - made_ > kLinkMs) return false;
    key_.clear();
    return true;
}

std::filesystem::path Server::Find(const std::string &address) const {
    if (address.compare(0, 8, "/replay/") == 0) {
        for (const Replay &r : ListReplays(folders_.replays))
            if (address.compare(8, std::string::npos, r.name) == 0) return r.path;
        return {};
    }
    const Entry *e = Listed(address);
    if (!e) return {};
    std::error_code none;
    const std::filesystem::path path = std::string_view(e->folder) == "game" ? (folders_.game_file ? folders_.game_file(e->name) : std::filesystem::path())
                                                                             : folders_.web / e->folder / e->name;
    return !path.empty() && std::filesystem::is_regular_file(path, none) ? path : std::filesystem::path();
}

bool Server::Complete() const {
    return std::all_of(std::begin(kFiles), std::end(kFiles), [this](const Entry &e) { return !Find(std::string("/") + e.folder + "/" + e.name).empty(); });
}

// What the page has to know before it starts: is the game there, and whose replays does the engine play (engine.json of web/build.py).
std::string Server::About() const {
    std::string id = "null", text;
    std::ifstream in(folders_.web / "wasm" / "engine.json", std::ios::binary);
    if (in) {
        text.resize(4096);
        in.read(text.data(), (std::streamsize)text.size());
        text.resize((size_t)in.gcount());
        size_t at = text.find("\"playId\"");
        if (at != std::string::npos) at = text.find_first_not_of(" \t\r\n:", at + 8);
        if (at != std::string::npos && text[at] == '"' && text.find_first_not_of("0123456789abcdef", at + 1) == at + 9 && text[at + 9] == '"')
            id = text.substr(at, 10);
    }
    std::string where;
    for (const char c : folders_.where) where += c == '\\' || c == '"' ? std::string("\\") + c : std::string(1, c);
    return std::string("{\"game\":") + (Complete() ? "true" : "false") + ",\"playId\":" + id + ",\"folder\":\"" + where + "\"}";
}

std::string Server::Replays() const {
    std::string text = "[";
    for (const Replay &r : ListReplays(folders_.replays)) {
        if (text.size() > 1) text += ",";
        text += "{\"name\":\"" + r.name + "\",\"size\":" + std::to_string(r.size) + ",\"time\":" + std::to_string(r.time) + "}";
    }
    return text + "]";
}

Server::Answer Server::Reply(const std::string &request) {
    const auto no = [](int code, const char *text) {
        Answer a;
        a.code = code;
        a.body = text;
        return a;
    };
    const std::string_view all = request, line = all.substr(0, all.find("\r\n"));
    const size_t one = line.find(' '), two = one == std::string_view::npos ? one : line.find(' ', one + 1);
    if (two == std::string_view::npos || (line.substr(two) != " HTTP/1.1" && line.substr(two) != " HTTP/1.0")) return no(400, "");
    const std::string address(line.substr(one + 1, two - one - 1));

    // A web page elsewhere can point a name of its own at 127.0.0.1, but not change what the browser writes here.
    const std::vector<std::string_view> host = Header(all, "host");
    if (host.size() != 1 || host[0] != "127.0.0.1:" + std::to_string(port_)) return no(403, "This address is not known here.");
    // Newer browsers say where a request comes from: from our own page, or from the player ("none").
    for (const std::string_view from : Header(all, "sec-fetch-site"))
        if (from != "same-origin" && from != "none") return no(403, "Another website asked for this.");
    if (line.substr(0, one) != "GET") return no(405, "");

    // Cookies don't know about ports: the name keeps two running games apart.
    const std::string cookie = "sloppi_replays_" + std::to_string(port_);
    const bool known = HasCookie(all, cookie, pass_);
    if (address.compare(0, 6, "/open/") == 0) {
        const bool used = UseKey(address.substr(6));
        if (!used && !known) return no(403, "This link has been used or is too old. Open the replays from Sloppi64 again.");
        Answer a;
        a.code = 303;
        a.more = "Location: /page/index.html\r\n";
        if (used) a.more += "Set-Cookie: " + cookie + "=" + pass_ + "; Path=/; HttpOnly; SameSite=Strict\r\n";
        return a;
    }
    if (!known) return no(403, "Open the replays from Sloppi64.");
    Answer a;
    if (address == "/about.json" || address == "/replays.json") {
        a.kind = kJson;
        a.body = address == "/about.json" ? About() : Replays();
        return a;
    }
    a.file = Find(address);
    if (a.file.empty()) return no(404, "");
    const Entry *listed = Listed(address);
    a.kind = listed ? listed->kind : kBytes;
    return a;
}

void Server::Run() {
    std::list<Visitor> visitors;
    std::vector<char> piece(kPiece);
    const auto now = [] { return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); };

    // What is ready to go out, as far as the browser takes it. False: the visitor is gone.
    const auto send_more = [&](Visitor &v) {
        for (int turns = 0; turns < 8; ++turns) { // then the others have their turn
            if (v.sent == v.out.size()) {
                if (!v.left) {
                    EndSending(v.socket);
                    v.state = Visitor::Leaving;
                    return true;
                }
                v.file.read(piece.data(), (std::streamsize)std::min<uint64_t>(v.left, piece.size()));
                const size_t got = (size_t)v.file.gcount();
                if (!got) return false; // the file got shorter: the browser sees that something is missing
                v.out.assign(piece.data(), got);
                v.sent = 0;
                v.left -= got;
            }
            const auto n = send(v.socket, v.out.data() + v.sent, (int)(v.out.size() - v.sent), kSendFlags);
            if (n < 0) return Later();
            v.sent += (size_t)n;
            v.since = now();
        }
        return true;
    };

    const auto answer = [&](Visitor &v, Answer a) {
        uint64_t size = a.body.size();
        if (!a.file.empty()) {
            v.file.open(a.file, std::ios::binary | std::ios::ate);
            const std::streamoff end = v.file ? (std::streamoff)v.file.tellg() : -1;
            if (end < 0) {
                a = Answer();
                a.code = 404;
                size = 0;
            } else {
                v.file.seekg(0);
                v.left = size = (uint64_t)end;
            }
        }
        v.out = "HTTP/1.1 " + std::to_string(a.code) + " " + Reason(a.code) + "\r\nContent-Type: " + a.kind + "\r\nContent-Length: " + std::to_string(size) +
                "\r\nConnection: close\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\n"
                "Cross-Origin-Resource-Policy: same-origin\r\nCross-Origin-Opener-Policy: same-origin\r\nX-Frame-Options: SAMEORIGIN\r\n"
                "Content-Security-Policy: frame-ancestors 'self'\r\n" + a.more + "\r\n" + a.body;
        v.sent = 0;
        v.state = Visitor::Sending;
    };

    // True as long as the visitor stays.
    const auto serve = [&](Visitor &v, short ready) {
        if (v.state == Visitor::Sending) return (ready & (POLLERR | POLLNVAL)) == 0 && send_more(v);
        const auto n = recv(v.socket, piece.data(), (int)std::min(piece.size(), kLongestRequest + 1), 0);
        if (n == 0) return false;
        if (n < 0) return Later();
        if (v.state == Visitor::Leaving) return true; // nothing more is read; it ends when the browser closes, or with its time
        v.in.append(piece.data(), (size_t)n);
        const size_t end = v.in.find("\r\n\r\n");
        if (end == std::string::npos && v.in.size() <= kLongestRequest) return true;
        if (end == std::string::npos || end > kLongestRequest) {
            Answer a;
            a.code = 431;
            answer(v, std::move(a));
        } else {
            v.in.resize(end + 2);
            answer(v, Reply(v.in));
        }
        return send_more(v);
    };

    while (!stop_) {
        std::vector<pollfd> on;
        for (const Visitor &v : visitors) on.push_back({v.socket, short(v.state == Visitor::Sending ? POLLOUT : POLLIN), 0});
        const bool room = visitors.size() < kVisitors;
        if (room) on.push_back({(Socket)listener_, POLLIN, 0});
        const int some = Poll(on, kTurnMs);
        const uint64_t t = now();
        size_t i = 0;
        for (auto v = visitors.begin(); v != visitors.end(); ++i) {
            const short ready = some > 0 ? on[i].revents : 0;
            bool stays = t - v->since < kPatienceMs;
            try {
                stays = stays && (!ready || serve(*v, ready));
            } catch (const std::exception &) { // a page that can't be sent must not end the game
                stays = false;
            }
            if (stays) {
                ++v;
            } else {
                Close(v->socket);
                v = visitors.erase(v);
            }
        }
        if (some > 0 && room && on.back().revents) {
            const Socket s = accept((Socket)listener_, nullptr, nullptr);
            if (s != kNone && NoWaiting(s)) {
                visitors.emplace_back();
                visitors.back().socket = s;
                visitors.back().since = t;
            } else if (s != kNone) {
                Close(s);
            }
        }
        if (some < 0) std::this_thread::sleep_for(std::chrono::milliseconds(kTurnMs));
    }
    for (Visitor &v : visitors) Close(v.socket);
}

} // namespace sloppi::viewer

#endif
