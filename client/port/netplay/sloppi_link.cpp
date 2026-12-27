#include "sloppi_link.h"

#include <chrono>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <aclapi.h>
#include <sddl.h>
#include <process.h>
#endif

namespace sloppi::link {
namespace {
constexpr std::string_view kPrefix = "sloppi64://watch/";
constexpr size_t kLongest = 100;
} // namespace

bool IsMatchId(std::string_view id) {
    if (id.size() < 36) return false;
    for (size_t i = 0; i < 36; ++i) {
        const char c = id[i];
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (c != '-') return false;
        } else if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
            return false;
        }
    }
    const std::string_view game = id.substr(36);
    if (game.empty()) return true;
    if (game.size() < 3 || game.size() > 4 || game.substr(0, 2) != ".g") return false;
    const std::string_view number = game.substr(2);
    for (const char c : number)
        if (c < '0' || c > '9') return false;
    return number[0] != '0' && (number.size() == 2 || number[0] >= '2');
}

std::string MatchId(std::string_view link) {
    if (link.size() > kLongest || link.substr(0, kPrefix.size()) != kPrefix) return "";
    std::string_view id = link.substr(kPrefix.size());
    if (!id.empty() && id.back() == '/') id.remove_suffix(1);
    return IsMatchId(id) ? std::string(id) : "";
}

std::string FromArguments(const std::vector<std::string> &args) {
    return args.size() == 3 && args[1] == "--link" ? MatchId(args[2]) : "";
}

Inbox::Inbox(std::function<uint64_t()> now_ms) : now_(std::move(now_ms)) {
    if (!now_)
        now_ = [] {
            return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        };
}

void Inbox::Offer(const std::string &id) {
    std::lock_guard<std::mutex> lock(mu_);
    if (asking_ || !IsMatchId(id)) return;
    waiting_ = id;
    since_ = now_();
}

bool Inbox::Waiting() {
    std::lock_guard<std::mutex> lock(mu_);
    if (!waiting_.empty() && now_() - since_ > kKeptMs) waiting_.clear();
    return !asking_ && !waiting_.empty();
}

std::string Inbox::Take() {
    std::lock_guard<std::mutex> lock(mu_);
    if (asking_ || waiting_.empty()) return "";
    std::string id;
    id.swap(waiting_);
    if (now_() - since_ > kKeptMs) return "";
    asking_ = true;
    return id;
}

void Inbox::Answered() {
    std::lock_guard<std::mutex> lock(mu_);
    asking_ = false;
}

#ifdef _WIN32
namespace {
constexpr DWORD kRoom = 128; // an id is at most 40 characters

// One read or write that can't hang: it ends after `ms`, or as soon as `stop` is set. -1: it did not happen.
int Exchange(HANDLE pipe, bool write, void *data, DWORD size, HANDLE stop, DWORD ms) {
    OVERLAPPED o{};
    o.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!o.hEvent) return -1;
    DWORD done = 0;
    BOOL ok = write ? WriteFile(pipe, data, size, nullptr, &o) : ReadFile(pipe, data, size, nullptr, &o);
    if (!ok && GetLastError() == ERROR_IO_PENDING) {
        const HANDLE both[2] = {o.hEvent, stop};
        if (WaitForMultipleObjects(stop ? 2 : 1, both, FALSE, ms) != WAIT_OBJECT_0) CancelIoEx(pipe, &o);
        ok = TRUE;
    }
    ok = ok && GetOverlappedResult(pipe, &o, &done, TRUE); // also after a cancel: the system is done with `o` only then
    CloseHandle(o.hEvent);
    return ok ? (int)done : -1;
}
} // namespace

std::wstring UserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return L"";
    alignas(TOKEN_USER) unsigned char user[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    std::wstring text;
    wchar_t *sid = nullptr;
    if (GetTokenInformation(token, TokenUser, user, sizeof(user), &size) &&
        ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER *>(user)->User.Sid, &sid)) {
        text = sid;
        LocalFree(sid);
    }
    CloseHandle(token);
    return text;
}

std::wstring PipeName() { return L"\\\\.\\pipe\\Sloppi64-watch-" + UserSid(); }

Listener::Listener(Inbox &inbox, const std::wstring &name) : inbox_(inbox) {
    const std::wstring sid = UserSid();
    if (sid.empty()) return;
    // Owned by the player, and open to nobody else.
    const std::wstring rights = L"O:" + sid + L"D:P(A;;GA;;;" + sid + L")";
    SECURITY_ATTRIBUTES security{sizeof(security), nullptr, FALSE};
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(rights.c_str(), SDDL_REVISION_1, &security.lpSecurityDescriptor, nullptr)) return;
    const HANDLE pipe = CreateNamedPipeW(name.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
                                         PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, 1, kRoom, kRoom,
                                         0, &security);
    LocalFree(security.lpSecurityDescriptor);
    if (pipe == INVALID_HANDLE_VALUE) return;
    pipe_ = pipe;
    stop_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (stop_)
        thread_ = reinterpret_cast<void *>(_beginthreadex(nullptr, 0, [](void *self) -> unsigned {
            static_cast<Listener *>(self)->Run();
            return 0;
        }, this, 0, nullptr));
    if (!thread_) {
        CloseHandle(pipe);
        pipe_ = nullptr;
    }
}

Listener::~Listener() {
    if (thread_) {
        SetEvent(stop_);
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
    }
    if (stop_) CloseHandle(stop_);
    if (pipe_) CloseHandle(pipe_);
}

void Listener::Run() {
    while (WaitForSingleObject(stop_, 0) == WAIT_TIMEOUT) {
        OVERLAPPED o{};
        o.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!o.hEvent) return;
        bool connected = ConnectNamedPipe(pipe_, &o) != 0 || GetLastError() == ERROR_PIPE_CONNECTED;
        if (!connected && GetLastError() == ERROR_IO_PENDING) {
            const HANDLE both[2] = {o.hEvent, stop_};
            if (WaitForMultipleObjects(2, both, FALSE, INFINITE) != WAIT_OBJECT_0) CancelIoEx(pipe_, &o);
            DWORD unused = 0;
            connected = GetOverlappedResult(pipe_, &o, &unused, TRUE) != 0;
        }
        CloseHandle(o.hEvent);
        if (connected) {
            char id[kRoom];
            const int size = Exchange(pipe_, false, id, sizeof(id), stop_, 1000);
            if (size > 0 && IsMatchId(std::string_view(id, (size_t)size))) {
                inbox_.Offer(std::string(id, (size_t)size));
                char taken[] = "ok";
                Exchange(pipe_, true, taken, 2, stop_, 1000);
                Exchange(pipe_, false, id, sizeof(id), stop_, 1000); // until the other end has read it and gone
            }
        }
        DisconnectNamedPipe(pipe_);
    }
}

bool HandOver(const std::string &id, const std::wstring &name, const std::wstring &owner, unsigned timeout_ms) {
    if (!IsMatchId(id) || owner.empty()) return false;
    const ULONGLONG end = GetTickCount64() + timeout_ms;
    HANDLE pipe;
    for (;;) {
        // The other end may only learn who we are, not act as us.
        pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                           FILE_FLAG_OVERLAPPED | SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
        if (pipe != INVALID_HANDLE_VALUE) break;
        const ULONGLONG now = GetTickCount64();
        if (GetLastError() != ERROR_PIPE_BUSY || now >= end || !WaitNamedPipeW(name.c_str(), (DWORD)(end - now))) return false;
    }
    bool taken = false;
    PSID has = nullptr, wanted = nullptr;
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (GetSecurityInfo(pipe, SE_KERNEL_OBJECT, OWNER_SECURITY_INFORMATION, &has, nullptr, nullptr, nullptr, &descriptor) == ERROR_SUCCESS &&
        ConvertStringSidToSidW(owner.c_str(), &wanted) && EqualSid(has, wanted)) {
        std::string send = id;
        char answer[8] = {};
        ULONG game = 0; // this copy was started by the click, so it may let the running game come to the front
        if (GetNamedPipeServerProcessId(pipe, &game)) AllowSetForegroundWindow(game);
        taken = Exchange(pipe, true, send.data(), (DWORD)send.size(), nullptr, timeout_ms) == (int)send.size() &&
                Exchange(pipe, false, answer, sizeof(answer), nullptr, timeout_ms) == 2 && answer[0] == 'o' && answer[1] == 'k';
    }
    if (wanted) LocalFree(wanted);
    if (descriptor) LocalFree(descriptor);
    CloseHandle(pipe);
    return taken;
}

namespace {
constexpr const wchar_t *kScheme = L"sloppi64";
constexpr const wchar_t *kCommand = L"sloppi64\\shell\\open\\command";

bool Has(HKEY classes, const wchar_t *key, const wchar_t *name, const std::wstring &value) {
    wchar_t found[1024];
    DWORD size = sizeof(found);
    return RegGetValueW(classes, key, name, RRF_RT_REG_SZ, nullptr, found, &size) == ERROR_SUCCESS && value == found;
}

bool Set(HKEY classes, const wchar_t *key, const wchar_t *name, const std::wstring &value) {
    return RegSetKeyValueW(classes, key, name, REG_SZ, value.c_str(), (DWORD)((value.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
}
} // namespace

bool Register(void *classes, const std::wstring &exe) {
    // Windows fills in "%..." in a command, and a quote would end the path.
    if (exe.empty() || exe.size() > 900 || exe.find_first_of(L"\"%") != std::wstring::npos) return false;
    const HKEY root = static_cast<HKEY>(classes);
    const std::wstring command = L"\"" + exe + L"\" --link \"%1\"";
    if (Has(root, kCommand, nullptr, command) && Has(root, kScheme, L"URL Protocol", L"")) return true;
    return Set(root, kScheme, nullptr, L"URL:Sloppi64") && Set(root, kScheme, L"URL Protocol", L"") && Set(root, kCommand, nullptr, command);
}

bool Unregister(void *classes) {
    const LSTATUS done = RegDeleteTreeW(static_cast<HKEY>(classes), kScheme);
    return done == ERROR_SUCCESS || done == ERROR_FILE_NOT_FOUND;
}
#endif

} // namespace sloppi::link
