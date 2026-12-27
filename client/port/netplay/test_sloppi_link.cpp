// The watch link: every refusal, the hand-over between two copies, and what goes into the registry. No window, no server, and the
// player's registry is not touched: the test writes into a registry file of its own.
#include "sloppi_link.h"

#include <cstdio>
#include <string>
#include <thread>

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
#endif

using namespace sloppi::link;

static int failures = 0;
static void Expect(bool ok, const std::string &what) {
    if (ok) return;
    std::printf("FAIL %s\n", what.c_str());
    ++failures;
}

static const std::string kId = "0b0f4c1e-1111-4222-8333-944445555666", kOther = "ffffffff-0000-4000-a000-000000000000";
static const std::string kLink = "sloppi64://watch/" + kId;

static void Links() {
    for (const std::string &id : {kId, kOther, kId + ".g2", kId + ".g9", kId + ".g10", kId + ".g99"}) {
        Expect(IsMatchId(id), "an id is refused: " + id);
        Expect(MatchId("sloppi64://watch/" + id) == id && MatchId("sloppi64://watch/" + id + "/") == id, "a link is refused: " + id);
    }
    const std::string upper = "0B0F4C1E-1111-4222-8333-944445555666";
    const std::string bad_ids[] = {
        "", "x", kId.substr(0, 35), kId + "0", upper, "0b0f4c1e-1111-4222-8333-94444555566g", "0b0f4c1e_1111-4222-8333-944445555666",
        "0b0f4c1e11114222833394444555566600000", kId + ".g", kId + ".g0", kId + ".g1", kId + ".g01", kId + ".g02", kId + ".g100",
        kId + ".G2", kId + ".g2a", kId + ".g 2", kId + ".g-2", kId + ".g2.g3", kId + " ", " " + kId};
    for (const std::string &id : bad_ids) {
        Expect(!IsMatchId(id), "not an id, and taken: '" + id + "'");
        Expect(MatchId("sloppi64://watch/" + id).empty(), "a link with a bad id is taken: '" + id + "'");
    }
    const std::string bad_links[] = {
        "", "sloppi64:", "sloppi64://", "sloppi64://watch", "sloppi64://watch/", kId, "sloppi64:watch/" + kId, "sloppi64://" + kId,
        "sloppi64:///watch/" + kId, "SLOPPI64://watch/" + kId, "sloppi64://Watch/" + kId, "https://watch/" + kId, "sloppi64://join/" + kId,
        "sloppi64://watch//" + kId, kLink + "//", kLink + "/x", kLink + "?server=example.test", kLink + "#x", kLink + "%20",
        kLink + " --server example.test", kLink + "\"", kLink + "\n", " " + kLink, "sloppi64://user@watch/" + kId,
        "sloppi64://watch:80/" + kId, "sloppi64://watch/../watch/" + kId, "sloppi64://watch/%30b0f4c1e-1111-4222-8333-944445555666",
        "sloppi64://watch/C:\\Program Files", kLink + std::string(100, '/'), std::string(kLink).insert(20, 1, '\0')};
    for (const std::string &link : bad_links) Expect(MatchId(link).empty(), "a link that must be refused is taken: '" + link + "'");
}

static void Arguments() {
    Expect(FromArguments({"Sloppi64.exe", "--link", kLink}) == kId, "the argument that the browser gives is refused");
    const std::vector<std::string> bad[] = {{}, {"Sloppi64.exe"}, {"Sloppi64.exe", kLink}, {"Sloppi64.exe", "--link"}, {"--link", kLink},
        {"Sloppi64.exe", "--Link", kLink}, {"Sloppi64.exe", "--link=" + kLink}, {"Sloppi64.exe", "--link", kLink, "--more"},
        {"Sloppi64.exe", "--link", kLink, ""}, {"Sloppi64.exe", "--debug", "--link", kLink}, {"Sloppi64.exe", "--link", kId},
        {"Sloppi64.exe", "--link", "sloppi64://watch/x", kLink}};
    for (const auto &args : bad) Expect(FromArguments(args).empty(), "arguments that must be ignored give a link, with " + std::to_string(args.size()));
}

static void Questions() {
    uint64_t now = 1000;
    Inbox inbox([&] { return now; });
    Expect(inbox.Take().empty(), "a new inbox has something");
    inbox.Offer("junk");
    Expect(inbox.Take().empty(), "junk waits");
    inbox.Offer(kId);
    inbox.Offer(kOther);
    Expect(inbox.Take() == kOther, "a newer link does not take the older one's place");
    inbox.Offer(kId); // while the question is on the screen
    Expect(inbox.Take().empty(), "a second question while one is open");
    inbox.Answered();
    Expect(inbox.Take().empty(), "a link from while the question was open is kept");
    inbox.Offer(kId);
    now += Inbox::kKeptMs;
    Expect(inbox.Take() == kId, "a link is forgotten before two minutes are over");
    inbox.Answered();
    inbox.Offer(kId);
    now += Inbox::kKeptMs + 1;
    Expect(inbox.Take().empty(), "a link is kept for more than two minutes");
    inbox.Offer(kOther);
    Expect(inbox.Take() == kOther, "nothing comes after an old link");
    Expect(!inbox.Waiting(), "something waits although nothing does");
    inbox.Answered();
    inbox.Offer(kId);
    Expect(inbox.Waiting() && inbox.Waiting(), "a link does not wait");
    now += Inbox::kKeptMs + 1;
    Expect(!inbox.Waiting(), "an old link still waits");
}

#ifdef _WIN32
static std::wstring TestName(const wchar_t *what) { return PipeName() + L"-test-" + std::to_wstring(GetCurrentProcessId()) + what; }

// The security for a stand-in pipe: owned by the player, like the game's own. Run as administrator, Windows would else give a new
// pipe to the Administrators group, and HandOver would refuse the stand-in before it got as far as what is tested here.
static SECURITY_ATTRIBUTES *Ours() {
    static SECURITY_ATTRIBUTES security{sizeof(security), nullptr, FALSE};
    if (!security.lpSecurityDescriptor)
        Expect(ConvertStringSecurityDescriptorToSecurityDescriptorW((L"O:" + UserSid()).c_str(), SDDL_REVISION_1,
                                                                    &security.lpSecurityDescriptor, nullptr) != 0,
               "no security for a stand-in pipe");
    return &security;
}

// A copy of the game that does not behave: it writes what it likes, or nothing.
static void Raw(const std::wstring &name, const std::string &message) {
    if (!WaitNamedPipeW(name.c_str(), 3000)) return Expect(false, "the pipe is not free again");
    const HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) return Expect(false, "the pipe does not open");
    DWORD done = 0;
    char answer[8];
    if (message.empty()) Sleep(1500); // longer than the running game waits
    else if (WriteFile(pipe, message.data(), (DWORD)message.size(), &done, nullptr))
        Expect(!ReadFile(pipe, answer, sizeof(answer), &done, nullptr), "junk is answered as if it were taken: " + message.substr(0, 40));
    CloseHandle(pipe);
}

// Another program's pipe under the name we ask for: it takes what HandOver writes and answers as it likes. It also notes how far it may
// go in the name of the copy that called it.
static bool Answered(const wchar_t *what, const std::string &answer, SECURITY_IMPERSONATION_LEVEL &level) {
    const std::wstring name = TestName(what);
    const HANDLE pipe = CreateNamedPipeW(name.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1, 128,
                                         128, 0, Ours());
    if (pipe == INVALID_HANDLE_VALUE) return Expect(false, "no pipe to answer on"), false;
    std::thread other([&] {
        char got[128];
        DWORD done = 0;
        ConnectNamedPipe(pipe, nullptr);
        if (ReadFile(pipe, got, sizeof(got), &done, nullptr) && ImpersonateNamedPipeClient(pipe)) {
            HANDLE token = nullptr;
            DWORD size = 0;
            if (OpenThreadToken(GetCurrentThread(), TOKEN_QUERY, TRUE, &token)) {
                GetTokenInformation(token, TokenImpersonationLevel, &level, sizeof(level), &size);
                CloseHandle(token);
            }
            RevertToSelf();
        }
        WriteFile(pipe, answer.data(), (DWORD)answer.size(), &done, nullptr);
        FlushFileBuffers(pipe);
    });
    const bool taken = HandOver(kId, name, UserSid(), 1000);
    other.join();
    CloseHandle(pipe);
    return taken;
}

static HANDLE Open(const std::wstring &name) {
    WaitNamedPipeW(name.c_str(), 3000);
    return CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
}

// Who may open the running game's pipe: the player and nobody else, and nobody over the network.
static void ShutOut(const std::wstring &name) {
    const HANDLE pipe = Open(name);
    PACL list = nullptr;
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    PSID player = nullptr;
    void *entry = nullptr;
    Expect(pipe != INVALID_HANDLE_VALUE && ConvertStringSidToSidW(UserSid().c_str(), &player) &&
               GetSecurityInfo(pipe, SE_KERNEL_OBJECT, DACL_SECURITY_INFORMATION, nullptr, nullptr, &list, nullptr, &descriptor) ==
                   ERROR_SUCCESS &&
               list && list->AceCount == 1 && GetAce(list, 0, &entry) &&
               static_cast<ACE_HEADER *>(entry)->AceType == ACCESS_ALLOWED_ACE_TYPE &&
               EqualSid(&static_cast<ACCESS_ALLOWED_ACE *>(entry)->SidStart, player),
           "the pipe is open to somebody besides the player");
    if (player) LocalFree(player);
    if (descriptor) LocalFree(descriptor);
    CloseHandle(pipe);

    // The way a program on another computer comes in, here to this one. First a pipe that lets such callers in: without it a refusal
    // would prove nothing.
    const std::wstring open = TestName(L"-control");
    const auto remote = [](const std::wstring &local) { return L"\\\\localhost" + local.substr(3); };
    const HANDLE control = CreateNamedPipeW(open.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE, 1, 128, 128, 0, nullptr);
    const HANDLE through = Open(remote(open));
    if (through == INVALID_HANDLE_VALUE)
        std::printf("not checked: this PC has no way in over the network, so the refusal of remote callers is untested\n");
    else {
        const HANDLE refused = Open(remote(name));
        Expect(refused == INVALID_HANDLE_VALUE, "a caller over the network gets into the running game's pipe");
        if (refused != INVALID_HANDLE_VALUE) CloseHandle(refused);
        CloseHandle(through);
    }
    CloseHandle(control);
}

static void Pipes() {
    Expect(!UserSid().empty() && PipeName().find(UserSid()) != std::wstring::npos, "the pipe's name is not the player's own");
    const std::wstring name = TestName(L"-a");
    const ULONGLONG started = GetTickCount64();
    Expect(!HandOver(kId, name), "handed over to nobody");
    Expect(GetTickCount64() - started < 1000, "with no game running the start is held up");

    Inbox inbox;
    {
        Listener game(inbox, name);
        Expect(game.listening(), "the running game has no pipe");
        Listener second(inbox, name);
        Expect(!second.listening(), "a second copy took the pipe too");
        Expect(HandOver(kId, name) && inbox.Take() == kId, "the id does not arrive");
        Expect(HandOver(kOther, name) && inbox.Take().empty(), "a link while a question is open ends somewhere else");
        inbox.Answered();
        Expect(HandOver(kId + ".g2", name) && inbox.Take() == kId + ".g2", "a second hand-over does not work");
        inbox.Answered();

        Expect(!HandOver(kId, name, L"S-1-5-18"), "handed to a pipe that somebody else owns");
        Expect(!HandOver("junk", name) && !HandOver(kLink, name), "something that is no id is handed over");
        Expect(inbox.Take().empty(), "something arrived that was not sent");

        ShutOut(name);
        Expect(!HandOver(kId, name, L"") && !HandOver(kId, name, L"nobody"), "handed over without knowing whose the pipe has to be");

        for (const std::string &junk : {std::string("junk"), kLink, kId + "\n", kId + std::string(1, '\0'), std::string(1000, 'a'),
                                        kId + std::string(1000, 'a'), std::string()})
            Raw(name, junk);
        Expect(inbox.Take().empty(), "junk from another program reaches the player");
        Expect(HandOver(kId, name) && inbox.Take() == kId, "after junk the game listens no more");
        inbox.Answered();
    }
    Expect(!HandOver(kId, name), "handed to a game that has closed");
    Listener again(inbox, name);
    Expect(again.listening(), "the next start gets no pipe");

    // A pipe of that name that was there first, even one that allows more of its kind: the game leaves it alone.
    const std::wstring taken = TestName(L"-taken");
    const HANDLE first = CreateNamedPipeW(taken.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE, PIPE_UNLIMITED_INSTANCES, 128, 128, 0, nullptr);
    {
        Listener late(inbox, taken);
        Expect(first != INVALID_HANDLE_VALUE && !late.listening(), "the game joins a pipe that somebody else made");
    }
    CloseHandle(first);

    // A pipe that nobody answers: the second copy gives up and starts normally.
    const std::wstring mute = TestName(L"-mute");
    const HANDLE pipe = CreateNamedPipeW(mute.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_WAIT, 1, 128, 128, 0, Ours());
    const ULONGLONG waiting = GetTickCount64();
    Expect(pipe != INVALID_HANDLE_VALUE && !HandOver(kId, mute, UserSid(), 500), "handed over without an answer");
    Expect(GetTickCount64() - waiting < 3000, "a mute pipe holds the start up");
    CloseHandle(pipe);

    // Only the answer of the game counts, and whoever answers learns who called without being able to act as them.
    SECURITY_IMPERSONATION_LEVEL level = SecurityDelegation;
    Expect(Answered(L"-ok", "ok", level), "the answer \"ok\" is not taken");
    Expect(level == SecurityIdentification, "the other end of the pipe may act as the player");
    for (const std::string &answer : {std::string("no"), std::string("o"), std::string("okay"), std::string(100, 'k')})
        Expect(!Answered(L"-no", answer, level), "handed over on the answer: " + answer.substr(0, 8));

    // A pipe that somebody is already using: the copy that waits gives up.
    const std::wstring busy = TestName(L"-busy");
    const HANDLE one = CreateNamedPipeW(busy.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE, 1, 128, 128, 0, Ours());
    const HANDLE user = Open(busy);
    const ULONGLONG queued = GetTickCount64();
    Expect(user != INVALID_HANDLE_VALUE && !HandOver(kId, busy, UserSid(), 300), "handed over to a busy pipe");
    Expect(GetTickCount64() - queued < 3000, "a busy pipe holds the start up");
    CloseHandle(user);
    CloseHandle(one);
}

static std::wstring Read(HKEY root, const wchar_t *key, const wchar_t *name) {
    wchar_t found[1024];
    DWORD size = sizeof(found);
    return RegGetValueW(root, key, name, RRF_RT_REG_SZ, nullptr, found, &size) == ERROR_SUCCESS ? found : L"(none)";
}

static void Registry() {
    wchar_t folder[MAX_PATH];
    GetTempPathW(MAX_PATH, folder);
    const std::wstring file = std::wstring(folder) + L"sloppi-link-test-" + std::to_wstring(GetCurrentProcessId()) + L".dat";
    DeleteFileW(file.c_str());
    HKEY classes = nullptr;
    if (RegLoadAppKeyW(file.c_str(), &classes, KEY_ALL_ACCESS, 0, 0) != ERROR_SUCCESS) return Expect(false, "no registry file of its own");
    const wchar_t *command = L"sloppi64\\shell\\open\\command";

    Expect(Unregister(classes), "removing what is not there fails");
    const std::wstring long_path = L"C:\\Program Files\\" + std::wstring(900, L'a') + L"\\Sloppi64.exe";
    for (const std::wstring &bad : {std::wstring(), std::wstring(L"C:\\Program Files\\a\"b\\Sloppi64.exe"), std::wstring(L"C:\\Program Files\\100%\\Sloppi64.exe"),
                                    std::wstring(L"C:\\Program Files\\%1\\Sloppi64.exe"), long_path})
        Expect(!Register(classes, bad), "a path that can't be written safely is registered");
    Expect(Read(classes, command, nullptr) == L"(none)", "a refused path left something behind");

    Expect(Register(classes, L"C:\\Program Files\\My Sloppi\\Sloppi64.exe"), "not registered");
    Expect(Read(classes, command, nullptr) == L"\"C:\\Program Files\\My Sloppi\\Sloppi64.exe\" --link \"%1\"", "wrong command");
    Expect(Read(classes, L"sloppi64", L"URL Protocol").empty() && Read(classes, L"sloppi64", nullptr) == L"URL:Sloppi64", "no link type");
    Expect(Register(classes, L"C:\\Program Files\\Sloppi64.exe") && Read(classes, command, nullptr) == L"\"C:\\Program Files\\Sloppi64.exe\" --link \"%1\"",
           "a moved game is not repaired");
    Expect(Register(classes, L"C:\\Program Files\\Sloppi64.exe"), "registering again fails");
    Expect(Unregister(classes) && Read(classes, L"sloppi64", nullptr) == L"(none)" && Read(classes, command, nullptr) == L"(none)",
           "the switch does not remove the link");
    RegCloseKey(classes);
    for (const wchar_t *end : {L"", L".LOG1", L".LOG2"}) DeleteFileW((file + end).c_str());
}
#endif

int main() {
    Links();
    Arguments();
    Questions();
#ifdef _WIN32
    Pipes();
    Registry();
#endif
    if (failures) return 1;
    std::printf("link tests passed\n");
    return 0;
}
