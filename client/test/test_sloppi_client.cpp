// The game's online client against a server that the test plays: what it uploads, for whom and when, and what it saves.
//
// This compiles the real sloppi_client.cpp with its real command queue and worker thread. Only the network is replaced: every request
// waits until the test answers it, so the order of answers and of the player's choices is exact, and nothing depends on timing.
// Accounts, tokens and passwords are made up.
#include "netplay_sanitize.h"
#include "test_replay.h"

#include <cstring>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <utility>

namespace netplay::sanitize {
// Runs in the middle of an upload, between its two questions for the player's consent.
static std::function<void()> while_cleaning;
static Sent TestSendUpload(const std::string &kind, const std::string &match_id, const std::string &raw, const Private &secrets,
                           const std::function<bool()> &consent,
                           const std::function<void(const std::string &, const std::string &)> &post) {
    int asked = 0;
    return SendUpload(kind, match_id, raw, secrets, [&] {
        const bool yes = consent();
        if (++asked == 1 && while_cleaning) while_cleaning();
        return yes;
    }, post);
}
} // namespace netplay::sanitize
#define SendUpload TestSendUpload
#include "../sloppi_secret.h"
namespace sloppi {
static std::function<void()> before_noting; // runs once, in the middle of a save: right before the client changes the note
static std::function<void()> after_noting; // the same, right after that
// EveryOrder starts and closes hundreds of thousands of windows, and nothing there is about the disk: then the registry is this, and no file is flushed.
static bool quick = false;
static std::map<std::string, std::string> quick_notes;
static bool TestNotedRefusals(const char *key, std::string *note, const char *name) {
    if (!quick) return NotedRefusals(key, note, name);
    const auto found = quick_notes.find(name);
    return *note = found == quick_notes.end() ? "" : found->second, true;
}
static void TestForgetNotes(const char *key, const std::string &start, const std::string &keep) {
    if (!quick) return ForgetNotes(key, start, keep);
    for (auto note = quick_notes.begin(); note != quick_notes.end();) note = !note->first.compare(0, start.size(), start) && note->first != keep ? quick_notes.erase(note) : std::next(note);
}
static bool flush_fails = false; // Windows takes a value and does not say that it is on the disk
static bool TestNoteRefusals(const char *key, const std::string &note, const char *name) {
    if (quick) return note.empty() ? (void)quick_notes.erase(name) : (void)(quick_notes[name] = note), true;
    if (std::strncmp(name, kRefusals, std::strlen(kRefusals))) return NoteRefusals(key, note, name);
    if (const auto now = std::exchange(before_noting, nullptr)) now();
    const bool ok = NoteRefusals(key, note, name);
    if (const auto now = std::exchange(after_noting, nullptr)) now();
    return ok && !flush_fails;
}
} // namespace sloppi
#define NoteRefusals TestNoteRefusals
#define NotedRefusals TestNotedRefusals
#define ForgetNotes TestForgetNotes
namespace sloppi {
static bool opening_fails = false; // Windows can't open what it has sealed
static std::string TestOpenSecret(const std::string &sealed) { return opening_fails ? std::string() : OpenSecret(sealed); }
} // namespace sloppi
#define OpenSecret TestOpenSecret
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef WIN32_LEAN_AND_MEAN
static std::function<void()> while_writing; // runs once, while the client writes the settings file: before the new text has reached the disk
static BOOL TestFlushFileBuffers(HANDLE file) {
    if (const auto now = std::exchange(while_writing, nullptr)) now();
    return sloppi::quick || FlushFileBuffers(file);
}
#define FlushFileBuffers TestFlushFileBuffers
#endif
#define SLOPPI_CLIENT_TEST
namespace {
struct Command;
void TestCommandDone(const Command &cmd);
int ws_opened = 0, ws_closed = 0;
void TestOpensWs() { ++ws_opened; }
} // namespace
#include "../sloppi_client.cpp"
#undef NoteRefusals
#undef NotedRefusals
#undef ForgetNotes
#undef OpenSecret
#undef FlushFileBuffers

#include <cstdarg>
#include <memory>
#include <new>
#include <set>
#include <unordered_map>
#include <utility>

#ifndef _WIN32
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

// ---------------------------------------------------------------------------------------------------------------- the rest of the game
static std::mutex logMutex;
static std::string logged;
extern "C" void port_log(const char *format, ...) {
    char text[4096];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    std::lock_guard<std::mutex> lk(logMutex);
    logged += text;
}
extern "C" {
void syNetGekkoSetTimeLimit(int32_t) {}
int port_netplay_spectate_begin(const uint8_t *, uint32_t, int, const uint8_t *, uint32_t) { return 0; }
int port_netplay_scene_get_battle_fkind(int) { return 1; }
void port_netplay_scene_mark_entered(void) {}
int port_netplay_tap_jump_disabled_local(void) { return 0; }
uint32_t port_netplay_build_id(void) { return 7; }
uint32_t port_netplay_build_config(const NetplayPick *, int, int, int, int, int, int, uint32_t, uint8_t *, uint32_t) { return 0; }
int port_netplay_apply_config(const uint8_t *, uint32_t, int) { return 0; }
uint32_t port_netplay_build_standard_config(const NetplayPick *, int, int, int, int, uint32_t, uint8_t *, uint32_t) { return 0; }
void port_netplay_begin_match(int, const char *const *, int, uint16_t) {}
void sloppi_adapter_close(void) {}
void sloppi_adapter_poll(void) {}
int sloppi_adapter_is_ready(void) { return 0; }
int sloppi_adapter_is_relayed(void) { return 0; }
int sloppi_adapter_state(void) { return 0; }
const char *sloppi_adapter_address(int) { return ""; }
int sloppi_adapter_begin_room(const char *, uint16_t, uint64_t, int, int, uint64_t) { return 0; }
void sloppi_adapter_peer_keys(const uint64_t *, int) {}
void sloppi_adapter_check_start(int) {}
void sloppi_adapter_check_stop(void) {}
int sloppi_adapter_check(int *, int *, int *) { return 0; }
void sloppi_adapter_check_answer(int) {}
}

static const std::string kKnownLine = "SSB64 Netplay: DESYNC at frame 200 (local 0011aabb remote 2233ccdd)\n";
static std::filesystem::path folder, base; // of the settings, and of the whole test
namespace netplay {
bool valid_room_picks(const LobbyView &) { return true; }
bool apply_room_config(const LobbyView &, uint32_t, const std::vector<uint8_t> &) { return false; }
std::vector<uint8_t> shared_settings() { return {}; }
bool match_costumes(const NetplayPick *, int, uint8_t *) { return true; }
namespace telemetry {
json Report(const std::string &, uint32_t, uint32_t, uint32_t) { return json::object(); }
static int kept = 0; // matches that stayed on this PC. Each one's file has its number at the place of the first input
std::filesystem::path WriteReplay(const std::filesystem::path &into) {
    std::filesystem::create_directories(into);
    const auto path = into / ("replay_" + std::to_string(++kept) + ".slrp");
    std::ofstream(path, std::ios::binary) << TestReplay(TestReplayStart(2), "KEPT" + std::to_string(1000 + kept % 9000)); // 8 bytes: one step of two players
    return path;
}
static std::string log; // the game's
int64_t LogSize() { return (int64_t)log.size(); }
std::string LogTail(const sanitize::Private &secrets, int64_t from) { return from < 0 ? "" : sanitize::CleanTail(std::string_view(log).substr((size_t)from), false, 4096, secrets); }
} // namespace telemetry
} // namespace netplay

#ifndef _WIN32
// Windows protects the token (sloppi_secret.cpp). Elsewhere this stand-in only lets the rest of the client be tested.
static bool sealing_fails = false, registry_works = true, note_unreadable = false, note_half_works = false;
static std::map<std::string, std::string> noted;
namespace sloppi {
std::string SealSecret(const std::string &s) { return s.empty() || sealing_fails ? "" : "sealed" + std::string(s.rbegin(), s.rend()); }
std::string OpenSecret(const std::string &s) { return s.compare(0, 6, "sealed") ? "" : std::string(s.rbegin(), s.rend() - 6); }
bool NoteRefusals(const char *, const std::string &note, const char *name) {
    return registry_works && (noted[name] = note, note_unreadable = note_unreadable && std::strncmp(name, kRefusals, 8), !note_half_works);
}
bool NotedRefusals(const char *, std::string *note, const char *name) {
    const bool ok = registry_works && !(note_unreadable && !std::strncmp(name, kRefusals, 8));
    return *note = ok ? noted[name] : "", ok;
}
void ForgetNotes(const char *, const std::string &start, const std::string &keep) {
    if (!registry_works) return;
    for (auto note = noted.begin(); note != noted.end();) note = !note->first.compare(0, start.size(), start) && note->first != keep ? noted.erase(note) : std::next(note);
}
} // namespace sloppi
static void Registry(bool works) { registry_works = works; }
#else
// The registry here is a file in the test's own folder. For this process it takes the place of HKEY_CURRENT_USER; the real one is not touched.
static HKEY own_registry, deleted_key;
static void Registry(bool works) { // or everything that is asked of it fails
    if (RegOverridePredefKey(HKEY_CURRENT_USER, works ? own_registry : deleted_key) == ERROR_SUCCESS) return;
    std::printf("FAIL no registry of its own\n");
    std::_Exit(1);
}
static void OpenOwnRegistry(const std::filesystem::path &file) {
    const std::string deleted = "deleted" + std::to_string(GetCurrentProcessId()); // other processes of the test share the file
    if (RegLoadAppKeyW(file.c_str(), &own_registry, KEY_ALL_ACCESS, 0, 0) != ERROR_SUCCESS ||
        RegCreateKeyExA(own_registry, deleted.c_str(), 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &deleted_key, nullptr) != ERROR_SUCCESS ||
        RegDeleteKeyA(own_registry, deleted.c_str()) != ERROR_SUCCESS || RegSetValueExA(own_registry, "own", 0, REG_SZ, (const BYTE *)"1", 2) != ERROR_SUCCESS) {
        std::printf("FAIL no registry of its own\n");
        std::_Exit(1);
    }
    Registry(true);
    DWORD size = 0;
    if (RegGetValueA(HKEY_CURRENT_USER, nullptr, "own", RRF_RT_REG_SZ, nullptr, nullptr, &size) == ERROR_SUCCESS) return;
    std::printf("FAIL still the real registry\n");
    std::_Exit(1);
}
#endif

// ---------------------------------------------------------------------------------------------------------------- the server
static int failures = 0;
static std::string test; // which one runs
static void Expect(bool ok, const std::string &what) {
    if (ok) return;
    std::printf("FAIL %s: %s\n", test.c_str(), what.c_str());
    ++failures;
}

struct Call {
    std::string method, path, token, type, body, permission;
    HttpResp answer;
    bool answered = false;
};
static std::mutex netMutex;
static std::condition_variable netChanged;
static std::shared_ptr<Call> waiting; // the worker makes one request at a time
static std::set<std::string> fences;  // finished markers

namespace {
HttpResp HttpRequest(const std::string &, const std::string &method, const std::string &path, const std::string &token,
                     const std::string &type, const std::string &body, const std::string &permission) {
    auto call = std::make_shared<Call>();
    call->method = method, call->path = path, call->token = token, call->type = type, call->body = body, call->permission = permission;
    std::unique_lock<std::mutex> lk(netMutex);
    waiting = call;
    netChanged.notify_all();
    netChanged.wait(lk, [&] { return call->answered; });
    return call->answer;
}

void TestCommandDone(const Command &cmd) {
    ws_closed += cmd.kind == CmdKind::WsDisconnect;
    if (cmd.kind != CmdKind::WsSendJson) return;
    std::lock_guard<std::mutex> lk(netMutex);
    fences.insert(cmd.a);
    netChanged.notify_all();
}
} // namespace

// The next request, which has to be this one. It stays open until Answer.
static std::shared_ptr<Call> Next(const std::string &method, const std::string &path) {
    std::unique_lock<std::mutex> lk(netMutex);
    if (!netChanged.wait_for(lk, std::chrono::seconds(10), [] { return waiting != nullptr; })) {
        std::printf("FAIL %s: no request; wanted %s %s\n", test.c_str(), method.c_str(), path.c_str());
        std::_Exit(1); // the worker's state is unknown from here on
    }
    auto call = waiting;
    waiting = nullptr;
    if (call->method != method || call->path != path) {
        std::printf("FAIL %s: %s %s %s; wanted %s %s\n", test.c_str(), call->method.c_str(), call->path.c_str(), call->body.c_str(), method.c_str(), path.c_str());
        std::_Exit(1);
    }
    return call;
}

static void Answer(const std::shared_ptr<Call> &call, int status, const std::string &body = "{}") {
    std::lock_guard<std::mutex> lk(netMutex);
    call->answer.status = status;
    call->answer.body = body;
    call->answered = true;
    netChanged.notify_all();
}

// The next request, or nothing if everything queued so far is done without one.
static std::shared_ptr<Call> NextIfAny() {
    static int count = 0;
    const std::string mark = "fence" + std::to_string(++count);
    Client().Enqueue(Command{CmdKind::WsSendJson, mark});
    std::unique_lock<std::mutex> lk(netMutex);
    if (!netChanged.wait_for(lk, std::chrono::seconds(10), [&] { return waiting || fences.count(mark); })) {
        std::printf("FAIL %s: the queue is stuck\n", test.c_str());
        std::_Exit(1);
    }
    return std::exchange(waiting, nullptr);
}

// Everything queued so far is done, and none of it made a request.
static void Quiet() {
    for (int round = 0; round < 2; ++round) { // the second one is behind what the first round's commands queued
        if (const auto call = NextIfAny()) {
            std::printf("FAIL %s: unexpected request: %s %s %s\n", test.c_str(), call->method.c_str(), call->path.c_str(), call->body.c_str());
            std::_Exit(1);
        }
    }
}

// The server's ids for the settings are random. Here they are made from numbers, so that a test can say which one it means.
static std::string Id(uint64_t number) {
    char text[33];
    std::snprintf(text, sizeof(text), "%032llx", (unsigned long long)number);
    return text;
}

// `number` is for both settings. It matters only where a test changes it.
static std::string User(const char *code, bool replays, bool debug, uint64_t number = 1) {
    return json{{"friend_code", code}, {"opt_in_replays", replays}, {"opt_in_debug", debug}, {"opt_in_replays_id", Id(number)}, {"opt_in_debug_id", Id(number)}}.dump();
}
static std::string Session(const char *code, const char *token, bool replays, bool debug) {
    return "{\"access_token\":\"" + std::string(token) + "\",\"user\":" + User(code, replays, debug) + "}";
}

// ---------------------------------------------------------------------------------------------------------------- the player
constexpr int kReplay = 0, kLog = 1;
static const char *const kTokenA = "synthetic-session-of-player-A-0123456789", *const kTokenB = "synthetic-session-of-player-B-9876543210";

static const std::string kPassword = std::string("made-up") + "-word-1"; // for every account
static void LogIn(const char *code) { sloppi_client_login(code, kPassword.c_str()); }

static std::string Status() { return sloppi_client_status_text(); }

static std::string Saved() {
    std::ifstream in(folder / "sloppi_auth.json", std::ios::binary);
    std::ostringstream text;
    text << in.rdbuf();
    return text.str();
}

static std::string NoteName(const char *what, const std::filesystem::path &where = folder / "sloppi_auth.json") {
    static std::map<std::filesystem::path, std::string> places;
    std::string &place = places[where];
    if (place.empty()) {
        SloppiClient c;
        c.config_path = where;
        place = c.NoteName("");
    }
    return what + place;
}
// What is noted outside the settings file, or "?" if that can't be read.
static std::string Note() {
    std::string note;
    return sloppi::NotedRefusals(kRefusalNote, &note, NoteName(sloppi::kRefusals).c_str()) ? note : "?";
}
static std::string SignedOutMark() { // of a session that has ended while the settings file still has it; more than one: all of them
    std::string marks;
    const std::string start = NoteName(sloppi::kSignedOut) + " ";
#ifdef _WIN32
    HKEY key = nullptr;
    RegOpenKeyExA(HKEY_CURRENT_USER, kRefusalNote, 0, KEY_QUERY_VALUE, &key);
    char name[256];
    for (DWORD i = 0, size = sizeof(name); key && RegEnumValueA(key, i, name, &size, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS; ++i, size = sizeof(name))
        if (!std::strncmp(name, start.c_str(), start.size())) marks += name + start.size();
    if (key) RegCloseKey(key);
#else
    for (const auto &note : noted)
        if (!note.second.empty() && !note.first.compare(0, start.size(), start)) marks += note.first.substr(start.size());
#endif
    return marks;
}
static void SpoilNote() {
#ifdef _WIN32
    const DWORD other = 1; // not what the game writes there
    Expect(RegSetKeyValueA(HKEY_CURRENT_USER, kRefusalNote, NoteName(sloppi::kRefusals).c_str(), REG_DWORD, &other, sizeof(other)) == ERROR_SUCCESS, "test set-up");
#else
    note_unreadable = true;
#endif
    Expect(Note() == "?", "an unreadable note looks like none");
}

static void Stop() {
    Quiet(); // an open request would keep the worker, and nothing may be left to ask for
    sloppi_client_shutdown();
}
static void Start() {
    Client().~SloppiClient();
    new (&Client()) SloppiClient();
    sloppi_client_init();
}
static void Fresh(const char *name) {
    test = name;
    std::error_code ec;
    for (const auto &file : std::filesystem::directory_iterator(folder)) std::filesystem::remove_all(file, ec);
    Registry(true);
    for (const char *what : {sloppi::kRefusals, sloppi::kSignedOut}) sloppi::ForgetNotes(kRefusalNote, NoteName(what), "");
    Start();
}

static void SignInAs(const char *code, const char *token, bool replays, bool debug) {
    LogIn(code);
    Answer(Next("POST", "/v1/auth/login"), 200, Session(code, token, replays, debug));
    Answer(Next("GET", "/v1/me"), 200, User(code, replays, debug));
    Quiet();
}

static void SignOut() {
    sloppi_client_logout();
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Quiet();
}

static void StartMatch(const char *id) {
    {
        auto &c = Client();
        std::lock_guard<std::mutex> lk(c.mu);
        c.match = {};
        c.last_match_was_sloppi = c.match.active = true;
        c.match.match_id = id;
        c.match.mode = "ranked";
    }
    sloppi_client_on_match_start();
}
static void EndMatch(const char *id, bool desync) {
    if (desync) netplay::telemetry::log += kKnownLine;
    if (Client().match.match_id != id || !Client().match.active) StartMatch(id);
    const int32_t stocks[4] = {2, 0}, damage[4] = {};
    sloppi_client_on_match_end(0, 100, 0x1234, 2, stocks, damage, desync ? 1 : 0);
}

static std::string Text(int setting) { return sloppi_client_upload_text(setting); } // the menu draws the switch
static int Is(int setting) { // 1: on, 2: turned on and waiting for the server, 0: off, for whatever reason
    std::lock_guard<std::mutex> lk(Client().mu);
    const auto now = Client().SwitchLocked((sloppi::Upload)setting);
    return now == SloppiClient::kOn ? 1 : now == SloppiClient::kWaiting ? 2 : 0;
}
// The player looks at the switch and presses it, if it is not already as wanted. "Off" is also tested when the switch can't say ON.
static void Turn(int setting, bool on) {
    const std::string says = Text(setting);
    if (on ? says == "OFF" : says == "ON" || says == "WAITING") {
        Expect(sloppi_client_press_upload(setting) == 1, "the switch does not work: " + says);
    } else if (!on) {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().RefuseLocked((sloppi::Upload)setting, Client().consent.Account());
    }
}

static std::shared_ptr<Call> NextChange(const char *key, bool on, const char *token = kTokenA, uint64_t number = 1) {
    auto call = Next("PATCH", "/v1/me/privacy");
    json change{{key, on}};
    if (on) change[key + std::string("_id")] = Id(number);
    Expect(json::parse(call->body) == change, "wrong change: " + call->body);
    Expect(call->token == token, "a change under another session");
    return call;
}
static const char *const kR = "opt_in_replays", *const kD = "opt_in_debug";

static std::shared_ptr<Call> ResultThen(const char *id, const char *token = kTokenA) {
    auto call = Next("POST", "/v1/matches/" + std::string(id) + "/result");
    Expect(call->token == token, "a result under another session");
    return call;
}
// An upload names the permission under which its match was played.
static std::shared_ptr<Call> NextPost(const char *kind, uint64_t number = 1) {
    auto call = Next("POST", std::string("/v1/uploads/") + kind);
    Expect(call->permission == Id(number), std::string("the upload names another permission: ") + call->permission);
    return call;
}
// Right before it the client asks once more what the account allows.
static std::shared_ptr<Call> NextUpload(const char *kind, bool replays = true, bool debug = true, const char *code = "ALPHA#1") {
    Answer(Next("GET", "/v1/me"), 200, User(code, replays, debug));
    return NextPost(kind);
}
static void Leaderboard() { Answer(Next("GET", "/v1/leaderboard?mode=unranked&region=global&limit=20"), 200, "{\"entries\":[]}"); }

// ---------------------------------------------------------------------------------------------------------------- watching
// "Let others watch my matches": the server keeps it, the game shows what the server said and sends what the player presses.
static std::string Watch() { return sloppi_client_watch_text(); } // the menu draws the row
static std::string Watches(const char *code, bool allow) {
    json user = json::parse(User(code, false, false));
    user["allow_watching"] = allow;
    return user.dump();
}
// The row comes onto the screen, and the game asks what counts now.
static void Look(const std::string &answer) {
    sloppi_client_hide_uploads();
    Watch();
    Answer(Next("GET", "/v1/me"), 200, answer);
    Quiet();
}
static std::shared_ptr<Call> NextWatch(bool allow, const char *token = kTokenA) {
    auto call = Next("PATCH", "/v1/me/watching");
    Expect(json::parse(call->body) == json{{"allow_watching", allow}}, "wrong change: " + call->body);
    Expect(call->token == token, "a change under another session");
    return call;
}

static void Watching() {
    Fresh("watching: signed out, and a server that does not have the setting");
    Expect(Watch() == "SIGN IN" && !sloppi_client_press_watch(), "signed out");
    Quiet();
    SignInAs("ALPHA#1", kTokenA, false, false);
    Look(User("ALPHA#1", false, false));
    Expect(Watch() == "NOT YET", "an old server: " + Watch());
    Expect(!sloppi_client_press_watch(), "a press on NOT YET changed something");
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false)); // it only asks again
    Quiet();
    Turn(kReplay, true); // uploads are as before
    Answer(NextChange(kR, true), 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Is(kReplay) == 1, "uploads with an old server");
    Stop();

    Fresh("watching: off and on again, and quick presses");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Look(Watches("ALPHA#1", true));
    Expect(Watch() == "ON", "not on: " + Watch());
    Expect(sloppi_client_press_watch() == 1, "the row does not work");
    Expect(Watch() == "SENDING" && !sloppi_client_press_watch(), "a second press while the first is on its way");
    Answer(NextWatch(false), 200, Watches("ALPHA#1", false));
    Quiet();
    Expect(Watch() == "OFF", "not off: " + Watch());
    SloppiClient::look_ms = 60000; // nobody has had the time to read OFF
    Expect(!sloppi_client_press_watch() && Watch() == "OFF", "on again at once");
    Quiet();
    SloppiClient::look_ms = 0;
    Expect(sloppi_client_press_watch() == 1, "it can't be turned on again");
    Answer(NextWatch(true), 200, Watches("ALPHA#1", true));
    Quiet();
    Expect(Watch() == "ON", "not on again");
    Command again{CmdKind::RefreshMe}; // changed on the website, and heard after the row was drawn
    again.i1 = 1;
    Client().Enqueue(std::move(again));
    Answer(Next("GET", "/v1/me"), 200, Watches("ALPHA#1", false));
    Quiet();
    Expect(!sloppi_client_press_watch(), "a press changed what the screen did not say");
    Quiet();
    Expect(Watch() == "OFF", "the new answer does not show");
    Stop();

    Fresh("watching: a change that the server does not confirm");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Look(Watches("ALPHA#1", true));
    Watch();
    sloppi_client_press_watch();
    Answer(NextWatch(false), 0); // no answer: it may or may not have arrived
    auto asked = Next("GET", "/v1/me");
    Expect(Watch() == "CHECKING", "it shows what nobody knows: " + Watch());
    Expect(std::string(sloppi_client_watch_help()).find("DID NOT GO THROUGH") != std::string::npos, "the player is not told");
    Answer(asked, 500);
    Quiet();
    Expect(Watch() == "CHECKING" && !sloppi_client_press_watch(), "it shows what nobody knows");
    Answer(Next("GET", "/v1/me"), 200, Watches("ALPHA#1", true));
    Quiet();
    Expect(Watch() == "ON" && sloppi_client_press_watch() == 1, "no second try");
    Answer(NextWatch(false), 200, Watches("BRAVO#2", false)); // about another account
    Answer(Next("GET", "/v1/me"), 200, Watches("ALPHA#1", false));
    Quiet();
    Expect(Watch() == "OFF", "what the server says does not show");
    sloppi_client_press_watch();
    Answer(NextWatch(true), 401);
    Quiet();
    Expect(Watch() == "SIGN IN", "a session that has ended stays signed in");
    Stop();

    Fresh("watching: another account signs in while a change is on its way");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Look(Watches("ALPHA#1", true));
    Watch();
    sloppi_client_press_watch();
    auto old = NextWatch(false);
    sloppi_client_logout();
    Expect(Watch() == "SIGN IN", "still ALPHA's: " + Watch());
    LogIn("BRAVO#2");
    Answer(old, 200, Watches("ALPHA#1", false));
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, false, false));
    Answer(Next("GET", "/v1/me"), 200, Watches("BRAVO#2", true));
    Quiet();
    Look(Watches("BRAVO#2", true));
    Expect(Watch() == "ON", "ALPHA's answer counts for BRAVO: " + Watch());
    // And one that has not left the game yet when its session ends is not sent.
    sloppi_client_fetch_leaderboard("unranked");
    auto busy = Next("GET", "/v1/leaderboard?mode=unranked&region=global&limit=20");
    Expect(sloppi_client_press_watch() == 1, "the row does not work for BRAVO");
    sloppi_client_logout();
    Answer(busy, 200, "{\"entries\":[]}");
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Stop();
}

// ---------------------------------------------------------------------------------------------------------------- consent
static void OldAnswers() {
    Fresh("an older opt-in answer after a newer opt-out");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Turn(kReplay, true);
    Expect(Is(kReplay) == 2, "on before the server confirmed it");
    auto on = NextChange(kR, true);
    Turn(kReplay, false);
    Answer(on, 200, User("ALPHA#1", true, false));
    auto off = NextChange(kR, false);
    Expect(Is(kReplay) == 0, "the old answer turned uploads on");
    Expect(Saved().find("uploads_refused") != std::string::npos, "the refusal is not saved while the server does not know it");
    Answer(off, 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Is(kReplay) == 0 && Saved().find("uploads_refused") == std::string::npos, "not settled");
    Stop();

    Fresh("an older account answer after a newer opt-out");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Expect(Is(kReplay) == 1 && Is(kLog) == 1, "the account's settings are not used");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    auto me = Next("GET", "/v1/me");
    Turn(kReplay, false);
    Expect(Is(kReplay) == 0, "off does not count at once");
    Answer(me, 200, User("ALPHA#1", true, true));
    auto off2 = NextChange(kR, false);
    Expect(Is(kReplay) == 0 && Is(kLog) == 1, "the old answer changed the setting");
    Answer(off2, 200, User("ALPHA#1", false, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 1, "not settled");
    Stop();
}

static void Repeats() {
    Fresh("a refusal is repeated until it is confirmed");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Turn(kLog, false);
    Answer(NextChange(kD, false), 500);
    Expect(Is(kLog) == 0, "a failed opt-out turned uploads on");
    Quiet();
    for (int i = 0; i < 3; ++i) { // the account still says on, because the server never stored the change
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        Answer(NextChange(kD, false), i == 0 ? 0 : i == 1 ? 503 : 200, i == 2 ? User("ALPHA#1", true, false) : "");
        Expect(Is(kLog) == 0 && Is(kReplay) == 1, "a failed opt-out turned uploads on");
    }
    Quiet();
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Quiet();
    // Without a refresh it is sent again after a while.
    Turn(kLog, false);
    Answer(NextChange(kD, false), 0);
    Quiet();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Expect(Client().privacy_retry_ms > SloppiClient::NowMs() + 10000, "no time to try again");
        Client().privacy_retry_ms = 1;
    }
    Client().cv.notify_all();
    Answer(NextChange(kD, false), 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Client().privacy_retry_ms == 0, "still trying");
    Stop();
}

static void Uploads() {
    Fresh("uploads go out under the session and settings they were made with");
    SignInAs("ALPHA#1", kTokenA, true, true);
    EndMatch("m-1", true);
    Answer(ResultThen("m-1"), 200);
    Leaderboard();
    auto replay = NextUpload("replay");
    Expect(replay->token == kTokenA && replay->body.find("SLRP") != std::string::npos && replay->body.find("m-1") != std::string::npos, "wrong replay upload");
    Answer(replay, 200);
    auto log = NextUpload("logtail");
    Expect(log->token == kTokenA && log->body.find(kKnownLine) != std::string::npos, "wrong log upload");
    Answer(log, 200);
    Quiet();

    test = "an upload that waited when uploads were turned off";
    EndMatch("m-2", true);
    auto result = ResultThen("m-2");
    Turn(kReplay, false);
    Turn(kLog, false);
    Answer(result, 200);
    Leaderboard(); // and no upload
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
    Answer(NextChange(kD, false), 200, User("ALPHA#1", false, false));
    Quiet();

    test = "opt-out, then opt-in: what waited stays unsent";
    Turn(kReplay, true);
    Answer(NextChange(kR, true), 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Is(kReplay) == 1, "not on");
    auto &c = Client();
    c.Enqueue(Command{CmdKind::RefreshMe});
    auto hold = Next("GET", "/v1/me");
    EndMatch("m-3", false);
    // Off and on again, and confirmed before the upload's turn comes: it is behind both in the queue.
    const auto choices_first = [&] {
        std::lock_guard<std::mutex> lk(c.mu);
        std::stable_partition(c.queue.begin(), c.queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::SetPrivacy; });
    };
    Turn(kReplay, false);
    Expect(Text(kReplay) == "OFF" && !sloppi_client_press_upload(kReplay) && Status().find("has not heard") != std::string::npos, "it turns uploads on before the server has heard the \"off\": " + Status());
    choices_first();
    Answer(hold, 200, User("ALPHA#1", true, false));
    const auto off = NextChange(kR, false);
    Answer(off, 200, User("ALPHA#1", false, false, 2));
    const auto third = ResultThen("m-3");
    Turn(kReplay, true);
    choices_first();
    Expect(Is(kReplay) == 2, "on before the server confirmed it");
    Answer(third, 200);
    Answer(NextChange(kR, true, kTokenA, 2), 200, User("ALPHA#1", true, false, 3));
    Leaderboard(); // and no upload, although the setting is on
    Quiet();
    Expect(Is(kReplay) == 1, "not on again");
    Stop();
}

// Every match stays on this PC. That sends nothing: not now, not when uploads are turned on later, and not after a new start.
static void KeptButNotSent() {
    Fresh("a match that was played while uploads were off stays here and is never sent");
    using netplay::telemetry::kept;
    const int before = kept;
    const auto file = [&](int n) { return folder / "replays" / ("replay_" + std::to_string(before + n) + ".slrp"); };
    const auto number = [&](int n) { return "KEPT" + std::to_string(1000 + (before + n) % 9000); };
    SignInAs("ALPHA#1", kTokenA, false, false);
    EndMatch("m-off", true);
    Answer(ResultThen("m-off"), 200);
    Leaderboard();
    Quiet(); // no upload
    Expect(kept == before + 1 && std::filesystem::exists(file(1)), "the match is not kept");
    // A rematch, and a match by Direct IP: the server knows neither.
    const int32_t stocks[4] = {1, 0}, damage[4] = {};
    sloppi_client_on_match_start();
    sloppi_client_on_match_end(0, 100, 0x1234, 2, stocks, damage, 0);
    Quiet();
    Expect(kept == before + 2 && std::filesystem::exists(file(2)), "a match that the server doesn't know is not kept");

    test = "turned on while a match is running: that match is not sent either";
    StartMatch("m-between");
    Turn(kReplay, true);
    Answer(NextChange(kR, true), 200, User("ALPHA#1", true, false));
    Quiet(); // nothing of the matches before
    Expect(Is(kReplay) == 1, "not on");
    EndMatch("m-between", false);
    Answer(ResultThen("m-between"), 200);
    Leaderboard();
    Quiet();

    test = "only the match that was played while uploads were on is sent";
    EndMatch("m-on", false);
    Answer(ResultThen("m-on"), 200);
    Leaderboard();
    auto upload = NextUpload("replay", true, false);
    Expect(upload->body.find(number(4)) != std::string::npos && upload->body.find("m-on") != std::string::npos, "not the match that was just played");
    for (int n = 1; n <= 3; ++n) Expect(upload->body.find(number(n)) == std::string::npos, "an earlier match is sent");
    Answer(upload, 200);
    Quiet();

    test = "after a new start the kept matches are still not sent";
    Stop();
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Quiet();
    for (int n = 1; n <= 4; ++n) Expect(std::filesystem::exists(file(n)), "a kept match is gone");
    Expect(kept == before + 4, "a match too many");
    Stop();
}

// Turned off under My account, or the server can't say: a running game sends nothing more. The replay and the log are asked for one by one.
static void AskedBeforeEachUpload() {
    for (const int how : {0, 1, 2, 3}) {
        Fresh("uploads that were turned off elsewhere");
        SignInAs("ALPHA#1", kTokenA, true, true);
        EndMatch("m-1", true);
        Answer(ResultThen("m-1"), 200);
        Leaderboard();
        if (how == 0) Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false)); // and not even a question for the log
        if (how == 1) Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, true)), Answer(NextUpload("logtail", false, true), 200);
        if (how == 2) Answer(Next("GET", "/v1/me"), 0), Answer(NextUpload("logtail"), 200); // the replay is not sent later either
        if (how == 3) Answer(Next("GET", "/v1/me"), 200, "[]"), Answer(Next("GET", "/v1/me"), 500);
        Quiet();
        Expect(Is(kReplay) == (how >= 2) && Is(kLog) == (how >= 1), "wrong switches");
        Stop();
    }

    Fresh("the session ends when it is asked before an upload");
    SignInAs("ALPHA#1", kTokenA, true, true);
    EndMatch("m-2", true);
    Answer(ResultThen("m-2"), 200);
    Leaderboard();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().online_base_id = "m-2"; // the rematch
    }
    Answer(Next("GET", "/v1/me"), 401);
    Answer(Next("GET", "/v1/me"), 401);
    Quiet();
    Expect(sloppi_client_is_signed_in(), "that ends the rematch");
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().online_base_id.clear();
    }
    Stop();
}

// The rules by themselves, without the client around them.
static void ConsentAlone() {
    test = "the rules of sloppi_consent.h";
    for (const auto kind : {sloppi::kReplays, sloppi::kDebug}) {
        sloppi::Consent c;
        c.SignedIn("ALPHA#1");
        const auto before = c.Now();
        const auto off = c.Decide(kind, false);
        c.Confirmed("ALPHA#1", kind, off, false, Id(2)); // nothing is refused any more, so only the number of the decision is left
        c.ServerSays(true, true, before, {Id(1), Id(1)});
        Expect(!c.On(kind) && c.On(kind == sloppi::kReplays ? sloppi::kDebug : sloppi::kReplays), "an answer from before a decision counts");
        c.ServerSays(true, true, c.Now(), {Id(1), Id(1)});
        Expect(c.On(kind), "a new answer does not count");
        const auto old = c.Now();
        c.SignedIn("BRAVO#2");
        c.ServerSays(true, true, old, {Id(1), Id(1)});
        Expect(!c.On(kind), "an answer to another session counts");
    }
    for (const auto kind : {sloppi::kReplays, sloppi::kDebug}) { // the server's ids
        const auto other = kind == sloppi::kReplays ? sloppi::kDebug : sloppi::kReplays;
        sloppi::Consent c;
        c.SignedIn("ALPHA#1");
        const auto before = c.Now();
        c.Confirmed("ALPHA#1", kind, c.Decide(kind, false), false, Id(4));
        c.ServerSays(true, true, before, {Id(5), Id(6)});
        Expect(!c.On(kind) && c.Id(kind) == Id(kind == sloppi::kReplays ? 5 : 6), "a late answer has the id all the same");
        c.ServerSays(true, true, c.Now(), {Id(5), Id(6)});
        const auto first = c.Allows(kind), others = c.Allows(other);
        c.ServerSays(true, true, c.Now(), {Id(5), Id(6)});
        Expect(first.permit && others.permit && c.StillAllows(kind, first) && c.StillAllows(other, others), "the same answer ends a permission");
        std::array<std::string, 2> ids = {Id(5), Id(6)};
        ids[kind] = Id(8);
        c.ServerSays(true, true, c.Now(), ids);
        Expect(c.On(kind) && !c.StillAllows(kind, first) && c.StillAllows(other, others), "off and on again elsewhere, and an older match is still allowed");
        ids[kind].clear();
        c.ServerSays(true, true, c.Now(), ids);
        Expect(!c.On(kind) && c.On(other) && !c.Allows(kind).permit, "on without an id");
        c.ServerSays(true, true, c.Now(), {Id(5), Id(6)});
        const uint64_t decision = (c.Decide(kind, false), c.Confirmed("ALPHA#1", kind, c.Now()[kind], false, Id(9)), c.Decide(kind, true));
        c.Confirmed("ALPHA#1", kind, decision, true, "");
        Expect(!c.On(kind), "an \"on\" counts without the id that it gives");
        c.Confirmed("ALPHA#1", kind, decision, true, Id(10));
        Expect(c.On(kind) && c.Allows(kind).id == Id(10) && !c.StillAllows(kind, first), "the new permission is not the one that the server named");
    }
}

static void DuringAnUpload() {
    for (const int setting : {kReplay, kLog}) {
        Fresh("opt-out while an upload is being cleaned");
        SignInAs("ALPHA#1", kTokenA, true, true);
        netplay::sanitize::while_cleaning = [setting] { // the first question was answered with yes
            Turn(setting, false);
            netplay::sanitize::while_cleaning = nullptr;
        };
        if (setting == kLog) Turn(kReplay, false), Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true)), Quiet();
        EndMatch("m-4", setting == kLog);
        Answer(ResultThen("m-4"), 200);
        Leaderboard();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", setting == kReplay, true)); // and no upload
        Answer(NextChange(setting == kLog ? kD : kR, false), 200, User("ALPHA#1", false, false));
        Quiet();
        Expect(Is(setting) == 0, "on");
        Stop();
    }

    Fresh("opt-out while the server reads an upload");
    SignInAs("ALPHA#1", kTokenA, true, false);
    EndMatch("m-5", false);
    Answer(ResultThen("m-5"), 200);
    Leaderboard();
    auto upload = NextUpload("replay", true, false);
    Turn(kReplay, false);
    EndMatch("m-6", false); // the next match is not uploaded
    Answer(upload, 403, "{\"detail\":\"User has not opted in to replay uploads.\"}");
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Answer(ResultThen("m-6"), 200);
    Leaderboard();
    Stop();
}

static void Enabling() {
    Fresh("turning uploads on needs the server");
    SignInAs("ALPHA#1", kTokenA, false, false);
    for (const auto &answer : std::vector<std::pair<int, std::string>>{{0, ""}, {500, "no"}, {200, "{}"}, {200, "not json"}, {200, User("ALPHA#1", false, false)}}) {
        Turn(kReplay, true);
        Answer(NextChange(kR, true), answer.first, answer.second);
        Quiet();
        Expect(Is(kReplay) == 0, "on after " + answer.second);
        // Nobody knows what the server stored, and the setting shows OFF: so off is what the server is told next.
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
        Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
        Quiet();
        Expect(Is(kReplay) == 0, "the account turned on what had failed");
    }
    Turn(kReplay, true);
    auto on = NextChange(kR, true);
    EndMatch("m-7", false); // a match that ends while the setting waits is not uploaded
    Answer(on, 200, User("ALPHA#1", true, false));
    Answer(ResultThen("m-7"), 200);
    Leaderboard();
    Quiet();
    Expect(Is(kReplay) == 1, "not on");
    Stop();
}

static void OnlyItsOwnAnswer() {
    Fresh("an account answer does not confirm a newer opt-in");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    auto me = Next("GET", "/v1/me");
    Turn(kReplay, true);
    Answer(me, 200, User("ALPHA#1", true, false)); // as it was before the player's decision, for whatever reason
    auto on = NextChange(kR, true);
    Expect(Is(kReplay) == 2, "on before the server confirmed it");
    Answer(on, 500);
    Answer((Quiet(), Client().Enqueue(Command{CmdKind::RefreshMe}), Next("GET", "/v1/me")), 200, User("ALPHA#1", true, false));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Expect(Is(kReplay) == 0, "on after a failure");
    Stop();
}

static void SeparateSettings() {
    Fresh("the two settings do not touch each other");
    SignInAs("ALPHA#1", kTokenA, true, false);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    auto me = Next("GET", "/v1/me");
    Turn(kLog, true); // newer than the question
    Answer(me, 200, User("ALPHA#1", false, false)); // replays were turned off on the website
    auto on = NextChange(kD, true);
    Expect(Is(kReplay) == 0 && Is(kLog) == 2, "the answer for one setting was lost, or used for the other");
    Turn(kReplay, false);
    Answer(on, 200, User("ALPHA#1", false, true));
    auto off = NextChange(kR, false);
    Expect(Is(kLog) == 1, "a decision about replays stopped the debug setting");
    Answer(off, 0);
    Expect((Quiet(), Is(kLog)) == 1 && Is(kReplay) == 0, "a failure of one setting changed the other");
    Stop();
}

static void Sessions() {
    Fresh("sign-out while an upload waits");
    SignInAs("ALPHA#1", kTokenA, true, true);
    EndMatch("m-8", true);
    auto result = ResultThen("m-8");
    sloppi_client_logout();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads stay on after signing out");
    Answer(result, 200);
    Leaderboard(); // and no upload
    auto out = Next("POST", "/v1/auth/logout");
    Expect(out->token == kTokenA, "the server is not told which session ended");
    Answer(out, 200);
    Quiet();

    test = "an account answer after sign-out";
    SignInAs("ALPHA#1", kTokenA, true, true);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    auto me = Next("GET", "/v1/me");
    sloppi_client_logout();
    Answer(me, 200, User("ALPHA#1", true, true));
    auto out2 = Next("POST", "/v1/auth/logout");
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads on again before the server knows of the sign-out");
    Expect(Client().consent.Account().empty(), "an old answer signed the account in again");
    Answer(out2, 200);
    Quiet();
    Expect(Is(kReplay) == 0 && !sloppi_client_is_signed_in() && Saved().find("ALPHA#1") == std::string::npos, "signed in again by an old answer");

    test = "a sign-in answer after sign-out";
    LogIn("ALPHA#1");
    auto login = Next("POST", "/v1/auth/login");
    sloppi_client_logout();
    Answer(login, 200, Session("ALPHA#1", kTokenA, true, true));
    auto drop = Next("POST", "/v1/auth/logout");
    Expect(drop->token == kTokenA, "the unwanted session stays open");
    Answer(drop, 200);
    Quiet();
    Expect(Is(kReplay) == 0 && !sloppi_client_is_signed_in(), "signed in by an old answer");

    test = "another account while uploads wait";
    SignInAs("ALPHA#1", kTokenA, true, true);
    EndMatch("m-9", true);
    auto held = ResultThen("m-9");
    sloppi_client_logout();
    LogIn("BRAVO#2");
    Answer(held, 200);
    Leaderboard(); // and no upload of the first account
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, true, true));
    Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", true, true));
    Quiet(); // nor after the second one, which allows uploads, has signed in
    Expect(Is(kReplay) == 1 && Is(kLog) == 1, "the second account's settings are not used");

    test = "another account without signing out first";
    EndMatch("m-10", false);
    auto &c = Client();
    auto first = Next("POST", "/v1/matches/m-10/result"); // on its way
    LogIn("ALPHA#1");
    {
        std::lock_guard<std::mutex> lk(c.mu); // the sign-in comes before the upload
        std::stable_partition(c.queue.begin(), c.queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::Login; });
    }
    Expect(first->token == kTokenB, "a result under another session");
    Answer(first, 200);
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    Leaderboard();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Quiet(); // the replay was the second account's

    test = "an expired session";
    EndMatch("m-11", false);
    auto r = ResultThen("m-11");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    {
        std::lock_guard<std::mutex> lk(c.mu);
        std::stable_partition(c.queue.begin(), c.queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::RefreshMe; });
    }
    Answer(r, 200);
    Answer(Next("GET", "/v1/me"), 401);
    Leaderboard();
    Quiet();
    Expect(!sloppi_client_is_signed_in() && Is(kReplay) == 0, "still signed in");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Quiet();
    Expect(Is(kReplay) == 1, "the same account can't go on");
    Stop();
}

static void Refusals() {
    Fresh("a refusal outlives a restart");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Turn(kReplay, false);
    Answer(NextChange(kR, false), 0);
    Stop();
    Start();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on before the server was asked");
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 0);
    Expect(Is(kReplay) == 0, "the restart turned uploads on");
    Quiet();
    Expect(Is(kLog) == 1, "the other setting is off");

    test = "turned on while an earlier refusal is still to be sent";
    Turn(kReplay, false);
    Answer(NextChange(kR, false), 0);
    Stop();
    Start();
    auto me = Next("GET", "/v1/me");
    Expect(Text(kReplay) == "OFF" && !sloppi_client_press_upload(kReplay), "on before the server has heard the \"off\"");
    Answer(me, 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true, 2));
    Quiet();
    Turn(kReplay, true);
    Answer(NextChange(kR, true, kTokenA, 2), 200, User("ALPHA#1", true, true, 3));
    Quiet(); // and no older refusal behind it
    Expect(Is(kReplay) == 1, "it stays off");
    Turn(kReplay, false);
    Answer(NextChange(kR, false), 0);
    Stop();

    test = "a refusal at a start without a connection";
    Start();
    Answer(Next("GET", "/v1/me"), 0);
    Quiet();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Expect(Client().privacy_retry_ms != 0, "the server is never told");
        if (Client().privacy_retry_ms) Client().privacy_retry_ms = 1;
    }
    Client().cv.notify_all();
    Answer(NextChange(kR, false), 0);
    Answer(Next("GET", "/v1/me"), 0); // nor does it know yet what the account allows
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(kReplay) == "OFF" && Text(kLog) == "CHECKING", "wrong switches without a connection");

    test = "a refusal outlives signing out and in";
    sloppi_client_logout();
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Quiet();
    SignInAs("BRAVO#2", kTokenB, true, false);
    Expect(Is(kReplay) == 1, "one account's refusal counts for another one");
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Is(kReplay) == 0, "signing in turned uploads on");

    test = "a refusal while a sign-in is on its way";
    sloppi_client_logout();
    Answer(Next("POST", "/v1/auth/logout"), 200);
    LogIn("ALPHA#1");
    auto login = Next("POST", "/v1/auth/login");
    Turn(kLog, false);
    Answer(login, 200, Session("ALPHA#1", kTokenA, true, true));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kD, false), 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Is(kLog) == 0 && Is(kReplay) == 1, "the sign-in answer won");

    test = "a refusal of an account that has signed out meanwhile";
    Turn(kReplay, false);
    auto off = NextChange(kR, false);
    sloppi_client_logout();
    Answer(off, 0);
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Quiet();
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Stop();
}

// Random players, connections and answers. The rules must hold in every order.
static void AnyOrder() {
    int uploads = 0, changes = 0, after_all = 0;
    for (unsigned seed = 1; seed <= 300; ++seed) {
        const std::string name = "any order, seed " + std::to_string(seed);
        Fresh(name.c_str());
        std::mt19937 random(seed);
        auto chance = [&](unsigned percent) { return random() % 100 < percent; };
        bool server[2] = {chance(50), chance(50)}, wanted[2] = {server[0], server[1]};
        uint64_t number[2] = {1, 1}; // the server's
        const char *const keys[2] = {kR, kD};
        const auto account = [&] {
            json j = json::parse(User("ALPHA#1", server[0], server[1]));
            for (int k : {0, 1}) j[keys[k] + std::string("_id")] = Id(number[k]);
            return j;
        };
        const auto store = [&](const json &change) { // false: refused
            for (int k : {0, 1}) {
                if (!change.contains(keys[k])) continue;
                const bool on = change[keys[k]];
                if (on && change[keys[k] + std::string("_id")] != Id(number[k])) return false;
                if (!on || !server[k]) ++number[k];
                server[k] = on;
            }
            return true;
        };
        int turned_off[2] = {0, 0}, now = 0; // the match counter when each setting was last turned off
        SignInAs("ALPHA#1", kTokenA, server[0], server[1]);
        auto play = [&] {
            const int k = random() % 2;
            if (chance(12)) {
                if (!wanted[k] && Client().consent.Refuses((sloppi::Upload)k)) return Expect(!sloppi_client_press_upload(k), "on before the server has heard the \"off\"");
                wanted[k] = !wanted[k];
                Turn(k, wanted[k]);
                if (!wanted[k]) turned_off[k] = now;
                ++changes;
            } else if (chance(65)) {
                EndMatch(("m-" + std::to_string(++now)).c_str(), true);
            } else {
                Client().Enqueue(Command{CmdKind::RefreshMe});
            }
        };
        bool online = true;
        std::vector<json> adrift; // changes that the client has given up, and that can reach the server at any later time
        const auto arrives = [&] {
            const size_t n = random() % adrift.size();
            store(adrift[n]);
            adrift.erase(adrift.begin() + n);
            ++after_all;
        };
        for (int step = 0;; ++step) {
            if (!adrift.empty() && chance(10)) arrives();
            // The player acts only while the client has nothing to do or waits for an answer (below). Otherwise a request made just before
            // a change could look like one made after it.
            auto call = NextIfAny();
            if (step >= 40) online = true; // later the connection stays up, until everything is done
            else if (!call) play(), call = NextIfAny();
            if (!call && step >= 40) break;
            if (!call) continue;
            json saw = account(); // read before the answer is on its way
            if (step < 40 && chance(5)) online = !online;
            int status = online ? 200 : 0;
            if (call->path == "/v1/me/privacy" && !online && chance(50)) {
                adrift.push_back(json::parse(call->body)); // later, or never while this lasts
            } else if (call->path == "/v1/me/privacy") { // stored, even if the answer is lost
                if (!store(json::parse(call->body))) status = online ? 409 : 0;
                saw = account();
            }
            const bool replay = call->path == "/v1/uploads/replay", log = call->path == "/v1/uploads/logtail";
            if (replay || log) {
                ++uploads;
                const int match = std::atoi(call->body.c_str() + call->body.find("\r\n\r\nm-") + 6);
                Expect(wanted[log], "sent although the player had turned it off");
                Expect(match > turned_off[log], "sent something from before the player turned it off");
            }
            for (int more = 0; step < 40 && more < 2; ++more)
                if (chance(50)) play(); // while the answer is on its way
            if (failures) return Answer(call, 0), Stop();
            for (int k : {0, 1})
                if (!wanted[k]) Expect(Is(k) == 0, "shown as on after the player turned it off");
            if (call->path == "/v1/me/privacy" && !status) // an "on" that failed: the switch says OFF, and that is what the player knows
                for (int k : {0, 1})
                    if (json::parse(call->body).value(keys[k], false)) wanted[k] = false, turned_off[k] = now;
            Answer(call, status, saw.dump());
        }
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            if (Client().privacy_retry_ms) Client().privacy_retry_ms = 1;
        }
        // At rest the server must know every refusal, also if older requests arrive only after that.
        const auto rest = [&] {
            for (int round = 0; round < 6; ++round) {
                auto call = NextIfAny();
                if (!call) continue;
                if (call->path == "/v1/me/privacy") {
                    if (!store(json::parse(call->body))) {
                        Answer(call, 409);
                        continue;
                    }
                }
                Answer(call, 200, account().dump());
            }
        };
        rest();
        while (!adrift.empty()) arrives();
        Client().Enqueue(Command{CmdKind::RefreshMe});
        rest();
        for (int k : {0, 1}) {
            if (!wanted[k]) Expect(!server[k] && Is(k) == 0, "the server was not told");
            if (Is(k)) Expect(server[k], "shown as on, and the server has it off");
        }
        Stop();
        if (failures) return;
    }
    test = "any order";
    Expect(uploads > 500 && changes > 500 && after_all > 30, "too little happened: " + std::to_string(uploads) + " uploads, " + std::to_string(changes) + " changes, " + std::to_string(after_all) + " requests after all");
}

// ---------------------------------------------------------------------------------------------------------------- the saved sign-in
static bool OnDisk(const std::string &text) {
    for (const auto &file : std::filesystem::directory_iterator(folder)) {
        std::ifstream in(file.path(), std::ios::binary);
        std::ostringstream all;
        all << in.rdbuf();
        if (all.str().find(text) != std::string::npos) return true;
    }
    return false;
}

// Keeps a file open, to see later what became of its text under any name or none.
class Witness {
public:
    explicit Witness(const char *name) {
        const auto path = folder / name;
#ifdef _WIN32
        file_ = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
        Expect(file_ != INVALID_HANDLE_VALUE, "test set-up");
#else
        file_ = std::fopen(path.string().c_str(), "rb");
        Expect(file_ != nullptr, "test set-up");
#endif
    }
    bool Holds(const std::string &what) {
        char text[4096];
#ifdef _WIN32
        DWORD size = 0;
        SetFilePointer(file_, 0, nullptr, FILE_BEGIN);
        ReadFile(file_, text, sizeof(text), &size, nullptr);
#else
        std::fflush(file_), std::rewind(file_);
        const size_t size = std::fread(text, 1, sizeof(text), file_);
#endif
        return std::string(text, size).find(what) != std::string::npos;
    }
#ifdef _WIN32
    ~Witness() { CloseHandle(file_); }

private:
    HANDLE file_;
#else
    ~Witness() { std::fclose(file_); }

private:
    FILE *file_;
#endif
};

static void SavedSignIn() {
    Fresh("the saved sign-in");
    SignInAs("ALPHA#1", kTokenA, true, false);
    Expect(!OnDisk(kTokenA) && !OnDisk(kPassword) && !OnDisk("access_token") && !OnDisk("auto_password"), "readable on the disk: " + Saved());
    Expect(Saved().find("ALPHA#1") != std::string::npos, "the account is not saved");
    Stop();
    Start();
    auto me = Next("GET", "/v1/me");
    Expect(me->token == kTokenA, "the token did not come back");
    Answer(me, 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Is(kReplay) == 1, "not signed in after a restart");
    sloppi_client_logout();
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Quiet();
    Expect(json::parse(Saved())["sign_in"] == "", "the sign-in is saved after signing out");
    Stop();

    test = "the sign-in saved by an older version";
    const std::string old = json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"auto_password", kPassword}, {"opt_in_replays", true},
                                 {"opt_in_debug", true}, {"region", "au"}}.dump(2);
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    {
        Witness text("sloppi_auth.json");
        Expect(text.Holds(kTokenA) && text.Holds(kPassword), "test set-up");
        Start();
        Expect(!text.Holds(kTokenA) && !text.Holds(kPassword), "the old text is not overwritten");
    }
    me = Next("GET", "/v1/me");
    Expect(me->token == kTokenA && sloppi_client_region() == 2, "the old settings are not used");
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on before the server was asked");
    Expect(!OnDisk(kTokenA) && !OnDisk(kPassword), "still readable on the disk: " + Saved());
    Answer(me, 200, User("ALPHA#1", false, false));
    Stop();
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Stop();

    test = "a sign-in this Windows user can't open";
    for (const char *sealed : {"", "AAAA", "not base64!", "AQAAANCMnd8BFdERjHoAwE/Cl+sBAAAA"}) {
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "ALPHA#1"}, {"sign_in", sealed}, {"region", "us"}}.dump();
        Start();
        Quiet(); // no request without a token
        Expect(sloppi_client_region() == 1 && Client().friend_code == "ALPHA#1" && Client().access_token.empty(), "wrong start");
        sloppi_client_set_region(2);
        Expect(json::parse(Saved())["sign_in"] == sealed && json::parse(Saved())["region"] == "au", "the sign-in is lost: Windows may open it next time");
        Stop();
    }

    test = "a damaged settings file";
    for (const char *text : {"", "{", "[]", "{\"friend_code\":7}", "{\"friend_code\":\"A\",\"uploads_refused\":5}"}) {
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << text;
        Start();
        Quiet();
        Expect(Client().access_token.empty() && Is(kReplay) == 0, "wrong start");
        Stop();
    }

    test = "a damaged settings file of an older version";
    for (const bool sign_in : {false, true}) {
        const std::string cut = old.substr(0, old.size() - 3);
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << cut;
        Start();
        Quiet();
        Witness text("sloppi_auth.json");
        if (sign_in) {
            LogIn("BRAVO#2");
            Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, false, false));
            Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", false, false));
            Answer(NextChange(kR, false, kTokenB), 200, User("BRAVO#2", false, false));
            Answer(NextChange(kD, false, kTokenB), 200, User("BRAVO#2", false, false));
            Quiet();
            Expect(!text.Holds(kTokenA) && !text.Holds(kPassword) && !OnDisk(kTokenA), "the old text is not overwritten");
            Expect(Saved().find("BRAVO#2") != std::string::npos, "the new sign-in is not saved");
        } else {
            sloppi_client_set_region(1);
            Expect(Saved() == cut, "replaced before anybody signed in");
            Expect(Status().find("sign in again") != std::string::npos, "the player is not told: " + Status());
        }
        Stop();
    }

    test = "a damaged settings file that is deleted while the game is open";
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << "{";
    Start();
    std::filesystem::remove(folder / "sloppi_auth.json");
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, false, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Answer(NextChange(kD, false), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Saved().find("ALPHA#1") != std::string::npos && Status().find("save") == std::string::npos, "nothing can be saved: " + Status());
    Stop();

    Fresh("what a damaged settings file had refused");
    Stop();
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << "{\"friend_code\":\"ALPHA#1\",\"uploads_ref";
    Start();
    Expect(Status().find("Uploads are off") != std::string::npos, "the player is not told: " + Status());
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on, and nobody knows what the player chose");
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
    Answer(NextChange(kD, false), 200, User("ALPHA#1", false, false));
    Quiet();
    Turn(kReplay, true);
    Answer(NextChange(kR, true), 200, User("ALPHA#1", true, false));
    Quiet();
    Expect(Is(kReplay) == 1, "the player can't turn it on again");
    Stop();

    Fresh("an account that auto mode made");
    Command cmd{CmdKind::Register, "ALPHA", kPassword};
    cmd.i1 = 1;
    cmd.intent = ++Client().auth_intent;
    Client().Enqueue(std::move(cmd));
    Answer(Next("POST", "/v1/auth/register"), 200, Session("ALPHA#1", kTokenA, false, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Client().auto_password == kPassword, "auto mode can't sign in again");
    Expect(!OnDisk(kPassword) && !OnDisk(kTokenA), "the password is on the disk");
    Stop();

    test = "the log";
    Expect(logged.find(kTokenA) == std::string::npos && logged.find(kPassword) == std::string::npos, "holds a token or password");
}

// The next saves fail while this exists: a folder that is not empty has the name of the file they write first.
struct NoSaving {
    std::filesystem::path in_the_way = folder / "sloppi_auth.json.new";
    NoSaving() {
        std::filesystem::create_directory(in_the_way);
        std::ofstream(in_the_way / "x") << "x";
    }
    ~NoSaving() {
        std::error_code ec;
        std::filesystem::remove_all(in_the_way, ec);
    }
};
static bool Leftovers() {
    for (const auto &file : std::filesystem::directory_iterator(folder))
        if (file.path().filename() != "sloppi_auth.json" && file.path().filename() != "sloppi_auth.json.lock" && file.path().filename() != "replays") return true;
    return false;
}
static void RetryNow() { // if the client means to try again at all
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        if (Client().save_retry_ms) Client().save_retry_ms = 1; // the worker need not wait in a test
    }
    Client().cv.notify_all();
}
static bool Soon(const std::function<bool()> &done) {
    for (int i = 0; i < 500 && !done(); ++i) {
        if (i % 20 == 0) RetryNow(); // more than once: Windows may still be deleting what was in the way
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return done();
}
static bool SavedSoon(const char *text) {
    return Soon([&] { return Saved().find(text) != std::string::npos; });
}

static void FailedSaves() {
    Fresh("a refusal that can't be saved at first");
    SignInAs("ALPHA#1", kTokenA, true, true);
    const std::string before = Saved();
    {
        NoSaving now;
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
        Expect(Is(kReplay) == 0 && Saved() == before, "wrong state");
        Expect(Status().find("can't save") != std::string::npos, "the player is not told: " + Status());
    }
    Expect(SavedSoon("uploads_refused"), "it is not tried again");
    Quiet();
    Expect(Status().find("can't save") == std::string::npos, "still says that it can't save");
    Stop();

    Fresh("a refusal that can't be saved before the game closes");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Stop();
        Expect(Saved().find("uploads_refused") == std::string::npos && Note().find("ALPHA#1") != std::string::npos, "not noted elsewhere: " + Note());
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        Answer(NextChange(kR, false), 0);
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 1, "the refusal is lost");
        Stop();
    }
    Start();
    Expect(Saved().find("uploads_refused") != std::string::npos && Note().find("ALPHA#1") != std::string::npos, "it is not in both places");
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 1, "the refusal is lost");
    Stop();
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, true));
    Quiet(); // the server knows, so nothing is refused any more
    Stop();

    Fresh("a refusal that can be saved only when the game closes");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
    }
    Stop();
    Expect(Saved().find("uploads_refused") != std::string::npos && Note().find("ALPHA#1") != std::string::npos, "not saved at the end");
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 1, "the refusal is lost");
    Stop();

    const std::string old = json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"region", "au"}}.dump(2);
    Fresh("an older version's sign-in that can't be saved at first");
    Stop();
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    {
        NoSaving now;
        Start();
        const auto me = Next("GET", "/v1/me");
        Expect(me->token == kTokenA, "not signed in");
        Answer(me, 200, User("ALPHA#1", false, false));
        Quiet();
        Expect(Saved() == old, "the old file was touched before the new one was safe");
    }
    Expect(SavedSoon("sign_in"), "it is not tried again");
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "still readable on the disk");
    Start();
    auto me = Next("GET", "/v1/me");
    Expect(me->token == kTokenA && sloppi_client_region() == 2, "the sign-in is lost");
    Answer(me, 200, User("ALPHA#1", false, false));
    Stop();

    test = "stopped right after an older version's file was replaced";
    std::ofstream(folder / "sloppi_auth.json.replaced", std::ios::binary) << old;
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Stop();
    Expect(!Leftovers(), "the plain text stays");

    test = "stopped half way through the replacement of an older version's file";
    std::filesystem::remove(folder / "sloppi_auth.json");
    std::ofstream(folder / "sloppi_auth.json.replaced", std::ios::binary) << old;
    std::ofstream(folder / "sloppi_auth.json.new", std::ios::binary) << "{\"friend";
    Start();
    me = Next("GET", "/v1/me");
    Expect(me->token == kTokenA, "the sign-in is lost");
    Answer(me, 200, User("ALPHA#1", false, false));
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "still readable on the disk");

    test = "an older version's file that could be neither replaced nor moved back";
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    {
        NoSaving now;
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
        Quiet();
        std::filesystem::rename(folder / "sloppi_auth.json", folder / "sloppi_auth.json.replaced"); // as the failed step left it
    }
    Soon([] { return !std::filesystem::exists(folder / "sloppi_auth.json.new"); });
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().SaveConfigLocked();
        Expect(Saved().find("sign_in") != std::string::npos, "the only copy was blanked before the new one was saved");
    }
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "still readable on the disk");

    Fresh("a refusal that nothing on this PC can keep");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        Registry(false);
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
        Expect(Is(kReplay) == 0 && Status() == "This PC can't save your upload choices. Trying again.", "the player is not told: " + Status());
        Registry(true);
    }
    Stop();

    Fresh("a region that can be saved only when the game closes");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        sloppi_client_set_region(2);
    }
    Stop();
    Expect(json::parse(Saved())["region"] == "au", "not saved at the end");

    Fresh("a note that can't be removed");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
    }
    Registry(false);
    Expect(SavedSoon("uploads_refused") && !Note().empty(), "wrong state");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true)); // the server knows, so it is not needed any more
    Quiet();
    Expect(Saved().find("uploads_refused") == std::string::npos, "wrong state");
    Expect(Status().find("save") == std::string::npos, "the player is told of something that does no harm: " + Status());
    Registry(true);
    Expect(Soon([] { return Note().empty(); }), "it is not tried again");
    Stop();

#ifdef _WIN32
    test = "an older version's file that can't be overwritten yet";
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    HANDLE kept = CreateFileW((folder / "sloppi_auth.json").c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Saved().find("sign_in") != std::string::npos && Leftovers(), "wrong state");
    Expect(Status().find("old copy") != std::string::npos, "the player is not told: " + Status());
    Stop();
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Status().find("old copy") != std::string::npos, "the player is not told at the next start: " + Status());
    CloseHandle(kept);
    Expect(Soon([] { return !Leftovers(); }) && !OnDisk(kTokenA), "it is not tried again");
    Quiet();
    Expect(Status().find("old copy") == std::string::npos, "still says so");
    Stop();

    test = "a blank old file that can't be deleted yet";
    std::ofstream(folder / "sloppi_auth.json.replaced", std::ios::binary) << old;
    kept = CreateFileW((folder / "sloppi_auth.json.replaced").c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Leftovers() && !OnDisk(kTokenA), "wrong state");
    CloseHandle(kept);
    Expect(Soon([] { return !Leftovers(); }), "it is not tried again before the next start");
    Stop();

    test = "a half-replaced file that another program holds";
    std::filesystem::remove(folder / "sloppi_auth.json");
    std::ofstream(folder / "sloppi_auth.json.replaced", std::ios::binary) << old;
    kept = CreateFileW((folder / "sloppi_auth.json.replaced").c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Quiet();
    Expect(Is(kReplay) == 0 && Status().find("Uploads are off") != std::string::npos, "treated as a first start");
    Stop();
    CloseHandle(kept);
    Start();
    me = Next("GET", "/v1/me");
    Expect(me->token == kTokenA, "the sign-in is lost");
    Answer(me, 200, User("ALPHA#1", false, false));
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "still readable on the disk");

    test = "a settings file that another program holds";
    const std::string mine = Saved();
    HANDLE held = CreateFileW((folder / "sloppi_auth.json").c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Quiet();
    Expect(Is(kReplay) == 0 && Status().find("Uploads are off") != std::string::npos, "treated as a first start");
    Stop();
    CloseHandle(held);
    Expect(Saved() == mine, "the file changed");

    test = "an older version's file that another program holds at the start";
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    held = CreateFileW((folder / "sloppi_auth.json").c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Quiet();
    sloppi_client_set_region(1);
    CloseHandle(held);
    sloppi_client_set_region(0);
    Expect(Saved() == old, "replaced before anybody signed in");
    {
        Witness text("sloppi_auth.json");
        LogIn("BRAVO#2");
        Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, false, false));
        Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", false, false));
        Answer(NextChange(kR, false, kTokenB), 200, User("BRAVO#2", false, false));
        Answer(NextChange(kD, false, kTokenB), 200, User("BRAVO#2", false, false));
        Quiet();
        Expect(!text.Holds(kTokenA) && !OnDisk(kTokenA) && !Leftovers(), "the old text is not overwritten");
    }
    Stop();

    test = "a Windows user name with any letters";
    {
        const std::wstring before = _wgetenv(L"APPDATA") ? _wgetenv(L"APPDATA") : L"";
        const std::string config = std::getenv("SSB64_SLOPPI_CONFIG");
        const auto home = folder / L"\x0416\x540D\x05D0";
        _putenv_s("SSB64_SLOPPI_CONFIG", "");
        _wputenv_s(L"APPDATA", home.c_str());
        for (bool again : {false, true}) {
            Start();
            if (again) Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
            else SignInAs("ALPHA#1", kTokenA, true, true);
            Quiet();
            Expect(Is(kReplay) == 1 && Status().find("save") == std::string::npos, "the settings are lost: " + Status());
            Stop();
        }
        Expect(std::filesystem::exists(home / "BattleShip-Remix" / "sloppi_auth.json"), "not saved there");
        _wputenv_s(L"APPDATA", before.c_str());
        _putenv_s("SSB64_SLOPPI_CONFIG", config.c_str());
        std::filesystem::remove_all(home);
    }

    test = "an older version's file that another program holds open";
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    held = CreateFileW((folder / "sloppi_auth.json").c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Saved() == old && !Leftovers(), "the old file was touched before the new one was safe");
    CloseHandle(held);
    Expect(SavedSoon("sign_in"), "it is not tried again");
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "still readable on the disk");
#else
    Fresh("an older version's sign-in that can't be protected");
    Stop();
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    sealing_fails = true;
    for (bool again : {false, true}) {
        Start();
        me = Next("GET", "/v1/me");
        Expect(me->token == kTokenA, "the sign-in is lost");
        Answer(me, 200, User("ALPHA#1", true, false));
        if (again) Answer(NextChange(kR, false), 0);
        Quiet();
        Expect(Saved() == old && !Leftovers(), "the only copy of the sign-in was replaced");
        Expect(Status().find("protect your sign-in") != std::string::npos, "the player is not told: " + Status());
        if (!again) {
            Turn(kReplay, false);
            Answer(NextChange(kR, false), 0);
        }
        Stop();
        Expect(Note().find("ALPHA#1") != std::string::npos, "the refusal is lost");
    }
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    sealing_fails = false;
    Expect(SavedSoon("sealed"), "it is not tried again");
    Stop();
    Expect(!OnDisk(kTokenA) && !Leftovers() && Note().empty(), "still readable on the disk");
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    sealing_fails = true;
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false));
    SignOut();
    Expect(!OnDisk(kTokenA) && !Leftovers(), "readable on the disk after signing out");
    sealing_fails = false;
    Stop();

    Fresh("a note that was written although Windows said no");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        note_half_works = true;
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
        note_half_works = false;
    }
    Expect(SavedSoon("uploads_refused") && Note().find("ALPHA#1") != std::string::npos, "it is not in both places");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
    Quiet();
    Expect(Note().empty() && Saved().find("uploads_refused") == std::string::npos, "the note stays, and nobody knows it");
    {
        NoSaving now;
        note_half_works = true;
        Turn(kLog, false);
        Answer(NextChange(kD, false), 200, User("ALPHA#1", false, false)); // the server knows it before the PC can save anything
        Quiet();
        Expect(Note().empty(), "the note stays, and nobody knows it");
        note_half_works = false;
    }
    Stop();

    Fresh("a sign-in that can't be protected");
    sealing_fails = true;
    SignInAs("ALPHA#1", kTokenA, false, false);
    Expect(!OnDisk(kTokenA) && json::parse(Saved())["sign_in"] == "", "saved as plain text");
    Expect(Status().find("protect your sign-in") != std::string::npos, "the player is not told: " + Status());
    sealing_fails = false;
    Expect(SavedSoon("sealed"), "it is not tried again");
    Stop();
#endif
}

// Several people play on one PC. ALPHA#1 refuses replays while nothing can be saved, the server never hears of it, and the game closes.
static void RefusesUnsaved() {
    SignInAs("ALPHA#1", kTokenA, true, false);
    Turn(kReplay, false);
    Answer(NextChange(kR, false), 0);
    Stop();
}
// BRAVO#2 comes first and keeps its own setting: a request to change it would stop the test. Then ALPHA#1 is back.
static void ThenOthersPlay() {
    Expect(Is(kReplay) == 1, "another account's refusal counts for this one");
    SignOut();
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Expect(Is(kReplay) == 0, "replays are on again, and the player never turned them on");
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Is(kReplay) == 0, "replays are on again, and the player never turned them on");
}

// The two cases of the review of 24 December 2026.
static void OthersAfterSignOut(bool restart) {
    Fresh("a refusal that could only be noted, and another account signs in first");
    SignInAs("ALPHA#1", kTokenA, true, false);
    SignOut();
    {
        NoSaving now;
        RefusesUnsaved();
    }
    Start();
    Quiet();
    SignInAs("BRAVO#2", kTokenB, true, false);
    if (restart) {
        Stop();
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", true, false));
        Quiet();
    }
    ThenOthersPlay();
    Stop();
}
static void OthersWithSavedSession(bool restart) {
    Fresh("a refusal that could only be noted, and another account's saved session");
    SignInAs("BRAVO#2", kTokenB, true, false);
    {
        NoSaving now;
        SignOut();
        RefusesUnsaved();
        if (restart) { // still nothing can be saved
            Start();
            Quiet(); // BRAVO#2 has signed out, so its session does not come back from the file
            Stop();
        }
    }
    Start();
    Quiet();
    SignInAs("BRAVO#2", kTokenB, true, false);
    ThenOthersPlay();
    Stop();
}

static void SeveralAccounts() {
    for (bool restart : {false, true}) OthersAfterSignOut(restart), OthersWithSavedSession(restart);

    // Nobody can say what was refused. Then every account counts as having refused both, once.
    const auto everybody = [] {
        const std::pair<const char *, const char *> accounts[] = {{"BRAVO#2", kTokenB}, {"ALPHA#1", kTokenA}};
        for (const auto &[code, token] : accounts) {
            LogIn(code);
            Answer(Next("POST", "/v1/auth/login"), 200, Session(code, token, true, true));
            Answer(Next("GET", "/v1/me"), 200, User(code, true, true));
            Expect(Is(kReplay) == 0 && Is(kLog) == 0, std::string("uploads are on for ") + code);
            Answer(NextChange(kR, false, token), 200, User(code, false, true));
            Answer(NextChange(kD, false, token), 200, User(code, false, false));
            Quiet();
            Turn(kReplay, true);
            Answer(NextChange(kR, true, token), 200, User(code, true, false));
            SignOut();
            Stop();
            Start();
            Quiet();
        }
        SignInAs("BRAVO#2", kTokenB, true, false);
        Expect(Is(kReplay) == 1, "the player's new choice does not last");
        Stop();
    };
    for (bool saving : {true, false}) {
        Fresh("a note that can't be read");
        SignInAs("BRAVO#2", kTokenB, true, false);
        {
            NoSaving now;
            SignOut();
            RefusesUnsaved();
            SpoilNote();
            if (!saving) {
                Start();
                LogIn("BRAVO#2"); // it had signed out
                Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, true, true));
                Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", true, true));
                Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on, and nobody knows what the player chose");
                Answer(NextChange(kR, false, kTokenB), 0);
                Answer(NextChange(kD, false, kTokenB), 0);
                Stop();
                Expect(Note().find("uploads_unknown_except") != std::string::npos, "forgotten: " + Note());
            }
        }
        Start();
        LogIn("BRAVO#2");
        Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, true, true));
        Answer(Next("GET", "/v1/me"), 200, User("BRAVO#2", true, true));
        Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on, and nobody knows what the player chose");
        Answer(NextChange(kR, false, kTokenB), 200, User("BRAVO#2", false, true));
        Answer(NextChange(kD, false, kTokenB), 200, User("BRAVO#2", false, false));
        Quiet();
        Expect(Note().empty(), "the note stays unreadable");
        SignOut();
        LogIn("ALPHA#1");
        Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        Expect(Is(kReplay) == 0 && Is(kLog) == 0, "uploads are on, and nobody knows what the player chose");
        Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
        Answer(NextChange(kD, false), 200, User("ALPHA#1", false, false));
        SignOut();
        SignInAs("BRAVO#2", kTokenB, true, true); // turned on again elsewhere
        Expect(Is(kReplay) == 1 && Is(kLog) == 1, "it counts more than once");
        Stop();
    }
    for (const char *note : {"{", "[]", "7", "{\"uploads_refused\":5}", "{\"uploads_refused\":{\"ALPHA#1\":1}}",
                             "{\"uploads_refused\":{\"ALPHA#1\":{\"replays\":true}}}", "{\"uploads_unknown_except\":true}"}) {
        Fresh("a damaged note");
        Stop();
        sloppi::NoteRefusals(kRefusalNote, note, NoteName(sloppi::kRefusals).c_str());
        Start();
        Quiet();
        everybody();
    }
    for (const char *file : {"{\"friend_code\":\"ALPHA#1\",\"uploads_ref", "{\"uploads_refused\":{\"ALPHA#1\":true}}"}) {
        Fresh("a damaged settings file, and several accounts");
        Stop();
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << file;
        Start();
        Quiet();
        everybody();
    }

    Fresh("a refusal right after the session expired");
    SignInAs("ALPHA#1", kTokenA, true, false);
    Expect(!std::strcmp(sloppi_client_upload_text(kReplay), "ON") && !std::strcmp(sloppi_client_upload_text(kLog), "OFF"), "wrong text");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 401);
    Quiet();
    sloppi_client_press_upload(kReplay); // the screen still says ON
    Stop();
    Start();
    SignInAs("BRAVO#2", kTokenB, true, false);
    Expect(Is(kReplay) == 1, "another account's refusal counts for this one");
    SignOut();
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, false));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
    Expect(Is(kReplay) == 0, "replays are on again, and the player never turned them on");
    Answer(NextChange(kR, false), 200, User("ALPHA#1", false, false));
    Stop();
}

// ---------------------------------------------------------------------------------------------------------------- the game open twice
static const char *const kCodes[2] = {"ALPHA#1", "BRAVO#2"};
struct Killed {}; // thrown in the middle of a save

// A whole client without its worker thread, so that two of them can be played step by step. The test gives the server's answers.
// The server as it is (server/sloppi/sloppi_server/db.py, update_privacy): a number for each setting of each account goes up with every change and
// every "off", and an "on" has to name the latest.
static uint64_t numbers[2][2];
static json AccountOf(int who, const bool (&server)[2]) {
    return {{"friend_code", kCodes[who]}, {"opt_in_replays", server[0]}, {"opt_in_debug", server[1]}, {"opt_in_replays_id", Id(numbers[who][0])}, {"opt_in_debug_id", Id(numbers[who][1])}};
}
static int Store(const Command &cmd, bool (&server)[2]) { // the status that it answers with
    const int who = cmd.account == kCodes[1], k = cmd.i1;
    if (cmd.i2 && !server[k] && cmd.id != Id(numbers[who][k])) return 409; // on already: nothing changes
    if (!cmd.i2 || !server[k]) ++numbers[who][k];
    server[k] = cmd.i2;
    return 200;
}

struct Copy {
    std::unique_ptr<SloppiClient> c;
    std::filesystem::path config = folder / "sloppi_auth.json";
    bool Open() const { return c != nullptr; }
    void Start() {
        c = std::make_unique<SloppiClient>();
        c->config_path = config;
        c->LoadConfigLocked(1);
        if (!c->access_token.empty()) c->queue.push_back(Command{CmdKind::RefreshMe});
    }
    void Close() {
        c->CloseSettingsLocked();
        c.reset();
    }
    void Kill() { c.reset(); }
    void SignIn(int who, const bool (&server)[2]) {
        static int sessions = 0; // every sign-in gets a token of its own
        c->SignedInLocked(kCodes[who], (who ? kTokenB : kTokenA) + std::string("-") + std::to_string(++sessions));
        if (!Owner()) return;
        while (!c->queue.empty() && c->queue.back().kind == CmdKind::RefreshMe) c->queue.pop_back(); // it asks what the account allows
        c->ServerSaysLocked(AccountOf(who, server), c->consent.Now());
    }
    int Who() const { return c->consent.Account().empty() ? -1 : c->consent.Account() == kCodes[1]; }
    int Is(int k) const {
        const auto now = c->SwitchLocked((sloppi::Upload)k);
        return now == SloppiClient::kOn ? 1 : now == SloppiClient::kWaiting ? 2 : 0;
    }
    void Draw(int k) { c->drawn[k] = c->DrawLocked((sloppi::Upload)k); }
    bool Press(int k) { return Draw(k), c->PressLocked((sloppi::Upload)k); }
    // Everything that this copy asks reaches the server, or nothing does.
    void Serve(bool (&server)[2]) {
        while (!c->queue.empty()) {
            const Command cmd = std::move(c->queue.front());
            c->queue.pop_front();
            if (cmd.kind == CmdKind::RefreshMe && Who() >= 0) c->ServerSaysLocked(AccountOf(Who(), server), c->consent.Now());
            if (cmd.kind != CmdKind::SetPrivacy || !c->StillWantedLocked(cmd)) continue;
            const int status = Store(cmd, server);
            c->PrivacyAnswerLocked(cmd, status, AccountOf(cmd.account == kCodes[1], server));
        }
    }
    void Unheard() {
        while (!c->queue.empty()) {
            const Command cmd = std::move(c->queue.front());
            c->queue.pop_front();
            if (cmd.kind == CmdKind::SetPrivacy) c->PrivacyAnswerLocked(cmd, false);
        }
    }
    bool Owner() const { return c->own.Held(); }
    bool Says(const char *text) const { return c->save_problem && !std::strcmp(c->save_problem, text); }
};

// The order of events of the review of 24 December 2026, third round. BRAVO#2's refusal is only in the registry, because a save failed. The first
// copy now saves it. In the middle of that, ALPHA#1 plays in a second copy, turns replays off if they are on there, the server does not hear
// it, and that copy ends.
static void EndsWhileAnotherSaves() {
    const bool on[2] = {true, true};
    bool server[2][2] = {{true, true}, {true, true}}, was_on = false, ran = false;
    Fresh("a copy ends while another one is saving");
    Stop();
    Copy first, second;
    first.Start();
    first.SignIn(1, on);
    {
        NoSaving now;
        first.Press(kLog);
        first.Unheard();
    }
    Expect(Note().find("BRAVO#2") != std::string::npos, "test set-up");
    sloppi::before_noting = [&] {
        std::thread([&] { // of its own, so that a lock of the first copy counts
            ran = true;
            second.Start();
            second.SignIn(0, on);
            second.c->queue.clear();
            was_on = second.Is(kReplay) == 1;
            if (was_on) second.Press(kReplay), second.Unheard();
            second.Kill();
        }).join();
    };
    first.c->RepeatRefusalsLocked();
    first.Serve(server[1]); // the server knows now, so the refusal goes from the file, and then from the note
    Expect(ran && Saved().find("BRAVO#2") != std::string::npos && Saved().find("uploads_refused") == std::string::npos && Note().empty(), "not saved");
    first.Close();
    first.Start();
    first.Serve(server[1]);
    Expect(!server[1][kLog] && server[1][kReplay] && first.Is(kLog) == 0 && first.Is(kReplay) == 1, "BRAVO#2's refusal is lost");
    first.SignIn(0, on);
    if (was_on) Expect(first.Is(kReplay) == 0, "replays are on again, and ALPHA#1 had turned them off");
    first.Close();
    Expect(!was_on, "two copies upload");
}

static uint64_t look_ms; // as the game has them; most tests don't wait
static int start_tries;
static void OpenTwice() {
    const bool on[2] = {true, true};
    Copy one, two;
    EndsWhileAnotherSaves();

    // The first copy turns replays off, the server does not hear it, and that copy ends. The second copy stays what it is, whatever is done
    // in it. The next copy that is started finds the refusal.
    for (const bool killed : {false, true}) {
        Fresh("a second copy never takes over");
        Stop();
        bool mine[2] = {true, true};
        one.Start();
        one.SignIn(0, on);
        two.Start();
        two.Serve(mine);
        Expect(one.Is(kReplay) == 1 && two.Is(kReplay) == 0 && two.Is(kLog) == 0 && two.Says(kOpenTwice), "the wrong copy uploads");
        {
            std::unique_ptr<NoSaving> unsaved(killed ? new NoSaving : nullptr); // then it is only in the note
            one.Press(kReplay);
            one.Unheard();
            killed ? one.Kill() : one.Close();
        }
        const std::string file = Saved(), note = Note();
        Expect((killed ? note : file).find("uploads_refused") != std::string::npos, "test set-up");
        for (int k : {0, 1}) Expect(!two.Press(k), "a switch of the second copy works");
        two.c->SaveConfigLocked();
        two.SignIn(1, on);
        two.c->region = "au";
        two.c->SaveConfigLocked();
        two.c->SessionOverLocked();
        two.SignIn(0, on);
        for (int k : {0, 1}) Expect(!two.Press(k), "a switch of the second copy works");
        for (const Command &cmd : two.c->queue) Expect(cmd.kind != CmdKind::SetPrivacy, "the second copy sends a choice");
        two.Serve(mine);
        Expect(!two.Owner() && two.Says(kOpenTwice) && two.Is(kReplay) == 0 && two.Is(kLog) == 0, "it took over");
        two.Close();
        Expect(Saved() == file && Note() == note, "the second copy saves: " + Saved());
        two.Start();
        Expect(two.Owner() && two.Who() == 0, "it does not own the settings after a restart");
        two.Serve(mine);
        Expect(!mine[kReplay] && mine[kLog] && two.Is(kReplay) == 0 && two.Is(kLog) == 1, "the refusal is lost");
        Expect(two.Press(kReplay), "the switch does not work");
        two.Serve(mine);
        Expect(two.Is(kReplay) == 1, "the player can't turn it on again");
        two.Close();
    }

    // Both copies start with ALPHA#1's saved session. The first one then changes what is saved, and ends. That stays as it is.
    for (const int change : {0, 1, 2, 3})
        for (const bool at_once : {false, true}) {
            const std::string name = "what the first copy saved last, case " + std::to_string(change);
            Fresh(name.c_str());
            Stop();
            one.Start();
            one.SignIn(0, on);
            one.Close();
            one.Start();
            two.Start();
            Expect(two.Who() == 0, "test set-up");
            one.c->region = "au";
            if (change == 0) one.c->SessionOverLocked(), one.SignIn(1, on);          // somebody else
            if (change == 1) one.c->SessionOverLocked(), one.c->friend_code.clear(); // nobody
            if (change == 2) one.c->SessionOverLocked(), one.SignIn(0, on);          // the same player again
            one.c->SaveConfigLocked();
            const std::string saved = Saved();
            change == 1 ? one.Kill() : one.Close();
            if (!at_once) {
                two.c->SaveConfigLocked();
                two.c->SessionOverLocked(); // the server says that ALPHA#1's old session is over
            }
            two.Close();
            Expect(Saved() == saved, "the second copy saves an older session: " + Saved());
            one.Start();
            Expect(one.Who() == (change == 0 ? 1 : change == 1 || (change == 3 && !at_once) ? -1 : 0), "the wrong account at the next start: " + Saved());
            Expect(one.c->region == "au", "the region is lost");
            one.Close();
        }

    Fresh("an older version of the game writes the settings meanwhile");
    SignInAs("ALPHA#1", kTokenA, true, true);
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "BRAVO#2"}, {"access_token", kTokenB}, {"region", "us"}}.dump();
    {
        Witness text("sloppi_auth.json");
        sloppi_client_set_region(2);
        Expect(!text.Holds(kTokenB) && !OnDisk(kTokenB) && !Leftovers(), "the old text is not overwritten");
    }
    Expect(Saved().find("ALPHA#1") != std::string::npos && Is(kReplay) == 1, "wrong state");
    Stop();

    for (const bool later : {false, true}) { // while the game is open, or after it has closed
        Fresh("an older version of the game overwrites a refusal that the server has not heard");
        SignInAs("ALPHA#1", kTokenA, true, true);
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
        const auto older = [] { std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"region", "us"}}.dump(); };
        if (!later) older();
        Stop();
        Expect((Saved().find("uploads_refused") != std::string::npos) && Note().find("ALPHA#1") != std::string::npos, "it is not saved again");
        if (later) older();
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true));
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 1, "the refusal is lost");
        Stop();
    }

    Fresh("two games with different settings files, and the same player");
    Stop();
    std::filesystem::create_directories(base / "other");
    std::filesystem::remove(base / "other" / "sloppi_auth.json");
    two.config = base / "other" / "sloppi_auth.json";
    one.Start();
    two.Start();
    Expect(one.Owner() && two.Owner(), "one of them has to wait for the other");
    one.SignIn(0, on);
    two.SignIn(0, on);
    {
        NoSaving now; // only for the first one
        one.Press(kReplay);
        one.Unheard();
        two.Press(kLog);
        two.Unheard();
        Expect(Note().find("\"replays\":true") != std::string::npos && Note().find("\"debug\":true") == std::string::npos, "they share a note: " + Note());
        bool mine[2] = {true, true};
        two.c->RepeatRefusalsLocked();
        two.Serve(mine);
        two.c->SessionOverLocked(); // this one can save
        two.SignIn(0, on);
        Expect(Note().find("\"replays\":true") != std::string::npos, "one removes the other's note: " + Note());
        one.c->SessionOverLocked();
        const std::string mark = SignedOutMark();
        two.c->SessionOverLocked();
        two.SignIn(0, on);
        Expect(mark.size() == 16 && SignedOutMark() == mark, "one removes the other's mark");
        one.Kill();
        two.Kill();
    }
    one.Start();
    two.Start();
    Expect(one.Who() < 0 && two.Who() == 0, "wrong account at the next start");
    two.Close();
    one.Close();
    two.config = one.config;
#ifdef _WIN32
    Expect(NoteName("x") == NoteName("x", (folder / ".." / "SETTINGS" / "Sloppi_Auth.JSON").wstring()) && NoteName("x") != NoteName("x", base / "other" / "sloppi_auth.json"), "wrong names for the same file");
#endif

    // The same with the real client in the second place.
    Fresh("the real client as the second copy");
    Stop();
    one.Start();
    one.SignIn(0, on);
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(kReplay) == "OFF HERE" && Text(kLog) == "OFF HERE", "two copies upload");
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().state = SLOPPI_CLI_ONLINE;
    }
    Client().status_text = "Online as ALPHA#1";
    Expect(Status() == kOpenTwice, "the player is not told: " + Status());
    Client().status_text = "Opponent disconnected.";
    Expect(Status() == "Opponent disconnected.", "it hides the news: " + Status());
    Expect(!sloppi_client_press_upload(kReplay) && Status() == kOpenTwice, "the player is not told why: " + Status());
    Quiet();
    LogIn("BRAVO#2");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("BRAVO#2", kTokenB, true, true));
    Quiet(); // it needs no settings
    for (const auto kind : {sloppi::kReplays, sloppi::kDebug}) Expect(!Client().consent.On(kind) && !Client().consent.Waiting(kind), "a second copy has a permit");
    const std::string file = Saved();
    EndMatch("m-1", true);
    Answer(ResultThen("m-1", kTokenB), 200);
    Leaderboard();
    Quiet(); // no upload
    one.Close();
    sloppi_client_set_region(1);
    Text(kReplay);
    Expect(!sloppi_client_press_upload(kReplay) && Text(kReplay) == "OFF HERE" && Is(kReplay) == 0, "it took over");
    EndMatch("m-2", true);
    Answer(ResultThen("m-2", kTokenB), 200);
    Leaderboard();
    Quiet();
    Stop();
    Expect(Saved() == file && file.find("BRAVO#2") == std::string::npos, "the second copy saves: " + Saved());
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Quiet();
    Expect(Is(kReplay) == 1 && Is(kLog) == 1 && Text(kReplay) == "ON", "it does not own the settings after a restart");

    test = "the settings are out of reach, as when a network folder was gone for too long";
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().own.gone = true;
    }
    EndMatch("m-3", true);
    for (const auto kind : {sloppi::kReplays, sloppi::kDebug}) Expect(!Client().consent.On(kind), "a permit outlives the lock");
    Answer(ResultThen("m-3", Client().access_token.c_str()), 200);
    Leaderboard();
    Quiet();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().state = SLOPPI_CLI_ONLINE;
        Client().status_text = "Online as ALPHA#1";
    }
    Expect(Status() == kLockLost, "the player is not told: " + Status());
    Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(kLog) == "OFF HERE", "it uploads without owning the settings");
    one.Start();
    Expect(one.Owner(), "nobody can own the settings any more");
    sloppi_client_set_region(2);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Quiet();
    Expect(Is(kReplay) == 0 && one.Owner(), "two copies upload");
    one.Close();
    Stop();

    Fresh("the settings get out of reach after a refusal that could not be kept");
    SignInAs("ALPHA#1", kTokenA, true, true);
    {
        NoSaving now;
        Registry(false);
        Turn(kReplay, false);
        Answer(NextChange(kR, false), 0);
        Quiet();
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().own.gone = true;
        Client().SaveConfigLocked();
    }
    Expect(Status() == "Uploads are off, but that can't be saved. Use My account.", "the player is not told what to do: " + Status());
    Registry(true);
    Stop();

    Fresh("the settings get out of reach while uploads wait");
    SignInAs("ALPHA#1", kTokenA, true, true);
    EndMatch("m-4", true);
    const auto held = ResultThen("m-4");
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().own.gone = true; // and nothing has noticed it yet
    }
    Answer(held, 200);
    Leaderboard();
    Quiet(); // no upload
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "it uploads without owning the settings");
    Stop();

    Fresh("a file that shows the owner, and can't be made");
    Stop();
    std::filesystem::remove(folder / "sloppi_auth.json.lock");
    std::filesystem::create_directory(folder / "sloppi_auth.json.lock");
    Start();
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(kReplay) == "OFF HERE", "it uploads, and can't say that it is the only one");
    Expect(Status() == kNoLock, "the player is not told: " + Status());
    Client().status_text = "Sign in failed (check code/password).";
    Expect(Status() == Client().status_text, "it hides the news: " + Status());
    Client().state = SLOPPI_CLI_ONLINE;
    Client().status_text = "Online as ALPHA#1";
    Expect(Status() == kNoLock, "the player is not told: " + Status());
    std::filesystem::remove(folder / "sloppi_auth.json.lock");
    sloppi_client_set_region(1);
    Quiet();
    Expect(Is(kReplay) == 0 && Saved().empty(), "it became the owner later");
    Stop();
    Start();
    SignInAs("ALPHA#1", kTokenA, true, true);
    Expect(Is(kReplay) == 1 && Is(kLog) == 1, "nor after a restart");
    Stop();
#ifdef _WIN32
    Expect(!std::filesystem::exists(folder / "sloppi_auth.json.lock"), "the file that shows the owner stays");
#endif

    // The game lets go of the settings, and only then waits for the server. In that gap a new game starts, somebody else signs in, turns replays
    // off, and saves. Whatever the old one still hears: it writes nothing, turns nothing on, and what it had not begun to send is not sent.
    for (const int what : {0, 1, 2, 3, 4, 5}) {
        const std::string name = "a new game right after this one, while a request is still open, case " + std::to_string(what);
        Fresh(name.c_str());
        SignInAs("ALPHA#1", kTokenA, true, true);
        std::shared_ptr<Call> open;
        if (what < 3) Client().Enqueue(Command{CmdKind::RefreshMe}), open = Next("GET", "/v1/me");
        if (what == 3) Turn(kReplay, false), open = NextChange(kR, false); // the answer that it is stored
        if (what == 4) Turn(kReplay, false), Answer(NextChange(kR, false), 200, User("ALPHA#1", false, true)), Quiet(), Turn(kReplay, true), open = NextChange(kR, true);
        if (what == 5) EndMatch("m-1", true), open = ResultThen("m-1"); // both uploads are still to come
        std::thread closing([] { sloppi_client_shutdown(); });
        for (int i = 0; i < 500 && !one.c; ++i) {
            Copy next;
            next.Start();
            if (next.Owner()) std::swap(one, next);
            else std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        Expect(one.c != nullptr, "the settings are free only after the last answer");
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Expect(!Client().consent.On(sloppi::kReplays) && !Client().consent.On(sloppi::kDebug), "uploads are on in a game that is closing");
        }
        const bool back = what != 1;
        if (back) one.c->SessionOverLocked(), one.SignIn(1, on), one.Press(kReplay), one.Unheard(); // or the same session goes on
        const std::string file = Saved(), note = Note(), mark = SignedOutMark();
        Expect(!back || (file.find("BRAVO#2") != std::string::npos && note.find("BRAVO#2") != std::string::npos), "test set-up");
        const int status[] = {200, 401, 0, 200, 200, 200};
        Answer(open, status[what], User("ALPHA#1", true, true));
        closing.join(); // it asks nothing more, or this would wait for ever
        Expect(Saved() == file && Note() == note && SignedOutMark() == mark, "it still saves: " + Saved() + Note());
        Expect(Is(kReplay) == 0 && !Client().consent.On(sloppi::kReplays) && !Client().consent.On(sloppi::kDebug) && one.Owner(), "an answer after closing turned uploads on");
        one.Close();
        one.Start();
        Expect(one.Who() == (back ? 1 : 0), "the new game's session is lost");
        if (what == 3) { // the server knows it, but this PC could not note that any more: it is only sent once more
            one.SignIn(0, {false, true});
            const auto repeated = [&] {
                for (const Command &cmd : one.c->queue)
                    if (cmd.kind == CmdKind::SetPrivacy && cmd.account == "ALPHA#1" && cmd.i1 == kReplay && !cmd.i2) return true;
                return false;
            };
            Expect(repeated() && one.Is(kReplay) == 0 && one.Is(kLog) == 1, "the refusal is not sent again");
        }
        one.Close();
    }

    Fresh("a new game while the old one takes a second to close");
    Stop();
    one.Start();
    SloppiClient::start_tries = start_tries;
    std::thread later([&] { std::this_thread::sleep_for(std::chrono::seconds(1)), one.Close(); });
    Start();
    later.join();
    SloppiClient::start_tries = 2;
    Quiet();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Expect(Client().own.Held() && !Client().save_problem, "it does not wait for the old game");
    }
    Stop();
}

// ---------------------------------------------------------------------------------------------------------------- old answers to a sign-in
// What a sign-in says about uploads can be older than the player's last decision. The review of 24 December 2026, fourth round, finding 1.
static const char *const kRoutes[] = {"a password", "a website code", "a new account"};
static std::shared_ptr<Call> BeginSignIn(int route) { // the server has answered, but the client has not heard yet
    if (route == 0) return LogIn("ALPHA#1"), Next("POST", "/v1/auth/login");
    if (route == 1) {
        sloppi_client_pair_start();
        Answer(Next("POST", "/v1/device/start"), 200, json{{"device_code", "synthetic-device"}, {"user_code", "ABC-DEF"}, {"verify_url", "http://test.invalid/pair"}, {"interval", 0}, {"expires_in", 600}}.dump());
        return Next("POST", "/v1/device/poll");
    }
    Command cmd{CmdKind::Register, "ALPHA", kPassword};
    cmd.i1 = 1; // as the automatic mode does it
    cmd.intent = ++Client().auth_intent;
    Client().Enqueue(std::move(cmd));
    return Next("POST", "/v1/auth/register");
}
// A match ends out of sync. Nothing but its result may be sent, unless `uploads`.
static void PlayAndCount(const char *id, int uploads) {
    int sent = 0;
    EndMatch(id, true);
    for (int done = 0; done < 2;) {
        const auto call = NextIfAny();
        done = call ? 0 : done + 1;
        if (!call) continue;
        sent += call->path.find("/v1/uploads/") == 0;
        Answer(call, 200, call->path == "/v1/me" ? User(Client().friend_code.c_str(), Is(kReplay) == 1, Is(kLog) == 1) : "{}");
    }
    Expect(sent == uploads, std::to_string(sent) + " uploads after a match");
}

static void StaleSignIns() {
    const bool on[2] = {true, true};
    for (const int route : {0, 1, 2}) {
        // Finding 1: the other window turns uploads off, the server knows, and that window closes before the answer is here.
        for (const bool signed_in : {false, true}) { // whether the waiting window has a session already
        const std::string name = std::string("an old answer to ") + kRoutes[route] + ", from before the other window turned uploads off" + (signed_in ? ", in a window with a session" : "");
        Fresh(name.c_str());
        Stop();
        Copy first;
        first.Start();
        if (signed_in) first.SignIn(0, on);
        Start();
        if (signed_in) Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        Quiet();
        if (!signed_in) first.SignIn(0, on);
        const auto answer = BeginSignIn(route);
        bool now[2] = {true, true};
        for (int k : {0, 1}) first.Press(k);
        first.Serve(now);
        first.Close();
        Expect(!now[0] && !now[1], "test set-up");
        sloppi_client_set_region(2); // the fourth round's client took over here
        Answer(answer, 200, Session("ALPHA#1", kTokenA, true, true));
        for (int done = 0; done < 2;) { // whatever else it asks gets the truth
            const auto call = NextIfAny();
            done = call ? 0 : done + 1;
            if (call) Answer(call, 200, User("ALPHA#1", now[0], now[1]));
        }
        Expect(Is(kReplay) == 0 && Is(kLog) == 0, "an old answer turned uploads on");
        PlayAndCount("m-1", 0);
        Stop();
        }

        // The same in one window: turned off on the website meanwhile.
        const std::string alone = std::string("an old answer to ") + kRoutes[route] + ", from before the website turned replays off";
        Fresh(alone.c_str());
        Answer(BeginSignIn(route), 200, Session("ALPHA#1", kTokenA, true, true));
        const auto me = Next("GET", "/v1/me");
        for (int k : {0, 1}) {
            Expect(Is(k) == 0 && Text(k) == "CHECKING", "on before the server said what counts now: " + Text(k));
        }
        EndMatch("m-2", true); // nothing of this match may go out later
        Answer(me, 200, User("ALPHA#1", false, true));
        Answer(ResultThen("m-2"), 200);
        Leaderboard();
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 1 && Text(kReplay) == "OFF", "not what the server said last");
        PlayAndCount("m-3", 1);
        Stop();

        const std::string unknown = std::string("no answer about uploads after ") + kRoutes[route];
        Fresh(unknown.c_str());
        Answer(BeginSignIn(route), 200, Session("ALPHA#1", kTokenA, true, true));
        Answer(Next("GET", "/v1/me"), 0);
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(kReplay) == "CHECKING", "on without an answer");
        PlayAndCount("m-4", 0);
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Expect(Client().privacy_retry_ms != 0, "it does not ask again");
            Client().privacy_retry_ms = 1;
        }
        Client().cv.notify_all();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, false));
        Quiet();
        Expect(Is(kReplay) == 1 && Is(kLog) == 0, "a player who allows uploads can't upload");
        Stop();
    }

    // The same with the question that every start asks with the saved session.
    for (const bool heard : {false, true}) {
        Fresh("an old answer about the account, from before the other window turned uploads off");
        Stop();
        Copy first;
        bool now[2] = {true, true};
        first.Start();
        first.SignIn(0, on);
        Start();
        const auto answer = Next("GET", "/v1/me");
        for (int k : {0, 1}) first.Press(k);
        heard ? first.Serve(now) : first.Unheard();
        first.Close();
        sloppi_client_set_region(2);
        Answer(answer, 200, User("ALPHA#1", true, true));
        for (int done = 0; done < 2;) {
            const auto call = NextIfAny();
            done = call ? 0 : done + 1;
            if (call) Answer(call, 200, User("ALPHA#1", now[0], now[1]));
        }
        Expect(Is(kReplay) == 0 && Is(kLog) == 0, "an old answer turned uploads on");
        PlayAndCount("m-5", 0);
        Stop();
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", now[0], now[1]));
        for (const char *key : {kR, kD})
            if (!heard) Answer(NextChange(key, false, Client().access_token.c_str()), 200, User("ALPHA#1", false, false));
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 0, "the first copy's refusal is lost");
        Stop();
    }

    Fresh("an answer about another account than expected");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#7", true, true));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Client().friend_code == "ALPHA#1", "an answer about somebody else turned uploads on");
    Stop();

    Fresh("an answer after signing out");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    const auto late = Next("GET", "/v1/me");
    sloppi_client_logout();
    Answer(late, 200, User("ALPHA#1", true, true));
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Quiet();
    Expect(Is(kReplay) == 0 && !Client().consent.On(sloppi::kReplays) && Client().consent.Account().empty(), "an answer after signing out turned uploads on");
    Stop();

    // A question about uploads must not disturb a queue, a match, connecting to one, the time between two games, or a room.
    for (const int where : {0, 1, 2, 3, 4}) {
        const bool in_match = where != 0; // somebody else needs the connection
        const std::string name = "the session has ended when the settings are asked for again, case " + std::to_string(where);
        Fresh(name.c_str());
        LogIn("ALPHA#1");
        Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
        Answer(Next("GET", "/v1/me"), 0);
        Quiet();
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().state = where == 1 ? SLOPPI_CLI_IN_MATCH : where == 2 ? SLOPPI_CLI_CONNECTING_UDP : where == 0 ? SLOPPI_CLI_QUEUED : SLOPPI_CLI_ONLINE;
            if (where == 3) Client().online_base_id = "m-9";
            if (where == 4) Client().room.id = "r-1";
        }
        const int state = Client().state, opened = ws_opened, closed = ws_closed;
        const auto ask_now = [] {
            {
                std::lock_guard<std::mutex> lk(Client().mu);
                Expect(Client().privacy_retry_ms != 0, "it does not ask again");
                Client().privacy_retry_ms = 1;
            }
            Client().cv.notify_all();
            return Next("GET", "/v1/me");
        };
        Answer(ask_now(), 401);
        Quiet();
        Expect(ws_closed - closed == !in_match && sloppi_client_is_signed_in() == in_match, "wrong state after the end of the session");
        Expect(Client().state == (in_match ? state : SLOPPI_CLI_SIGNED_OUT) && Is(kReplay) == 0, "wrong state after the end of the session");
        if (in_match) { // and when that is over
            {
                std::lock_guard<std::mutex> lk(Client().mu);
                Client().state = SLOPPI_CLI_ONLINE;
                Client().online_base_id.clear();
                Client().room = Room{};
            }
            Answer(ask_now(), 401);
            Quiet();
            Expect(ws_closed - closed == 1 && !sloppi_client_is_signed_in(), "the session goes on for ever");
        }
        Expect(ws_opened == opened, "asking for the settings ends the connection for matches");
        Stop();
    }

    Fresh("a refusal that is sent again while a match is about to begin, and the session has ended");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Turn(kReplay, false);
    Answer(NextChange(kR, false), 0);
    Quiet();
    for (const bool playing : {true, false}) {
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().state = playing ? SLOPPI_CLI_CONNECTING_UDP : SLOPPI_CLI_ONLINE;
            Expect(Client().privacy_retry_ms != 0, "it is not tried again");
            Client().privacy_retry_ms = 1;
        }
        Client().cv.notify_all();
        Answer(NextChange(kR, false), 401);
        Quiet();
        Expect(sloppi_client_is_signed_in() == playing && Client().state == (playing ? SLOPPI_CLI_CONNECTING_UDP : SLOPPI_CLI_SIGNED_OUT), "wrong state after the end of the session");
        Expect(Saved().find("uploads_refused") != std::string::npos, "the refusal is lost");
    }
    Stop();

    Fresh("asking for the settings while a room is open");
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    const auto asked = Next("GET", "/v1/me");
    const int connections = ws_opened;
    Answer(asked, 200, User("ALPHA#1", true, true));
    Quiet();
    Expect(ws_opened == connections && Is(kReplay) == 1, "asking for the settings ends the connection for matches");
    Stop();

    Fresh("an answer about an older session of the same player");
    SignInAs("ALPHA#1", kTokenA, true, true);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    const auto me = Next("GET", "/v1/me");
    sloppi_client_logout();
    LogIn("ALPHA#1");
    Answer(me, 200, User("ALPHA#1", true, true));
    Answer(Next("POST", "/v1/auth/logout"), 200);
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenB, true, true));
    const auto fresh = Next("GET", "/v1/me");
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "an answer to another session turned uploads on");
    Answer(fresh, 200, User("ALPHA#1", false, false));
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "wrong settings");
    Stop();
}

// ---------------------------------------------------------------------------------------------------------------- old pictures of a switch
// A switch is pressed as it was drawn. Something may have changed since. The review of 24 December 2026, fourth round, finding 2.
static void StaleSwitches() {
    const bool on[2] = {true, true};
    const char *const keys[2] = {kR, kD};
    const auto user = [](const char *code, int k, bool value) { return User(code, k ? false : value, k ? value : false); };
    for (const int k : {0, 1}) {
        const std::string kind = k ? "debug logs: " : "replays: ";
        for (const bool heard : {false, true}) {
            const std::string name = kind + "OFF HERE, pressed after the owner turned it off and closed" + (heard ? "" : ", unheard");
            Fresh(name.c_str());
            Stop();
            Copy first;
            bool now[2] = {true, true};
            first.Start();
            first.SignIn(0, on);
            Start();
            Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
            Quiet();
            Expect(Text(k) == "OFF HERE", "test set-up");
            first.Press(k);
            heard ? first.Serve(now) : first.Unheard();
            first.Close();
            const std::string file = Saved();
            for (int i = 0; i < 3; ++i) sloppi_client_press_upload(k); // the old picture
            for (int done = 0; done < 2;) {
                const auto call = NextIfAny();
                done = call ? 0 : done + 1;
                if (!call) continue;
                Expect(call->path != "/v1/me/privacy", "it changes the setting: " + call->body);
                Answer(call, 200, User("ALPHA#1", now[0], now[1]));
            }
            Expect(Is(k) == 0 && Saved() == file && Note().empty() == heard, "the old picture decided something");
            PlayAndCount("m-1", 0);
            Stop();
            Expect(Saved() == file, "the old picture decided something");
            // Started again it is the owner. Now a press on what the switch says now counts.
            Start();
            Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", now[0], now[1]));
            if (!heard) Answer(NextChange(keys[k], false, Client().access_token.c_str()), 200, User("ALPHA#1", k ? true : false, k ? false : true));
            Quiet();
            Expect(Is(k) == 0 && Text(k) == "OFF" && sloppi_client_press_upload(k) == 1, "the player can't turn it on: " + Text(k));
            Answer(NextChange(keys[k], true, Client().access_token.c_str()), 200, User("ALPHA#1", true, true));
            Quiet();
            Expect(Is(k) == 1 && Text(k) == "ON", "it stays off");
            Stop();
        }

        const std::string other = kind + "OFF, pressed after somebody else has signed in";
        for (const int bits : {0, 1, 2, 3}) {
            const bool same = bits & 1, pressed = bits & 2; // or the same player, in a new session; and pressed in between
            Fresh(other.c_str());
            SignInAs("ALPHA#1", kTokenA, false, false);
            Expect(Text(k) == "OFF", "test set-up");
            SignOut();
            if (pressed) {
                Expect(!sloppi_client_press_upload(k), "an old picture decided something with nobody signed in");
                Text(k); // nobody's
            }
            SignInAs(same ? "ALPHA#1" : "BRAVO#2", kTokenB, false, false);
            Expect(!sloppi_client_press_upload(k), "an old picture decided something for another session");
            Quiet();
            Expect(Is(k) == 0 && Saved().find("uploads_refused") == std::string::npos, "an old picture decided something for another session");
            Stop();
        }

        const std::string late = kind + "pressed after an answer of the server that was not drawn yet";
        Fresh(late.c_str());
        SignInAs("ALPHA#1", kTokenA, false, false);
        Expect(Text(k) == "OFF", "test set-up");
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, user("ALPHA#1", k, true)); // turned on under My account
        Quiet();
        Expect(!sloppi_client_press_upload(k), "an old picture counts");
        Quiet();
        Expect(Is(k) == 1 && Text(k) == "ON", "wrong state");
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, user("ALPHA#1", k, false)); // and off again
        Quiet();
        Expect(sloppi_client_press_upload(k) == 1, "a refusal does not count"); // the player saw ON, so this means off
        Answer(NextChange(keys[k], false), 200, user("ALPHA#1", k, false));
        Quiet();
        Expect(Is(k) == 0, "wrong state");
        Stop();

        const std::string twice = kind + "pressed twice on one picture";
        Fresh(twice.c_str());
        SignInAs("ALPHA#1", kTokenA, false, false);
        Expect(Text(k) == "OFF" && sloppi_client_press_upload(k) == 1, "the switch does not work");
        Expect(!sloppi_client_press_upload(k) && !sloppi_client_press_upload(k), "one picture counts more than once");
        const auto first_on = NextChange(keys[k], true);
        Expect(Text(k) == "WAITING" && sloppi_client_press_upload(k) == 1, "the player can't take it back");
        Expect(Text(k) == "OFF" && Is(k) == 0, "still on: " + Text(k));
        Answer(first_on, 200, user("ALPHA#1", k, true));
        Answer(NextChange(keys[k], false), 200, user("ALPHA#1", k, false));
        Quiet();
        Expect(Is(k) == 0, "wrong state");
        Expect(Text(k) == "OFF" && sloppi_client_press_upload(k) == 1, "the switch does not work any more");
        Answer(NextChange(keys[k], true), 200, user("ALPHA#1", k, true));
        Quiet();
        Expect(Is(k) == 1, "a clear opt-in does not count");
        PlayAndCount("m-9", 1);
        Expect(Text(k) == "ON" && sloppi_client_press_upload(k) == 1 && !sloppi_client_press_upload(k), "one picture counts more than once");
        Answer(NextChange(keys[k], false), 200, user("ALPHA#1", k, false));
        Quiet();
        Expect(Is(k) == 0, "wrong state");
        Stop();

        // The lookup fails, answers late with "on", or never answers: a press is a durable "off", and never an "on".
        for (const int how : {0, 1, 2}) {
            const std::string checking = kind + "pressed while it says CHECKING, case " + std::to_string(how);
            Fresh(checking.c_str());
            LogIn("ALPHA#1");
            Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
            auto me = Next("GET", "/v1/me");
            if (how == 0) Answer(me, 0), Quiet();
            Expect(Text(k) == "CHECKING" && sloppi_client_press_upload(k) == 1 && Text(k) == "OFF" && Text(1 - k) == "CHECKING", "the player can't say no: " + Text(k));
            Expect(Saved().find("uploads_refused") != std::string::npos && Note().find("ALPHA#1") != std::string::npos, "it is not kept");
            if (how == 1) Answer(me, 200, User("ALPHA#1", true, true));
            if (how == 2) { // the game ends without an answer
                std::thread closing([] { sloppi_client_shutdown(); });
                for (int i = 0; i < 500 && Client().own.Held(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
                Answer(me, 0);
                closing.join();
                Start();
                Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
            }
            Answer(NextChange(keys[k], false), 200, user("ALPHA#1", 1 - k, true));
            if (how == 0) {
                {
                    std::lock_guard<std::mutex> lk(Client().mu);
                    Expect(Client().privacy_retry_ms != 0, "it does not ask again");
                    Client().privacy_retry_ms = 1;
                }
                Client().cv.notify_all();
                Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", k != 0, k == 0));
            }
            Quiet();
            Expect(Is(k) == 0 && Text(k) == "OFF" && Is(1 - k) == 1, "wrong switches: " + Text(k) + ", " + Text(1 - k));
            Expect(Text(k) == "OFF" && sloppi_client_press_upload(k) == 1, "the player can't turn it on any more");
            Answer(NextChange(keys[k], true), 200, User("ALPHA#1", true, true));
            Quiet();
            Expect(Is(k) == 1, "a clear opt-in does not count");
            Stop();
        }

        const std::string quick = kind + "pressed before the player can have seen that it changed";
        Fresh(quick.c_str());
        SignInAs("ALPHA#1", kTokenA, true, true);
        SloppiClient::look_ms = look_ms;
        const auto look = [&](int ms) { // the menu draws the switch all the time
            for (int past = 0; past < ms; past += 20) Text(k), std::this_thread::sleep_for(std::chrono::milliseconds(20));
            return Text(k);
        };
        Expect(look(600) == "ON", "test set-up");
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", false, false)); // off under My account, just before the player turns it off here
        Quiet();
        Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k), "a press that was meant for ON turns uploads on");
        Expect(look(100) == "OFF" && !sloppi_client_press_upload(k), "a double press turns uploads on");
        Quiet();
        look(600);
        std::this_thread::sleep_for(std::chrono::milliseconds(600)); // another page
        Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k), "the press that opened the page turns uploads on");
        Quiet();
        Expect(look(700) == "OFF" && sloppi_client_press_upload(k) == 1, "the switch does not work");
        Answer(NextChange(keys[k], true), 200, user("ALPHA#1", k, true));
        Quiet();
        Expect(Text(k) == "ON" && sloppi_client_press_upload(k) == 1, "turning it off has to wait");
        Answer(NextChange(keys[k], false), 200, user("ALPHA#1", k, false));
        SloppiClient::look_ms = 0;
        Stop();

        Fresh("a switch that is pressed while nobody is signed in");
        Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k) && Status().find("Sign in") != std::string::npos, "the player is not told: " + Status());
        Quiet();
        Stop();

        Fresh("what the player is told while nothing can be saved");
        SignInAs("ALPHA#1", kTokenA, true, true);
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().state = SLOPPI_CLI_ONLINE;
            Client().status_text = "Online as ALPHA#1";
        }
        {
            NoSaving now;
            sloppi_client_set_region(2);
            Expect(Status().find("can't save your settings") != std::string::npos, "the player is not told: " + Status());
            Client().status_text = "Opponent disconnected.";
            Expect(Status() == "Opponent disconnected.", "it hides the news: " + Status());
            Registry(false);
            Expect(Text(k) == "ON" && sloppi_client_press_upload(k) == 1, "the switch does not work");
            Answer(NextChange(keys[k], false), 0);
            Quiet();
            Client().status_text = "Opponent disconnected.";
            Expect(Status() == kNotKept, "the player is not told that the choice may be lost: " + Status());
            Registry(true);
        }
        Stop();

        Fresh("the server has not heard the last \"off\", and the player wants it on again");
        SignInAs("ALPHA#1", kTokenA, true, true);
        Expect(Text(k) == "ON" && sloppi_client_press_upload(k) == 1, "the switch does not work");
        Answer(NextChange(keys[k], false), 0);
        Quiet();
        Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k) && Status().find("Try again in a moment") != std::string::npos, "it counts before the server has heard the \"off\": " + Status());
        Answer(NextChange(keys[k], false), 200, User("ALPHA#1", k == 1, k == 0, 2)); // it is told now, and not only when its time has come
        Quiet();
        Expect(Text(k) == "OFF" && sloppi_client_press_upload(k) == 1, "a moment later it does not work either");
        Answer(NextChange(keys[k], true, kTokenA, 2), 200, User("ALPHA#1", true, true, 3));
        Quiet();
        Expect(Is(k) == 1, "it is not on");
        Stop();

        Fresh("the registry takes the choice, but Windows does not say that it is on the disk");
        SignInAs("ALPHA#1", kTokenA, true, true);
        {
            NoSaving now;
            sloppi::flush_fails = true;
            Expect(Text(k) == "ON" && sloppi_client_press_upload(k) == 1, "the switch does not work");
            Answer(NextChange(keys[k], false), 0);
            Quiet();
            Expect(Status() == kNotKept, "it counts as saved: " + Status());
            sloppi::flush_fails = false;
            const auto save = [] {
                std::lock_guard<std::mutex> lk(Client().mu);
                Client().SaveConfigLocked();
            };
            save();
            Expect(Status() != kNotKept, "it is saved now, and the warning stays");
        }
        Stop();

        Fresh("a switch that was pressed without having been drawn");
        SignInAs("ALPHA#1", kTokenA, false, false);
        Expect(!sloppi_client_press_upload(k), "a switch that nobody has seen works");
        Quiet();
        Stop();
    }
}

// ---------------------------------------------------------------------------------------------------------------- choices that come too late
// The review of 24 December 2026, fifth round, with the real worker. The same rule in every order there is: EveryOrder.
static const char *const kKeys[2] = {kR, kD};
static std::string Kind(int k) { return k ? "debug logs: " : "replays: "; }
// One setting has this value and number; the other one is off, or `other`.
static std::string One(int k, bool value, uint64_t number, bool other = false) {
    json j = json::parse(User("ALPHA#1", k ? other : value, k ? value : other));
    j[(k ? kD : kR) + std::string("_id")] = Id(number);
    return j.dump();
}
static std::string Changes() { // the changes of a setting among everything that it still asks
    std::string sent;
    for (int done = 0; done < 2;) {
        const auto call = NextIfAny();
        done = call ? 0 : done + 1;
        if (!call) continue;
        if (call->path == "/v1/me/privacy") sent += call->body;
        Answer(call, 0);
    }
    return sent;
}

// Finding 1: an "on" waits behind a slow question, and is not wanted any more when its turn comes.
static void NotWantedAnyMore(int k) {
    for (const int why : {0, 1, 2, 3}) {
        const std::string name = Kind(k) + "an opt-in that is not wanted any more when it could be sent, case " + std::to_string(why);
        Fresh(name.c_str());
        SignInAs("ALPHA#1", kTokenA, false, false);
        Client().Enqueue(Command{CmdKind::RefreshMe});
        const auto slow = Next("GET", "/v1/me");
        Expect(Text(k) == "OFF" && sloppi_client_press_upload(k) == 1 && Text(k) == "WAITING", "test set-up");
        Copy next;
        if (why == 0) Expect(sloppi_client_press_upload(k) == 1, "the player can't take it back");
        if (why == 1) sloppi_client_logout();
        if (why == 2) {
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().own.Lose(); // and a new window owns the settings
            next.Start();
            Expect(next.Owner(), "test set-up");
        }
        if (why == 3) { // the same account in a new session
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().SignedInLocked("ALPHA#1", kTokenB);
        }
        Answer(slow, 200, User("ALPHA#1", false, false));
        const std::string sent = Changes();
        Expect(sent.find("true") == std::string::npos, "it is sent all the same: " + sent);
        Expect((why == 0) == (sent == json{{kKeys[k], false}}.dump()), "the \"off\" is not sent, or too much: " + sent);
        Expect(Is(k) == 0, "on");
        if (why == 2) next.Close();
        sloppi_client_shutdown();
    }
}

static void RefusedByTheServer(int k) {
    const std::string refused = Kind(k) + "an opt-in that the server refuses, because something has changed";
    for (const bool on_elsewhere : {false, true}) {
        Fresh(refused.c_str());
        SignInAs("ALPHA#1", kTokenA, false, false);
        Turn(k, true);
        Answer(NextChange(kKeys[k], true), 409, "{\"detail\":\"changed\"}");
        const auto ask = Next("GET", "/v1/me"); // it asks, and shows what the server says. It does not send its "on" again, nor an "off".
        Expect(Is(k) == 0 && Text(k) == "CHECKING" && Status().find("changed meanwhile") != std::string::npos, "the player is not told: " + Status());
        Answer(ask, 200, One(k, on_elsewhere, 4));
        Quiet();
        Expect(Text(k) == (on_elsewhere ? "ON" : "OFF") && Saved().find("uploads_refused") == std::string::npos, "it does not show what the server has");
        if (!on_elsewhere) {
            Turn(k, true);
            Answer(NextChange(kKeys[k], true, kTokenA, 4), 200, One(k, true, 5));
            Quiet();
            Expect(Is(k) == 1, "a new press does not count");
        }
        Stop();
    }
}

static void NumberThatWasSeen(int k) {
    const std::string seen = Kind(k) + "the number belongs to what the player saw";
    Fresh(seen.c_str());
    SignInAs("ALPHA#1", kTokenA, false, false);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    const auto newer = Next("GET", "/v1/me");
    Turn(k, true); // the picture is from before the answer, which knows of something newer
    Answer(newer, 200, One(k, false, 9));
    Answer(NextChange(kKeys[k], true, kTokenA, 1), 409);
    Answer(Next("GET", "/v1/me"), 200, One(k, false, 9));
    Quiet();
    Expect(Text(k) == "OFF", "wrong state");
    Expect(Text(k) == "OFF" && (Client().Enqueue(Command{CmdKind::RefreshMe}), Answer(Next("GET", "/v1/me"), 200, One(k, false, 11)), Quiet(), !sloppi_client_press_upload(k)), "an old picture counts");
    Quiet();
    Stop();
}

static void ServerWithoutIds(int k) {
    const std::string old_server = Kind(k) + "a server without ids";
    Fresh(old_server.c_str());
    const auto plain = [](bool replays, bool debug) { return json{{"friend_code", "ALPHA#1"}, {kR, replays}, {kD, debug}}.dump(); };
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    Answer(Next("GET", "/v1/me"), 200, plain(true, true)); // turned on there with an older game
    Quiet();
    Expect(Is(kReplay) == 0 && Is(kLog) == 0, "on without an id");
    EndMatch("m-1", true);
    Answer(ResultThen("m-1"), 200);
    Leaderboard();
    Quiet(); // and no upload
    Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k) && Status().find("This server is too old for uploads") == 0, "the player is not told: " + Status());
    for (const std::string &id : std::vector<std::string>{"", "7", std::string(31, '0'), std::string(33, '0'), std::string(31, '0') + "G", std::string(31, '0') + "\n", Id(7) + "\r\nX: y"}) { // it only asks, in case the server has ids now
        json odd = json::parse(One(k, false, 7));
        odd[kKeys[k] + std::string("_id")] = id;
        Answer(Next("GET", "/v1/me"), 200, odd.dump());
        Quiet();
        Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k), "it turns something on without a real id: " + id);
    }
    Answer(Next("GET", "/v1/me"), 200, One(k, false, 7)); // and now it has
    Quiet();
    Turn(k, true);
    Answer(NextChange(kKeys[k], true, kTokenA, 7), 200, plain(k == 0, k == 1)); // but then it is an older one again
    Quiet();
    Expect(Is(k) == 0, "on without the id of the permission");
    Stop();
}

// Finding 3: only a clear answer about this account counts.
static void UnclearAnswers(int k) {
    const std::vector<std::string> unclear = {"", "null", "[]", "{}", "not json", "\"yes\"", "{\"friend_code\":\"ALPHA#1\"}", "{\"opt_in_replays\":true,\"opt_in_debug\":true}",
        "{\"friend_code\":\"BRAVO#2\",\"opt_in_replays\":X,\"opt_in_debug\":X}", "{\"friend_code\":null,\"opt_in_replays\":X,\"opt_in_debug\":X}", "{\"friend_code\":[\"ALPHA#1\"],\"opt_in_replays\":X,\"opt_in_debug\":X}",
        "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":null,\"opt_in_debug\":null}", "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":2,\"opt_in_debug\":2}", "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":-1,\"opt_in_debug\":-1}",
        "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":\"X\",\"opt_in_debug\":\"X\"}", "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":1.0,\"opt_in_debug\":0.0}", "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":4294967297,\"opt_in_debug\":4294967296}",
        "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":[X],\"opt_in_debug\":{}}"};
    const auto filled = [](std::string text, bool value) {
        for (size_t at; (at = text.find('X')) != std::string::npos;) text.replace(at, 1, value ? "true" : "false");
        return text;
    };
    const std::string strict = Kind(k) + "an answer that says nothing clear";
    Fresh(strict.c_str());
    SignInAs("ALPHA#1", kTokenA, true, true);
    for (const auto &text : unclear) { // before an upload
        EndMatch("m-1", k == 1);
        Answer(ResultThen("m-1"), 200);
        Leaderboard();
        for (int asked = 0; asked <= k; ++asked) Answer(Next("GET", "/v1/me"), 200, filled(text, true));
        Quiet(); // no upload
        Expect(Is(kReplay) == 1 && Is(kLog) == 1, "it changes a setting: " + text);
    }
    Turn(k, false);
    for (const auto &text : unclear) { // to a refusal
        Answer(NextChange(kKeys[k], false), 200, filled(text, false));
        Quiet();
        Expect(Is(k) == 0 && Saved().find("uploads_refused") != std::string::npos && !Note().empty(), "the refusal is forgotten after " + text);
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Expect(Client().privacy_retry_ms != 0, "it is not sent again");
            Client().privacy_retry_ms = 1;
        }
        Client().cv.notify_all();
    }
    Answer(NextChange(kKeys[k], false), 200, One(k, false, 3, true));
    Quiet();
    Expect(Saved().find("uploads_refused") == std::string::npos && Note().empty(), "a clear answer does not count");
    for (const auto &text : unclear) { // to an opt-in: nobody knows what is stored, so off is what it is told next
        Turn(k, true);
        Answer(NextChange(kKeys[k], true, kTokenA, 3), 200, filled(text, true));
        Quiet();
        Expect(Is(k) == 0, "it is on after " + text);
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, One(k, true, 3, true));
        Answer(NextChange(kKeys[k], false), 200, One(k, false, 3, true));
        Quiet();
    }
    Stop();
    Fresh(strict.c_str());
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenA, true, true));
    for (const auto &text : unclear) { // after a sign-in
        Answer(Next("GET", "/v1/me"), 200, filled(text, true));
        Quiet();
        Expect(Is(kReplay) == 0 && Is(kLog) == 0 && Text(k) == "CHECKING", "it is on after " + text);
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Expect(Client().privacy_retry_ms != 0, "it does not ask again");
            Client().privacy_retry_ms = 1;
        }
        Client().cv.notify_all();
    }
    Answer(Next("GET", "/v1/me"), 200, "{\"friend_code\":\"ALPHA#1\",\"opt_in_replays\":1,\"opt_in_debug\":0,\"opt_in_replays_id\":\"" + Id(1) + "\"}"); // as the server writes it
    Quiet();
    Expect(Is(kReplay) == 1 && Is(kLog) == 0, "a clear answer does not count");
    Stop();
}

// Finding 4: a picture that is not on the screen any more.
static void PictureThatIsGone(int k) {
    const std::string gone = Kind(k) + "pressed long after the switch was drawn last";
    Fresh(gone.c_str());
    SignInAs("ALPHA#1", kTokenA, false, false);
    SloppiClient::look_ms = look_ms;
    const auto look = [&](int ms) {
        for (int past = 0; past < ms; past += 20) Text(k), std::this_thread::sleep_for(std::chrono::milliseconds(20));
    };
    look(600);
    std::this_thread::sleep_for(std::chrono::milliseconds(720));
    Expect(!sloppi_client_press_upload(k), "it counts, without having been drawn again");
    look(600);
    std::this_thread::sleep_for(std::chrono::milliseconds(720));
    Expect(Text(k) == "OFF" && !sloppi_client_press_upload(k), "it counts right after it was drawn again");
    look(600);
    sloppi_client_hide_uploads(); // another page
    Expect(!sloppi_client_press_upload(k), "it counts on another page");
    Quiet();
    look(600);
    Expect(sloppi_client_press_upload(k) == 1, "the switch does not work");
    Answer(NextChange(kKeys[k], true), 200, One(k, true, 2));
    SloppiClient::look_ms = 0;
    Stop();
}

static void BothSwitches() {
    Fresh("both switches right after each other");
    SignInAs("ALPHA#1", kTokenA, false, false);
    Turn(kReplay, true);
    Turn(kLog, true);
    Answer(NextChange(kR, true), 200, One(0, true, 2));
    Answer(NextChange(kD, true), 200, User("ALPHA#1", true, true, 2));
    Quiet();
    Expect(Is(kReplay) == 1 && Is(kLog) == 1, "the second one does not count");
    Stop();
}

// A window that has lost the settings, and one that has them now. Whatever the old one was going to say is the new one's business: an "on" and also
// an "off", which was written down when it was pressed. The order of the review of 24 December 2026, sixth round, finding 3; and the same with the
// registry or the settings file out of reach at the press, and with a new owner that is closed or killed in between.
static void FormerOwner(int k) {
    for (int variant = 0; variant < 6; ++variant) {
        const std::string name = Kind(k) + "a window that lost the settings, and one that has them now, case " + std::to_string(variant);
        Fresh(name.c_str());
        SignInAs("ALPHA#1", kTokenA, false, false);
        Copy next;
        bool server[2] = {false, false};
        numbers[0][0] = numbers[0][1] = 1;
        Client().Enqueue(Command{CmdKind::RefreshMe});
        const auto slow = Next("GET", "/v1/me");
        Turn(k, true);
        {
            Registry(variant != 1);
            std::unique_ptr<NoSaving> unsaved(variant == 2 ? new NoSaving : nullptr);
            Turn(k, false);
        }
        Registry(true);
        Expect(Is(k) == 0, "it is still on");
        {
            std::lock_guard<std::mutex> lk(Client().mu);
            Client().own.Lose();
        }
        next.Start();
        if (variant == 3) next.Kill(), next.Start(); // before it could tell the server
        if (variant == 4) next.Close(), next.Start();
        Expect(next.Owner() && next.c->consent.Owes("ALPHA#1", (sloppi::Upload)k), "the next owner does not know the refusal");
        next.Serve(server);
        Expect(!server[k] && numbers[0][k] == 2 && Saved().find("uploads_refused") == std::string::npos && Note().empty(), "the next owner did not tell the server");
        Expect(next.Press(k), "the player can't turn it on again");
        next.Serve(server);
        Expect(server[k] && next.Is(k) == 1, "a clear \"on\" does not count");
        if (variant == 5) next.Kill();
        Answer(slow, 200, User("ALPHA#1", false, false));
        Expect(Changes().empty(), "the old window still says something about uploads");
        Expect(Is(k) == 0 && server[k], "a choice of the old window undid the newer one");
        Expect(!sloppi_client_press_upload(k) && Changes().empty(), "a press in the old window counts");
        sloppi_client_shutdown();
        if (variant == 5) next.Start(), next.Serve(server);
        Expect(server[k] && next.Is(k) == 1 && Saved().find("uploads_refused") == std::string::npos, "the newer choice is lost");
        next.Close();
    }
    // Neither place worked at the press. Then no other window can know, and the old one has to say so instead of keeping quiet.
    const std::string name = Kind(k) + "a refusal that was written nowhere when the settings were lost";
    Fresh(name.c_str());
    SignInAs("ALPHA#1", kTokenA, true, true);
    Client().Enqueue(Command{CmdKind::RefreshMe});
    const auto slow = Next("GET", "/v1/me");
    {
        NoSaving unsaved;
        Registry(false);
        Turn(k, false);
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().own.Lose();
    }
    Registry(true);
    Answer(slow, 200, User("ALPHA#1", true, true));
    Expect(Changes().empty() && Is(k) == 0, "the old window still says something about uploads");
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Expect(Client().save_problem && std::strstr(Client().save_problem, "can't be saved. Use My account."), "the player is not told");
    }
    sloppi_client_shutdown();
}

// The same names twice in one answer. json keeps the last value and does not say so, so these are real bytes.
static void TwiceInOneAnswer(int k) {
    const std::string key = kKeys[k], other = kKeys[1 - k];
    const auto answer = [&](const std::string &extra, bool first, bool last) { // a clear answer about this account, with something in front of it or behind it
        const std::string clear = One(k, last, 3, true), more = extra.empty() ? "\"" + key + "\":" + (first ? "true" : "false") : extra;
        return "{" + more + "," + clear.substr(1);
    };
    const auto behind = [&](const std::string &extra, bool last) { return One(k, last, 3, true).substr(0, One(k, last, 3, true).size() - 1) + "," + extra + "}"; };
    const auto twice = [&](bool value) { // whatever this says in the end, one of the two is `value`
        std::vector<std::string> all = {answer("", true, false), answer("", false, true), answer("", value, value), answer("\"friend_code\":\"BRAVO#2\"", false, value), answer("\"friend_code\":\"ALPHA#1\"", false, value),
            answer("\"" + key + "_id\":\"" + Id(9) + "\"", false, value), behind("\"" + key + "\":" + (value ? "true" : "false"), value), behind("\"" + key + "\":" + (value ? "1" : "0"), value),
            behind("\"friend_code\":\"ALPHA#1\"", value), behind("\"" + key + "_id\":\"" + Id(3) + "\"", value), behind("\"" + other + "\":true", value),
            behind("\"opt\\u005fin" + key.substr(6) + "\":" + (value ? "true" : "false"), value), behind("\"more\":{\"a\":1,\"a\":1}", value), behind("\"more\":[{\"a\":1,\"a\":2}]", value)};
        for (const auto &text : all) Expect(json::accept(text), "test set-up: " + text);
        return all;
    };
    const std::string name = Kind(k) + "an answer with a name in it twice";
    Fresh(name.c_str());
    SignInAs("ALPHA#1", kTokenA, true, true);
    for (const auto &text : twice(true)) { // before an upload
        EndMatch("m-1", k == 1);
        Answer(ResultThen("m-1"), 200);
        Leaderboard();
        for (int asked = 0; asked <= k; ++asked) Answer(Next("GET", "/v1/me"), 200, text);
        Quiet(); // no upload
        Expect(Is(kReplay) == 1 && Is(kLog) == 1, "it changes a setting: " + text);
    }
    Turn(k, false);
    for (const auto &text : twice(false)) { // to a refusal. The order of the review: the first one says true, and the last one false
        Answer(NextChange(key.c_str(), false), 200, text);
        Quiet();
        Expect(Is(k) == 0 && Saved().find("uploads_refused") != std::string::npos && !Note().empty(), "the refusal is forgotten after " + text);
        std::lock_guard<std::mutex> lk(Client().mu);
        Expect(Client().privacy_retry_ms != 0, "it is not sent again");
        Client().privacy_retry_ms = 1;
        Client().cv.notify_all();
    }
    Answer(NextChange(key.c_str(), false), 200, One(k, false, 3, true));
    Quiet();
    Expect(Saved().find("uploads_refused") == std::string::npos && Note().empty(), "a clear answer does not count");
    for (const auto &text : twice(true)) { // to an opt-in
        Turn(k, true);
        Answer(NextChange(key.c_str(), true, kTokenA, 3), 200, text);
        Quiet();
        Expect(Is(k) == 0, "it is on after " + text);
        Client().Enqueue(Command{CmdKind::RefreshMe});
        Answer(Next("GET", "/v1/me"), 200, One(k, true, 3, true));
        Answer(NextChange(key.c_str(), false), 200, One(k, false, 3, true));
        Quiet();
    }
    Stop();
    // A sign-in: whose session is it?
    const std::string user = User("ALPHA#1", true, true), token = std::string("\"access_token\":\"") + kTokenA + "\"";
    for (const auto &text : {"{" + token + "," + token + ",\"user\":" + user + "}", "{\"access_token\":\"" + std::string(kTokenB) + "\"," + token + ",\"user\":" + user + "}",
                             "{" + token + ",\"user\":" + User("BRAVO#2", true, true) + ",\"user\":" + user + "}", "{" + token + ",\"user\":{\"friend_code\":\"BRAVO#2\"," + user.substr(1) + "}"}) {
        Fresh(name.c_str());
        LogIn("ALPHA#1");
        Answer(Next("POST", "/v1/auth/login"), 200, text);
        Quiet();
        Expect(!sloppi_client_is_signed_in() && Saved().find("ALPHA") == std::string::npos, "it is signed in after " + text);
        Stop();
    }
}

// A match belongs to the permission that counts when its battle begins, and to no later one.
static void MatchesAndPermissions(int k) {
    const std::string name = Kind(k) + "a match and a later permission";
    Fresh(name.c_str());
    SignInAs("ALPHA#1", kTokenA, false, false);
    uint64_t number = 1;
    const auto turn = [&](bool on) {
        Turn(k, on);
        Answer(NextChange(kKeys[k], on, kTokenA, number), 200, One(k, on, number + 1));
        ++number;
        Quiet();
        Expect(Is(k) == on, "test set-up");
    };
    const auto finish = [&](const char *id, bool uploads) {
        EndMatch(id, k == 1);
        Answer(ResultThen(id), 200);
        Leaderboard();
        if (uploads) Answer(Next("GET", "/v1/me"), 200, One(k, true, number)), Answer(NextPost(k ? "logtail" : "replay", number), 200);
        Quiet();
    };
    StartMatch("m-1"); // off when it begins, on when it ends
    turn(true);
    finish("m-1", false);
    StartMatch("m-2"); // off and on again in between
    turn(false), turn(true);
    finish("m-2", false);
    StartMatch("m-3"); // the same, elsewhere. The game only hears of the new one
    number += 2;
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, One(k, true, number));
    Quiet();
    finish("m-3", false);
    StartMatch("m-4");
    finish("m-4", true);
    StartMatch("m-5"); // the end of a session ends what it allowed, also if the next one is the same account under the same id
    SignOut();
    LogIn("ALPHA#1");
    Answer(Next("POST", "/v1/auth/login"), 200, Session("ALPHA#1", kTokenB, true, true));
    Answer(Next("GET", "/v1/me"), 200, One(k, true, number));
    Quiet();
    EndMatch("m-5", k == 1);
    Answer(ResultThen("m-5", kTokenB), 200);
    Leaderboard();
    Quiet();
    // The server knows better, and says no. Then the game asks, so that the next match has the permission that counts.
    EndMatch("m-6", k == 1);
    Answer(ResultThen("m-6", kTokenB), 200);
    Leaderboard();
    Answer(Next("GET", "/v1/me"), 200, One(k, true, number));
    Answer(NextPost(k ? "logtail" : "replay", number), 403);
    number += 2;
    Answer(Next("GET", "/v1/me"), 200, One(k, true, number));
    Quiet();
    EndMatch("m-7", k == 1);
    Answer(ResultThen("m-7", kTokenB), 200);
    Leaderboard();
    Answer(Next("GET", "/v1/me"), 200, One(k, true, number));
    Answer(NextPost(k ? "logtail" : "replay", number), 200);
    Quiet();
    Stop();
}

// Finding 5: the log of one window can be about two accounts.
static void LogOfTwoAccounts() {
    Fresh("a debug log after another account was signed in before");
    netplay::telemetry::log = "SSB64 Sloppi: launching battle (match=m-of-ALPHA, slot=0, first line)\n";
    SignInAs("ALPHA#1", kTokenA, false, false);
    netplay::telemetry::log += "SSB64 Netplay: DESYNC at frame 111 (local 000000aa remote 000000bb)\n";
    SignOut();
    SignInAs("BRAVO#2", kTokenB, false, true);
    netplay::telemetry::log += "SSB64 Netplay: DESYNC at frame 222 (local 000000cc remote 000000dd)\n";
    EndMatch("m-1", true);
    Answer(ResultThen("m-1", kTokenB), 200);
    Leaderboard();
    const auto log = NextUpload("logtail", false, true, "BRAVO#2");
    Expect(log->body.find("frame 222") != std::string::npos && log->body.find(kKnownLine) != std::string::npos, "its own lines are missing: " + log->body);
    Expect(log->body.find("frame 111") == std::string::npos && log->body.find("m-of-ALPHA") == std::string::npos, "it has lines of the other account");
    Answer(log, 200);
    Quiet();
    test = "a log that can't be identified";
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().log_from = -1;
    }
    EndMatch("m-2", true);
    Answer(ResultThen("m-2", kTokenB), 200);
    Leaderboard();
    Quiet();
    Stop();
}

// A debug log begins where the permission for it does: nothing that happened while debug logs were off is ever in one.
static void LogFromBefore() {
    Fresh("a debug log and what happened before it was allowed");
    using netplay::telemetry::log;
    uint64_t number = 1;
    const auto happens = [](const char *frame) { log += "SSB64 Netplay: DESYNC at frame " + std::string(frame) + " (local 000000aa remote 000000bb)\n"; };
    const auto turn = [&](bool on) {
        Turn(1, on);
        Answer(NextChange(kD, on, kTokenA, number), 200, One(1, on, number + 1));
        ++number;
        Quiet();
    };
    const auto upload = [&](const char *id) {
        EndMatch(id, true);
        Answer(ResultThen(id), 200);
        Leaderboard();
        Answer(Next("GET", "/v1/me"), 200, One(1, true, number));
        const auto sent = NextPost("logtail", number);
        const std::string body = sent->body;
        Answer(sent, 200);
        Quiet();
        return body;
    };
    const auto has = [](const std::string &body, const char *frame) { return body.find("frame " + std::string(frame)) != std::string::npos; };
    happens("111"); // before the sign-in
    SignInAs("ALPHA#1", kTokenA, false, false);
    happens("222"); // signed in, and debug logs are off
    turn(true);
    happens("333");
    std::string body = upload("m-1");
    Expect(has(body, "333") && !has(body, "111") && !has(body, "222"), "the first log: " + body);
    turn(false);
    happens("444"); // off again
    turn(true);
    happens("555");
    body = upload("m-2");
    Expect(has(body, "555") && !has(body, "333") && !has(body, "444"), "the log of a new permission: " + body);
    number += 2; // turned off and on again elsewhere. The game hears of it here
    happens("666");
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(Next("GET", "/v1/me"), 200, One(1, true, number));
    Quiet();
    happens("777");
    body = upload("m-3");
    Expect(has(body, "777") && !has(body, "555") && !has(body, "666"), "the log after a change elsewhere: " + body);
    body = upload("m-4");
    Expect(has(body, "777"), "the same permission, and a log that begins later");
    Stop();
}

// Finding 6: an old window notes the end of a session that the file does not have any more.
static void NoteOfAnOldSession() {
    const bool off[2] = {false, false};
    Fresh("the end of a session that the settings file does not have any more");
    Stop();
    Copy one, two;
    one.Start();
    one.SignIn(0, off);
    two.Start();
    one.SignIn(1, off);
    two.c->SessionOverLocked();
    Expect(SignedOutMark().size() == 16, "test set-up");
    two.Close();
    one.Close();
    const std::string file = Saved();
    one.Start(); // it has nothing to save
    Expect(one.Who() == 1 && SignedOutMark().empty() && Saved() == file, "the note stays");
    one.Close();
}

static void EndBeforeAnUpload() {
    Fresh("the session ends when it is asked before an upload, and nothing else is asked later");
    SignInAs("ALPHA#1", kTokenA, true, false);
    EndMatch("m-3", false);
    Answer(ResultThen("m-3"), 200);
    Leaderboard();
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().online_base_id = "m-3"; // the rematch
    }
    Answer(Next("GET", "/v1/me"), 401);
    Quiet();
    Expect(sloppi_client_is_signed_in(), "that ends the rematch");
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().online_base_id.clear();
        Expect(Client().privacy_retry_ms != 0, "it does not ask again");
        Client().privacy_retry_ms = 1;
    }
    Client().cv.notify_all();
    Answer(Next("GET", "/v1/me"), 401);
    Quiet();
    Expect(!sloppi_client_is_signed_in(), "the session goes on for ever");
    Stop();
}

// The same "off" can wait for two sessions. Once the server has it, the other one must not undo a newer "on".
static void OneOffForTwoSessions(int k) {
    const std::string name = Kind(k) + "an \"off\" that waits for two sessions";
    Fresh(name.c_str());
    SignInAs("ALPHA#1", kTokenA, true, true);
    Turn(k, false);
    const auto first = NextChange(kKeys[k], false);
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        Client().SignedInLocked("ALPHA#1", kTokenB); // it asks what the account allows, and tells the server again
    }
    Client().Enqueue(Command{CmdKind::RefreshMe});
    Answer(first, 0);
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    {
        std::lock_guard<std::mutex> lk(Client().mu);
        const auto refusals = Client().consent.Refusals();
        Expect(refusals.size() == 1, "test set-up");
        Client().AskPrivacyLocked((sloppi::Upload)k, false, refusals[0].decision); // once more
    }
    Answer(NextChange(kKeys[k], false, kTokenB), 200, One(k, false, 2, true));
    Quiet(); // and not the other one
    Turn(k, true);
    Answer(NextChange(kKeys[k], true, kTokenB, 2), 200, One(k, true, 3, true));
    Quiet();
    Expect(Is(k) == 1, "the older \"off\" undoes a newer \"on\"");
    Stop();
}

// Turned off and on again elsewhere while an upload waits here. The player did not allow that one any more, and it shows only in the server's number.
static void OffAndOnElsewhere(int k) {
    const std::string name = Kind(k) + "turned off and on again elsewhere";
    Fresh(name.c_str());
    SignInAs("ALPHA#1", kTokenA, true, true);
    for (const char *const match : {"m-1", "m-2"}) {
        const bool after = !std::strcmp(match, "m-2");
        EndMatch(match, k == 1);
        Answer(ResultThen(match), 200);
        Leaderboard();
        Answer(Next("GET", "/v1/me"), 200, One(k, true, 3, true)); // it was 1
        if (k || after) Answer(Next("POST", "/v1/uploads/replay"), 200);
        if (k && after) Answer(Next("GET", "/v1/me"), 200, One(k, true, 3, true)), Answer(Next("POST", "/v1/uploads/logtail"), 200);
        Quiet(); // the one that waited is not sent, and the next one is
        Expect(Is(kReplay) == 1 && Is(kLog) == 1, "the switch does not say ON");
    }
    Stop();
}

static void LateChoices() {
    for (const int k : {0, 1}) OffAndOnElsewhere(k), NotWantedAnyMore(k), RefusedByTheServer(k), NumberThatWasSeen(k), ServerWithoutIds(k), UnclearAnswers(k), PictureThatIsGone(k), OneOffForTwoSessions(k);
    for (const int k : {0, 1}) FormerOwner(k), TwiceInOneAnswer(k), MatchesAndPermissions(k);
    BothSwitches();
    LogOfTwoAccounts();
    LogFromBefore();
    NoteOfAnOldSession();
    EndBeforeAnUpload();
}

// ---------------------------------------------------------------------------------------------------------------- every order of events
// The player's last word on one setting of one account. An "off" counts at once, and more than every "on" before it. An "on" is a hope until the
// server has stored it. If the server refuses it, or nobody sends it, the word before goes on.
//
// And the server's own history, for uploads: a match may be uploaded if the setting was on there when its battle began, and has been on ever since.
// This knows nothing about ids or about what the game has heard. So it is no copy of what the game and the server compare.
struct LastWord {
    bool on, heard = false; // heard: the server has stored an "off" since this one was said
    int where = -1;         // the PC where it was said; -1: on the website
    std::map<int, int> hopes; // by number: where it was said
    static inline int count = 0;
    static inline int now = 0; // counts what changes on the server, and the battles that begin
    int since = 0;             // when the server turned it on; 0: it is off there
    void ServerHas(bool is_on) {
        if (!is_on) since = 0;
        else if (!since) since = ++now;
    }
    bool MayUpload(int began) const { return since && since <= began; }
    void Off(int from) {
        on = heard = false;
        where = from;
        hopes.clear();
    }
    int On(int from) { return hopes[++count] = from, count; }
    void Stored(int hope, bool says_on, bool stored) {
        if (const auto found = hopes.find(hope); found != hopes.end()) {
            if (stored) on = true, heard = false, where = found->second;
            hopes.erase(found);
        }
        heard |= !on && !says_on;
    }
    bool Off() const { return !on && heard; } // and the server knows
    bool OffAt(int pc) const { return !on && where == pc; }
};

// The player's last word counts, on the client and the server together. Every request has steps of its own here: the client sends it, the server
// stores it, and the client hears the answer or gives up, which does not stop the request. From the start this goes through every state that
// presses, the website, signing out and in, restarts, a lost lock and a second PC can lead to, in any order. The client is the real one, and the
// server does what the real one does (Store). At most `limit` requests wait in a window, and at most so many are on their way: without a limit there
// would be no end. There are three worlds: one PC where the window can lose the settings to another one, two PCs, and one window that also plays
// matches and uploads them. They have one account and one of the two settings; AnyWay has more.
//
// Two states are the same if nothing that can come tells them apart (State). Which request comes from where is a part of that, and which ids are equal,
// also among those that are out of date. SameKeySameFuture and the search itself check it.
struct Orders {
    enum World { kOnePc, kTwoPcs, kUploads };
    enum { kPress, kSend, kPageOpen, kPageOn, kPageOff, kRestart, kKill, kLose, kSignAgain, kLater, kPair, kBattle, kBattleEnds, kStore, kAnswer = kStore + 4, kGiveUp = kAnswer + 4, kSteps = kGiveUp + 4 };
    struct Wire {
        int window = kWebsite; // or the window that waits for the answer
        Command cmd{CmdKind::RefreshMe};
        sloppi::Consent::Stamp asked{};
        std::string token;
        bool stored = false;
        int status = 0;
        json reply;
        int hope = 0;
        bool for_upload = false; // it asks before an upload
    };
    static constexpr int kWebsite = -1, kNobody = -2; // the window has given up or is gone
    World world;
    bool two_pcs = world == kTwoPcs;
    Copy windows[2];
    bool busy[2] = {};
    std::vector<Wire> wires;
    bool server[2];
    LastWord word;
    std::map<uint64_t, int> pressed[2]; // the "on" of each decision in this window: its number in the last word's hopes
    std::optional<uint64_t> page;     // the id that the button on the website's question names, if one was opened
    int battle = 0;                   // when the match that is played now began
    std::optional<Command> upload;    // it has to ask first
    bool lost = false;                // window 0 has lost the lock, and window 1 is the owner
    static constexpr int k = kReplay;
    static inline int limit = 3;

    Orders(bool on, World which) : world(which), server{on, false}, word{on} {
        word.ServerHas(on);
        numbers[0][0] = numbers[0][1] = 5;
        windows[1].config = base / "pc2" / "sloppi_auth.json";
        for (const Copy &copy : windows) {
            std::error_code ec;
            for (const auto &file : std::filesystem::directory_iterator(copy.config.parent_path(), ec)) std::filesystem::remove(file.path(), ec);
            for (const char *what : {sloppi::kRefusals, sloppi::kSignedOut}) sloppi::TestForgetNotes(kRefusalNote, NoteName(what, copy.config), "");
        }
        for (int w = 0; w <= two_pcs; ++w) {
            Begin(w);
            windows[w].c->SignedInLocked(kCodes[0], NewToken());
        }
    }
    static std::string NewToken() {
        static int count = 0;
        return kTokenA + std::string("-o") + std::to_string(++count);
    }
    void Begin(int w) {
        windows[w].Start();
        busy[w] = false;
    }
    void Forget(int w) { // the window is gone: nobody hears what it had asked, but the server can still get it
        wires.erase(std::remove_if(wires.begin(), wires.end(), [&](const Wire &wire) { return wire.window == w && wire.stored; }), wires.end());
        for (Wire &wire : wires)
            if (wire.window == w) wire.window = kNobody;
        busy[w] = false;
        pressed[w].clear();
        if (!w) battle = 0, upload.reset();
    }
    int HopeOf(const Command &cmd, int w) const { // the press that this command in the window's queue is about, if it can still become the last word
        const auto press = pressed[w].find(cmd.decision);
        return cmd.kind == CmdKind::SetPrivacy && cmd.i2 && press != pressed[w].end() && word.hopes.count(press->second) ? press->second : 0;
    }
    int Place(int w) const { return two_pcs ? w : 0; }

    bool Can(int step, int w) const {
        const Copy &copy = windows[w];
        const int waiting = (int)wires.size();
        if (step >= kGiveUp) return step - kGiveUp < waiting && w == 0 && wires[step - kGiveUp].window >= 0;
        if (step >= kAnswer) return step - kAnswer < waiting && w == 0 && wires[step - kAnswer].stored && wires[step - kAnswer].window >= 0;
        if (step >= kStore) return step - kStore < waiting && w == 0 && !wires[step - kStore].stored;
        if (step == kPageOpen) return w == 0 && page != numbers[0][k];
        if (step == kPageOn) return w == 0 && page && waiting < limit;
        if (step == kPageOff) return w == 0 && waiting < limit;
        const bool queues = step == kPress || step == kLater || step == kSignAgain || step == kPair || step == kBattleEnds; // something more may wait in the window then
        if (queues && copy.Open() && copy.c->queue.size() >= size_t(limit)) return false; // or it could go on for ever
        if (world == kUploads && (step == kKill || step == kLose || w)) return false;
        if (step == kPair) return world == kUploads && !w && !battle && std::none_of(copy.c->queue.begin(), copy.c->queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::RefreshMe; });
        if (step == kBattle || step == kBattleEnds) return world == kUploads && !w && (step == kBattle ? !battle : battle != 0);
        if (!copy.Open()) return false;
        if (step == kLater) return copy.c->privacy_retry_ms != 0;
        if (step == kSend) return !busy[w] && !copy.c->queue.empty() && waiting < limit;
        if (step == kLose) return w == 0 && !two_pcs && !lost && copy.Owner();
        if (step == kRestart || step == kKill) return !lost || w == 1;
        return true;
    }

    void Do(int step, int w) {
        Copy &copy = windows[w];
        switch (step) {
        case kPress: {
            copy.Draw(k);
            const auto says = copy.c->drawn[k].says;
            const bool owns = copy.c->own.StillHeld();
            const bool counts = copy.c->PressLocked(sloppi::kReplays);
            const bool off = says == SloppiClient::kOn || says == SloppiClient::kWaiting || says == SloppiClient::kChecking;
            Expect(counts ? owns : !(off && owns), counts ? "a press counts in a window without the settings" : "a refusal does not count");
            if (counts && off) word.Off(Place(w));
            else if (counts) pressed[w][copy.c->consent.Now()[k]] = word.On(Place(w));
            break;
        }
        case kSend: {
            Wire wire;
            wire.cmd = std::move(copy.c->queue.front());
            copy.c->queue.pop_front();
            const bool change = wire.cmd.kind == CmdKind::SetPrivacy;
            if (wire.cmd.kind == CmdKind::UploadFile) { // as the worker does it
                if (!Allowed(wire.cmd)) break;
                upload = wire.cmd;
                wire.for_upload = true;
            } else if ((!change && wire.cmd.kind != CmdKind::RefreshMe) || (change && !copy.c->StillWantedLocked(wire.cmd))) break;
            wire.hope = HopeOf(wire.cmd, w);
            if (change) Expect(copy.c->own.StillHeld(), "a window that has lost the settings sends a choice");
            if (change && wire.cmd.i2) Expect(wire.hope || !word.OffAt(Place(w)), "it sends an \"on\", and that is not the player's last word");
            if (change && !wire.cmd.i2) Expect(!word.on || word.where != Place(w), "it sends an \"off\" after the player said \"on\" there");
            wire.window = w, wire.asked = copy.c->consent.Now(), wire.token = change ? wire.cmd.token : copy.c->access_token;
            busy[w] = true;
            wires.push_back(std::move(wire));
            break;
        }
        case kPageOpen: page = numbers[0][k]; break;
        case kPageOn:
        case kPageOff: {
            Wire wire;
            wire.cmd = Command{CmdKind::SetPrivacy};
            wire.cmd.i1 = k, wire.cmd.i2 = step == kPageOn, wire.cmd.account = kCodes[0];
            if (step == kPageOn) wire.cmd.id = Id(*page), wire.hope = word.On(-1); // an "off" names none
            else word.Off(-1);
            wires.push_back(std::move(wire)); // the browser can send the question's button again later
            break;
        }
        case kRestart:
        case kKill:
            step == kKill ? copy.Kill() : copy.Close();
            Forget(w);
            Begin(w);
            break;
        case kLose: // its lock is gone, and another window is started
            copy.c->own.Lose(); // the client does not know it yet
            lost = true;
            windows[1].config = copy.config;
            Begin(1);
            break;
        case kSignAgain:
            copy.c->SessionOverLocked();
            copy.c->SignedInLocked(kCodes[0], NewToken());
            break;
        case kPair: // the server has set up a match, and the game asks what counts now. The battle can begin before the answer
            copy.c->AskSettingsLocked(true);
            break;
        case kBattle:
            copy.c->MatchBeginsLocked();
            battle = ++LastWord::now;
            break;
        case kBattleEnds: {
            Command cmd{CmdKind::UploadFile, "replay"};
            cmd.allowed = copy.c->MatchAllowsLocked(sloppi::kReplays);
            cmd.token = copy.c->access_token;
            cmd.u1 = battle;
            battle = 0;
            if (cmd.allowed.permit) copy.c->queue.push_back(std::move(cmd));
            break;
        }
        case kLater: // its time to try again has come
            copy.c->RepeatRefusalsLocked();
            copy.c->AskSettingsLocked();
            break;
        default: {
            const int i = (step - kStore) % 4;
            Wire &wire = wires[i];
            if (step < kAnswer) {
                wire.stored = true;
                wire.status = 200;
                if (wire.cmd.kind == CmdKind::SetPrivacy) {
                    wire.status = Store(wire.cmd, server);
                    word.Stored(wire.hope, wire.cmd.i2, wire.status == 200);
                    word.ServerHas(server[k]);
                } else if (wire.cmd.kind == CmdKind::UploadFile && !wire.for_upload) {
                    wire.status = server[k] && wire.cmd.allowed.id == Id(numbers[0][k]) ? 200 : 403; // as the real one does it
                    if (wire.status == 200) Expect(word.MayUpload((int)wire.cmd.u1) && !word.Off(), "a match from before the permission is stored");
                }
                wire.reply = AccountOf(0, server);
                if (wire.window < 0) wires.erase(wires.begin() + i);
                break;
            }
            const Wire answer = wire;
            if (wire.stored) wires.erase(wires.begin() + i);
            else wire.window = kNobody; // the server can still get it
            busy[answer.window] = false;
            SloppiClient &c = *windows[answer.window].c;
            const bool said = step < kGiveUp;
            const bool waited = answer.cmd.kind == CmdKind::SetPrivacy && c.SwitchLocked(sloppi::kReplays) == SloppiClient::kWaiting;
            if (answer.cmd.kind == CmdKind::SetPrivacy) c.PrivacyAnswerLocked(answer.cmd, said ? answer.status : 0, said ? answer.reply : json());
            else if (answer.cmd.kind == CmdKind::UploadFile && !answer.for_upload) {
                if (said && answer.status == 403 && Allowed(answer.cmd)) c.queue.push_back(Command{CmdKind::RefreshMe});
            } else {
                const bool clear = said && c.access_token == answer.token;
                if (clear) c.ServerSaysLocked(answer.reply, answer.asked), c.SaveConfigLocked();
                const auto cmd = answer.for_upload ? std::exchange(upload, std::nullopt) : std::nullopt;
                if (cmd && clear && Allowed(*cmd)) {
                    Expect(!word.OffAt(0), "it uploads after the player said \"off\" there");
                    Wire post;
                    post.window = 0, post.cmd = *cmd, post.token = cmd->token;
                    busy[0] = true;
                    wires.push_back(std::move(post));
                }
            }
            // It could not be turned on, and the switch says OFF again. That is what the player knows then.
            if (waited && c.SwitchLocked(sloppi::kReplays) == SloppiClient::kOff) word.Off(Place(answer.window));
        }
        }
    }

    bool Allowed(const Command &cmd) { return windows[0].c->OwnsLocked() && windows[0].c->consent.StillAllows(sloppi::kReplays, cmd.allowed); }

    void Check() {
        Expect(!word.Off() || !server[k], "the server has it on again after the player's last word, an \"off\", was stored");
        for (int w : {0, 1}) {
            if (!windows[w].Open()) continue;
            Expect(!windows[w].c->consent.On(sloppi::kReplays) || !word.OffAt(Place(w)) || (lost && w == 0), "a window uploads after the player said \"off\" there");
            Expect(!windows[w].c->consent.On(sloppi::kDebug), "the other setting changed");
        }
        Expect(!server[kLog], "the other setting changed");
    }

    // Everything on its way arrives, the game is started again, and the client does what it still has to do.
    void Settle() {
        while (!wires.empty() && !failures) Do(wires[0].stored ? kAnswer : kStore, 0), Check();
        const int first = lost ? 1 : 0, last = two_pcs || lost ? 1 : 0;
        for (int w = first; w <= last; ++w) {
            Do(kRestart, w);
            if (windows[w].Who() < 0) windows[w].c->SignedInLocked(kCodes[0], NewToken()); // the session was ended in the other window
            Work(w), Check();
        }
        Expect(word.on || !server[k], "the player's last word was \"off\", and after a restart the server still has it on");
        for (int w = first; w <= last; ++w) { // a lookup, as before every upload
            windows[w].c->ServerSaysLocked(AccountOf(0, server), windows[w].c->consent.Now());
            Expect(windows[w].c->consent.On(sloppi::kReplays) == server[k], "a window does not know what the server has");
        }
        // And the player can still turn it on and off.
        for (const bool on : {true, false, true}) {
            if (windows[first].Is(k) == (on ? 1 : 0)) continue;
            Do(kPress, first), Work(first), Check();
            Expect(server[k] == on && windows[first].Is(k) == on, on ? "a clear \"on\" does not count" : "a clear \"off\" does not count");
        }
        if (world != kUploads) return;
        uploads = 0; // and a match under this permission is uploaded
        if (battle) Do(kBattleEnds, 0);
        Work(0), Do(kBattle, 0), Do(kBattleEnds, 0), Work(0);
        Expect(uploads == 1, "a new match under a clear permission is not uploaded");
    }
    int uploads = 0;
    void Work(int w) {
        for (int i = 0; i < 20 && Can(kSend, w); ++i) {
            Do(kSend, w);
            if (!busy[w]) continue;
            for (bool more = true; more;) { // an upload asks first, and then it goes out
                const int last = (int)wires.size() - 1;
                Do(kStore + last, 0);
                const bool post = wires[last].cmd.kind == CmdKind::UploadFile, asks = wires[last].for_upload;
                uploads += post && !asks && wires[last].status == 200;
                Do(kAnswer + last, 0);
                more = asks && busy[w];
            }
        }
    }

    // What makes a difference for everything that can come. An id only matters by which others are the same: so each one is told by its place among
    // all that are still known anywhere, and the server's is always one of them.
    struct Ids {
        std::vector<std::string> all;
        std::string operator[](const std::string &id) const {
            return id.empty() ? "-" : std::string(1, char('A' + (std::find(all.begin(), all.end(), id) - all.begin())));
        }
    };
    Ids KnownIds() const {
        std::set<std::string, std::greater<>> ids = {Id(numbers[0][k])};
        const auto of = [&](const Command &cmd) { ids.insert(cmd.kind == CmdKind::UploadFile ? cmd.allowed.id : cmd.id); };
        if (page) ids.insert(Id(*page));
        for (const Copy &copy : windows) {
            if (!copy.Open()) continue;
            ids.insert(copy.c->consent.Id(sloppi::kReplays));
            if (battle) ids.insert(copy.c->match.allowed[k].id); // what is left of a match that is over makes no difference: the next battle replaces it
            for (const Command &cmd : copy.c->queue) of(cmd);
        }
        if (upload) of(*upload);
        for (const Wire &wire : wires) {
            of(wire.cmd);
            if (wire.stored) ids.insert(wire.reply["opt_in_replays_id"].get<std::string>());
        }
        ids.erase("");
        return {{ids.begin(), ids.end()}};
    }
    std::string State() const {
        const Ids ids = KnownIds();
        std::string s = {char('0' + server[k]), char('0' + word.on), char('0' + word.heard), char('a' + word.where + 1), char('0' + lost)};
        s += ids[Id(numbers[0][k])] + (page ? ids[Id(*page)] : "-");
        for (int w : {0, 1}) {
            s += '|';
            const Copy &copy = windows[w];
            if (!copy.Open()) continue;
            const auto kind = sloppi::kReplays;
            const auto &c = copy.c->consent;
            s += {char('0' + copy.c->SwitchLocked(kind)), char('0' + c.Refuses(kind)), char('0' + copy.c->settings_known), char('0' + busy[w]), char('0' + copy.c->own.StillHeld()), char('0' + copy.c->own.Held()),
                  char('0' + (copy.c->privacy_retry_ms != 0)), SignIn(w)};
            s += ids[c.Id(kind)];
            if (!w && battle) s += "m" + Match(copy.c->match.allowed[k], battle, ids);
            for (const Command &cmd : copy.c->queue) s += Name(cmd, w, ids);
            for (const std::string &text : {Kept(w, true), Kept(w, false)}) s += text;
        }
        if (upload) s += "|u" + Match(upload->allowed, (int)upload->u1, ids);
        std::vector<std::string> all;
        for (const Wire &wire : wires) {
            const bool alive = wire.window >= 0;
            const auto hope = word.hopes.find(wire.hope);
            std::string one = alive ? ";" + std::to_string(wire.window) : wire.window == kWebsite ? ";w" : ";x";
            one += wire.stored ? "s" : hope == word.hopes.end() ? "-" : std::string("h") + char('a' + hope->second + 1); // where it will have been said
            one += Name(wire.cmd, alive ? wire.window : -1, ids) + (wire.for_upload ? "?" : "");
            if (wire.stored) one += std::to_string(wire.status) + wire.reply[kR].dump() + ids[wire.reply["opt_in_replays_id"]];
            if (alive && wire.asked == windows[wire.window].c->consent.Now()) one += "=";
            if (alive && wire.token == windows[wire.window].c->access_token) one += "t";
            all.push_back(std::move(one));
        }
        std::sort(all.begin(), all.end());
        for (const auto &one : all) s += one;
        return s;
    }
    // A match: under which id it is played, whether the window still allows it, and whether the server's history does.
    std::string Match(const sloppi::Consent::Permission &allowed, int began, const Ids &ids) const {
        return ids[allowed.id] + (windows[0].c->consent.StillAllows(sloppi::kReplays, allowed) ? "y" : "n") + (word.MayUpload(began) ? "y" : "n");
    }
    std::string Name(const Command &cmd, int w, const Ids &ids) const {
        if (cmd.kind == CmdKind::UploadFile) return "U" + Match(cmd.allowed, (int)cmd.u1, ids) + (w >= 0 && cmd.token == windows[w].c->access_token ? "t" : "");
        if (cmd.kind != CmdKind::SetPrivacy) return "?";
        std::string s = cmd.i2 ? "O" + ids[cmd.id] : "f";
        if (w >= 0) {
            const auto &c = windows[w].c;
            if (cmd.i2 && cmd.decision == c->consent.Now()[k]) s += '='; // an "off" is confirmed by its refusal only
            for (const auto &r : c->consent.Refusals())
                if (r.decision == cmd.decision) s += 'r';
            if (cmd.token == c->access_token) s += 't';
            if (HopeOf(cmd, w)) s += 'h';
        }
        return s;
    }
    char SignIn(int w) const { // of the settings file: none, one that is over, or another one than this window's
        std::ifstream in(windows[w].config, std::ios::binary);
        const json j = json::parse(in, nullptr, false);
        const std::string token = j.is_object() ? sloppi::OpenSecret(j.value("sign_in", "")) : "";
        std::string note;
        const bool over = sloppi::TestNotedRefusals(kRefusalNote, &note, (NoteName(sloppi::kSignedOut, windows[w].config) + " " + SloppiClient::Mark(token)).c_str()) && !note.empty();
        const auto &c = *windows[w].c;
        return char('a' + (token.empty() ? 0 : 1 + over + 2 * (token == c.access_token)) + 5 * (token == c.file_token) + 10 * c.access_token.empty());
    }
    std::string Kept(int w, bool file) const { // on that PC: a refusal in the settings file, or in the note
        std::string text;
        if (file) {
            std::ifstream in(windows[w].config, std::ios::binary);
            std::ostringstream all;
            all << in.rdbuf();
            text = all.str();
        } else sloppi::TestNotedRefusals(kRefusalNote, &text, NoteName(sloppi::kRefusals, windows[w].config).c_str());
        return text.find("\"replays\":true") != std::string::npos || text.find("\"replays\": true") != std::string::npos ? "R" : "-";
    }
};

// One state is the way to it from the start. The first move is not one: it says what the server has there, and how many moves were made in advance.
struct Move {
    uint8_t step, window;
};
using Way = std::vector<Move>;
static std::string Told(const Way &way) {
    static const char *const names[] = {"press", "send", "the question opens", "website on", "website off", "restart", "kill", "lock lost", "sign out and in", "time to try again", "a match is set up", "battle", "battle ends"};
    std::string text = way[0].step ? "server on" : "server off";
    for (size_t i = 1; i < way.size(); ++i) {
        const int step = way[i].step;
        text += ", " + (step < Orders::kStore ? std::string(names[step]) + (way[i].window ? " (2)" : "")
                                              : std::string(step < Orders::kAnswer ? "stored " : step < Orders::kGiveUp ? "answer " : "given up ") + std::to_string((step - Orders::kStore) % 4));
    }
    return text;
}
// A part of the search is done by other processes, and they hand over what they found in files. The length has four bytes: a state can have more than
// 255 characters (the review of 25 December 2026, seventh round, finding 17).
static void HandOver(std::ostream &out, const std::string &bytes) {
    const uint32_t size = (uint32_t)bytes.size();
    out.write((const char *)&size, sizeof(size)).write(bytes.data(), size);
}
static bool TakeOver(std::istream &in, std::string &bytes) {
    uint32_t size = 0;
    if (!in.read((char *)&size, sizeof(size))) return false;
    bytes.resize(size);
    return size == 0 || in.read(bytes.data(), size);
}
// Goes on from one state in every way there is, and also lets everything come to rest there. Gives each new way and what it leads to.
static void Expand(const Way &way, Orders::World world, const std::function<void(Way, std::string)> &found) {
    const auto replay = [&](Orders &o) {
        for (size_t i = 1; i < way.size(); ++i) o.Do(way[i].step, way[i].window);
    };
    std::vector<Move> moves;
    {
        Orders o(way[0].step, world);
        replay(o);
        for (int step = 0; step < Orders::kSteps; ++step)
            for (int w : {0, 1})
                if (o.Can(step, w)) moves.push_back({(uint8_t)step, (uint8_t)w});
        o.Settle();
        if (failures) return (void)std::printf("  after: %s\n", Told(way).c_str());
    }
    for (const Move move : moves) {
        Orders o(way[0].step, world);
        replay(o);
        o.Do(move.step, move.window);
        o.Check();
        Way next = way;
        next.push_back(move);
        if (failures) return (void)std::printf("  after: %s\n", Told(next).c_str());
        found(std::move(next), o.State());
    }
}

// The search follows only one of the ways that lead to a state. So two ways with the same key have to have the same future: the same steps are
// possible after both, and each of them leads to the same key again. This is a check of the test itself.
static std::multiset<std::string> Future(const Way &way, Orders::World world) {
    std::multiset<std::string> out;
    const auto replay = [&](Orders &o) {
        for (size_t i = 1; i < way.size(); ++i) o.Do(way[i].step, way[i].window);
    };
    std::vector<Move> moves;
    {
        Orders o(way[0].step, world);
        replay(o);
        for (int step = 0; step < Orders::kSteps; ++step)
            for (int w : {0, 1})
                if (o.Can(step, w)) moves.push_back({(uint8_t)step, (uint8_t)w});
    }
    for (const Move move : moves) { // which place a request has in the list is not part of the state
        const int step = move.step < Orders::kStore ? move.step : Orders::kStore + (move.step - Orders::kStore) / 4 * 4;
        Orders o(way[0].step, world);
        replay(o);
        o.Do(move.step, move.window);
        out.insert(std::to_string(step) + " " + std::to_string(move.window) + " " + o.State());
    }
    return out;
}
static bool SameFuture(const Way &a, const Way &b, Orders::World world) { return Future(a, world) == Future(b, world); }

// The review of 24 December 2026, sixth round, finding 6: the same request, once from the website and once from a window that is gone.
static void SameKeySameFuture() {
    Fresh("two ways with the same key have the same future");
    Stop();
    std::filesystem::create_directories(base / "pc2");
    sloppi::quick = true;
    const auto way = [](std::vector<int> steps) {
        Way w{{false, 0}};
        for (const int step : steps) w.push_back({(uint8_t)step, 0});
        return w;
    };
    const std::vector<int> begin = {Orders::kSend, Orders::kStore, Orders::kAnswer};
    std::vector<int> website = begin, window = begin;
    for (const int step : {Orders::kPageOpen, Orders::kPageOn, Orders::kKill}) website.push_back(step);
    for (const int step : {Orders::kPageOpen, Orders::kPress, Orders::kSend, Orders::kKill}) window.push_back(step);
    std::string keys[2];
    for (int i : {0, 1}) {
        const Way w = way(i ? window : website);
        Orders o(false, Orders::kOnePc);
        for (size_t n = 1; n < w.size(); ++n) Expect(o.Can(w[n].step, w[n].window), "test set-up: " + Told(w)), o.Do(w[n].step, w[n].window);
        keys[i] = o.State();
    }
    Expect(keys[0] != keys[1], "the two have one key: " + keys[0]);
    Expect(keys[0] != keys[1] || SameFuture(way(website), way(window), Orders::kOnePc), "an \"on\" from the website and one from a window that is gone have one key and two futures: " + keys[0]);

    // The first search for uploads that came to its end found these two: after the second one, the client still had the id of a match that was over.
    Orders::limit = 2;
    const int stored = Orders::kStore, answer = Orders::kAnswer, given_up = Orders::kGiveUp;
    const Way over[2] = {
        way({Orders::kPageOpen, Orders::kPageOff, Orders::kPageOn, stored + 1, Orders::kSend, stored + 1, answer + 1, Orders::kBattle, Orders::kBattleEnds, Orders::kSend, stored + 1, stored, answer,
             Orders::kRestart, Orders::kSend, Orders::kRestart, Orders::kSignAgain}),
        way({Orders::kPageOpen, Orders::kPageOn, stored, Orders::kSend, stored, answer, Orders::kBattle, Orders::kBattleEnds, Orders::kSend, stored, answer, Orders::kPress, given_up, Orders::kPageOn, stored + 1,
             Orders::kSend, Orders::kPress, stored + 1, given_up + 1, Orders::kSend, Orders::kPair, stored + 1, answer + 1, Orders::kSend, Orders::kPair, given_up + 1, Orders::kSignAgain})};
    for (int i : {0, 1}) {
        Orders o(false, Orders::kUploads);
        for (size_t n = 1; n < over[i].size() && !failures; ++n) Expect(o.Can(over[i][n].step, 0), "test set-up: " + Told(over[i])), o.Do(over[i][n].step, 0);
        keys[i] = o.State();
    }
    Expect(keys[0] != keys[1] || SameFuture(over[0], over[1], Orders::kUploads), "a match that is over makes one key with two futures: " + keys[0]);
    Orders::limit = 3;
    sloppi::quick = false;
}

// The same review, finding 17: however often something is done without sending anything, only so much waits; and a state arrives as it was handed over.
static void TheSearchHasAnEnd() {
    Fresh("the search has an end");
    Stop();
    std::filesystem::create_directories(base / "pc2");
    sloppi::quick = true;
    Orders::limit = 2;
    size_t longest = 0;
    for (const auto world : {Orders::kOnePc, Orders::kTwoPcs, Orders::kUploads}) {
        Orders o(true, world);
        for (const int step : {Orders::kSend, Orders::kStore, Orders::kAnswer}) o.Do(step, 0);
        for (int i = 0; i < 50; ++i)
            for (const int step : {Orders::kPair, Orders::kBattle, Orders::kBattleEnds, Orders::kPress, Orders::kLater, Orders::kSignAgain})
                if ((i < 25 ? step == Orders::kBattle || step == Orders::kBattleEnds : true) && o.Can(step, 0)) o.Do(step, 0), longest = std::max(longest, o.windows[0].c->queue.size());
    }
    Expect(longest <= size_t(Orders::limit) + 2, std::to_string(longest) + " requests wait in a window"); // one step can add up to three
    Orders::limit = 3;
    std::vector<std::string> sent;
    for (const size_t size : {0, 1, 255, 256, 270, 70000}) sent.push_back(std::string(size, char('a' + sent.size())));
    std::stringstream file;
    for (const std::string &one : sent) HandOver(file, one);
    std::vector<std::string> got;
    for (std::string one; TakeOver(file, one);) got.push_back(one);
    Expect(got == sent, "a long state is cut off when it is handed over");
    sloppi::quick = false;
}

// `most`: how many states to go on from. The whole graph is finite; it takes a long time on many cores, and only Linux uses more than one.
static void EveryOrder(size_t most, size_t check, int only = -1) {
    Fresh("every order of events");
    Stop();
    std::filesystem::create_directories(base / "pc2");
    sloppi::quick = true;
    const auto search = [&](Orders::World world, std::vector<Way> ways, const std::string &from) {
        std::unordered_map<std::string, size_t> seen; // a key, and the first way to it
        std::vector<std::pair<size_t, Way>> twins;    // some of the other ways to a key that was known
        std::mt19937 random(1);
        size_t merged = 0;
        const auto found = [&](Way way, std::string state) {
            const auto known = seen.emplace(std::move(state), ways.size());
            if (known.second) return ways.push_back(std::move(way));
            const size_t place = twins.size() < check ? twins.size() : random() % (merged + 1);
            ++merged;
            if (place < twins.size()) twins[place] = {known.first->second, std::move(way)};
            else if (place < check) twins.push_back({known.first->second, std::move(way)});
        };
        for (const Way &way : std::exchange(ways, {})) {
            Orders o(way[0].step, world);
            for (size_t i = 1; i < way.size(); ++i) {
                Expect(o.Can(way[i].step, way[i].window), "test set-up: " + Told(way));
                if (failures) return;
                o.Do(way[i].step, way[i].window);
            }
            found(way, o.State());
        }
        for (size_t next = 0; next < ways.size() && next < most && !failures;) {
#ifndef _WIN32
            if (only >= 0) { // the states that are known now are shared out, and what they lead to is put together again
                const size_t end = std::min(ways.size(), next + 40000), jobs = std::min<size_t>(48, (end - next + 9) / 10);
                std::vector<pid_t> children;
                for (size_t job = 0; job < jobs; ++job) {
                    children.push_back(fork());
                    if (children.back()) continue;
                    const auto out_name = base / ("job" + std::to_string(job));
                    base /= "own" + std::to_string(job), folder = base / "settings";
                    std::filesystem::create_directories(folder), std::filesystem::create_directories(base / "pc2");
                    std::ofstream out(out_name, std::ios::binary);
                    for (size_t i = next + job; i < end && !failures; i += jobs)
                        Expand(ways[i], world, [&](const Way &way, const std::string &state) { HandOver(out, std::string((const char *)way.data(), way.size() * sizeof(Move))), HandOver(out, state); });
                    out.close();
                    std::_Exit(failures != 0 || !out);
                }
                for (const pid_t child : children) {
                    int status = 1;
                    waitpid(child, &status, 0);
                    Expect(status == 0, "a part of the search failed");
                }
                for (size_t job = 0; job < jobs; ++job) {
                    std::ifstream in(base / ("job" + std::to_string(job)), std::ios::binary);
                    for (std::string moves, state; TakeOver(in, moves);) {
                        Expect(TakeOver(in, state), "a part of the search is cut off");
                        const Move *const first = (const Move *)moves.data();
                        found(Way(first, first + moves.size() / sizeof(Move)), state);
                    }
                }
                next = end;
                std::printf("%zu of %zu\n", next, ways.size());
                continue;
            }
#endif
            const Way way = ways[next++]; // the list grows meanwhile
            Expand(way, world, found);
        }
        // The ways are in the order of their length, so all shorter ones than the next have been followed.
        const auto length = [](const Way &way) { return way.size() - 1 - way[0].window; };
        static const char *const names[] = {"one PC", "two PCs", "uploads"};
        for (const auto &twin : twins) {
            if (failures) break;
            Expect(SameFuture(ways[twin.first], twin.second, world), "one key, two futures: " + Told(ways[twin.first]) + " AND " + Told(twin.second));
        }
        std::printf("%s, at most %d requests, from %s: %zu states (%zu times known already, %zu of those checked), ", names[world], Orders::limit, from.c_str(), seen.size(), merged, twins.size());
        if (failures) std::printf("stopped by a failure\n");
        else if (ways.size() <= most) std::printf("which are all there are; the farthest is %zu steps away\n", length(ways.back()));
        else std::printf("every order of up to %zu steps\n", length(ways[most]));
    };
    // Where only few states can be followed, these are close to the mistakes that the fifth round's version made. The window has heard that replays are
    // off. Then an "on" and an "off" are pressed there, and not sent yet; or the "on" is given up and still on its way, together with the "off"; or a
    // page of the website is open, and the "on" is on its way.
    const auto prepared = [](std::vector<int> steps) {
        Way way{{false, 0}, {Orders::kSend, 0}, {Orders::kStore, 0}, {Orders::kAnswer, 0}, {Orders::kPress, 0}};
        for (const int step : steps) way.push_back({(uint8_t)step, 0});
        way[0].window = (uint8_t)(way.size() - 1);
        return way;
    };
    // And one for the sixth round's: uploads are on, a battle has ended, and the answer to the question before the upload is on its way.
    const auto uploading = [](std::vector<int> steps) {
        Way way{{true, 0}, {Orders::kSend, 0}, {Orders::kStore, 0}, {Orders::kAnswer, 0}, {Orders::kBattle, 0}, {Orders::kBattleEnds, 0}, {Orders::kSend, 0}, {Orders::kStore, 0}};
        for (const int step : steps) way.push_back({(uint8_t)step, 0});
        way[0].window = (uint8_t)(way.size() - 1);
        return way;
    };
    const std::vector<Way> matches = {uploading({}), uploading({Orders::kPageOff, Orders::kStore + 1, Orders::kPageOpen})};
    const std::vector<Way> close = {prepared({Orders::kPress}), prepared({Orders::kSend, Orders::kGiveUp, Orders::kLater, Orders::kSend}), prepared({Orders::kPageOpen, Orders::kSend})};
    for (const auto world : {Orders::kOnePc, Orders::kTwoPcs, Orders::kUploads}) {
        if (failures || (only >= 0 && only != world)) continue;
        search(world, {{{false, 0}}, {{true, 0}}}, "the start");
        if (only < 0 && !failures) search(world, world == Orders::kUploads ? matches : close, "states that were chosen");
    }
    sloppi::quick = false;
}

// ---------------------------------------------------------------------------------------------------------------- everything together
// Two PCs, two accounts, both settings and uploads, in random orders: requests that reach the server late, twice, or after the client has given them up;
// sessions that end by themselves; signing out and in; switches that are pressed long after they were drawn; pages of the website that were opened long
// ago, and are used more than once; restarts and kills. Saving always works here (AnyCopies has the rest). The commands go as the real worker sends them.
struct AnyWay {
    enum What { kLookup, kChange, kUpload, kSignOut };
    struct Wire {
        What what;
        Command cmd;
        std::string token;
        sloppi::Consent::Stamp asked{};
        int hope = 0, status = 0; // 0: the server has not got it yet
        json reply;
    };
    struct Page { // the website's question about one setting
        int who, k;
        uint64_t number;
    };
    struct Match {
        int who = -1, began = 0; // LastWord::now
    };
    struct Counts {
        int uploads = 0, ons = 0, offs = 0, refused = 0, repeated = 0, on_already = 0, outlived = 0;
    };
    std::mt19937 random;
    Counts &counts;
    bool server[2][2];
    LastWord words[2][2] = {{{false}, {false}}, {{false}, {false}}};
    std::map<std::string, int> sessions; // on the server: whose they are
    Copy pcs[2];
    std::optional<Wire> asks[2];      // one request at a time
    std::optional<Command> upload[2]; // it has to ask first
    std::map<uint64_t, int> pressed[2];
    Match match[2]; // the battle that goes on there
    std::vector<Wire> late;
    std::vector<Page> pages;
    std::string story;

    AnyWay(unsigned seed, Counts &all) : random(seed), counts(all) {
        pcs[1].config = base / "pc2" / "sloppi_auth.json";
        for (const Copy &copy : pcs) {
            std::error_code ec;
            for (const auto &file : std::filesystem::directory_iterator(copy.config.parent_path(), ec)) std::filesystem::remove(file.path(), ec);
        }
        sloppi::quick_notes.clear();
        for (int who : {0, 1})
            for (int k : {0, 1}) numbers[who][k] = 5, words[who][k].ServerHas(server[who][k] = words[who][k].on = chance(50));
        for (int pc : {0, 1}) pcs[pc].Start(), SignIn(pc, 0);
    }
    bool chance(unsigned percent) { return random() % 100 < percent; }
    void Tell(int pc, const std::string &what) { story += "  " + (pc < 0 ? std::string("website") : "PC " + std::to_string(pc)) + ": " + what + "\n"; }
    static std::string Setting(int who, int k) { return std::string(kCodes[who]) + (k ? "'s debug logs" : "'s replays"); }

    void SignIn(int pc, int who) {
        const std::string token = Orders::NewToken();
        sessions[token] = who;
        pcs[pc].c->SignedInLocked(kCodes[who], token);
        Tell(pc, std::string("signs in as ") + kCodes[who]);
    }
    void SignOut(int pc) { // as sloppi_client_logout does it
        SloppiClient &c = *pcs[pc].c;
        Command cmd{CmdKind::Logout};
        cmd.token = c.access_token;
        c.SessionOverLocked();
        c.queue.push_back(std::move(cmd));
        Tell(pc, "signs out");
    }
    void Expired(int pc, const std::string &token) {
        if (!token.empty() && pcs[pc].c->access_token == token) pcs[pc].c->SessionOverLocked(), Tell(pc, "its session is over");
    }
    void Press(int pc, int k, bool look) {
        Copy &copy = pcs[pc];
        if (look) copy.Draw(k);
        const auto was = copy.c->drawn[k];
        const bool off = was.says == SloppiClient::kOn || was.says == SloppiClient::kWaiting || was.says == SloppiClient::kChecking;
        const bool counted = copy.c->PressLocked((sloppi::Upload)k);
        Expect(counted || !off, "a refusal does not count");
        if (!counted) return;
        const int who = was.account == kCodes[1];
        if (off) words[who][k].Off(pc), ++counts.offs;
        else pressed[pc][copy.c->consent.Now()[k]] = words[who][k].On(pc), ++counts.ons;
        Tell(pc, "turns " + Setting(who, k) + (off ? " off" : " on") + (look ? "" : ", on an old picture"));
    }
    void Pair(int pc) { // the server has set up a match: the game asks what counts now
        pcs[pc].c->AskSettingsLocked(true);
        Tell(pc, "a match is set up");
    }
    void Battle(int pc) {
        SloppiClient &c = *pcs[pc].c;
        c.MatchBeginsLocked();
        match[pc] = {pcs[pc].Who(), ++LastWord::now};
        Tell(pc, "a battle begins");
    }
    void EndOfMatch(int pc, bool desync) {
        const Match was = std::exchange(match[pc], Match{});
        SloppiClient &c = *pcs[pc].c;
        for (int k : {0, 1}) {
            Command cmd{CmdKind::UploadFile, k ? "logtail" : "replay"};
            cmd.allowed = was.began ? c.MatchAllowsLocked((sloppi::Upload)k) : sloppi::Consent::Permission{};
            cmd.token = c.access_token;
            cmd.u1 = was.began;
            if (!cmd.allowed.permit) continue;
            Expect(pcs[pc].Who() == was.who, "a match of one account is uploaded for another one");
            if (!k || desync) c.queue.push_back(std::move(cmd)), Tell(pc, k ? "wants to upload a debug log" : "wants to upload a replay");
        }
    }

    // The next command of the queue, up to its request.
    void Send(int pc) {
        SloppiClient &c = *pcs[pc].c;
        if (asks[pc] || c.queue.empty()) return;
        Command cmd = std::move(c.queue.front());
        c.queue.pop_front();
        const std::string token = cmd.token.empty() ? c.access_token : cmd.token;
        if (token.empty()) return;
        if (cmd.kind == CmdKind::UploadFile) {
            if (!Allowed(pc, cmd)) return;
            upload[pc] = cmd;
        } else if (cmd.kind == CmdKind::SetPrivacy) {
            if (!c.StillWantedLocked(cmd)) return;
            const int who = cmd.account == kCodes[1], k = cmd.i1;
            const auto press = pressed[pc].find(cmd.decision);
            const int hope = cmd.i2 && press != pressed[pc].end() && words[who][k].hopes.count(press->second) ? press->second : 0;
            Expect(!cmd.i2 || hope || !words[who][k].OffAt(pc), "it sends an \"on\" for " + Setting(who, k) + ", and that is not the player's last word");
            Tell(pc, "sends " + Setting(who, k) + (cmd.i2 ? " on, " + cmd.id.substr(24) : " off"));
            asks[pc] = Wire{kChange, cmd, token, {}, hope};
            return;
        } else if (cmd.kind != CmdKind::RefreshMe && cmd.kind != CmdKind::Logout) return;
        asks[pc] = Wire{cmd.kind == CmdKind::Logout ? kSignOut : kLookup, cmd, token, c.consent.Now()};
        Tell(pc, cmd.kind == CmdKind::Logout ? "tells the server that it has signed out" : "asks what the account allows");
    }
    bool Allowed(int pc, const Command &cmd) {
        return pcs[pc].c->OwnsLocked() && pcs[pc].c->consent.StillAllows(cmd.a == "replay" ? sloppi::kReplays : sloppi::kDebug, cmd.allowed);
    }
    // The server gets it.
    void Arrives(Wire &wire) {
        const auto session = sessions.find(wire.token);
        if (session == sessions.end()) {
            wire.status = 401;
            wire.reply = json{{"detail", "Invalid or expired token."}};
            story += "    refused: no such session\n";
            return;
        }
        const int who = session->second, k = wire.what == kUpload ? wire.cmd.a != "replay" : wire.cmd.i1;
        wire.status = 200;
        if (wire.what == kSignOut) return (void)sessions.erase(session);
        if (wire.what == kUpload) {
            const bool may = words[who][k].MayUpload((int)wire.cmd.u1);
            wire.status = server[who][k] && wire.cmd.allowed.id == Id(numbers[who][k]) ? 200 : 403; // as the real one does it
            story += "    " + Setting(who, k) + ": the upload is " + (wire.status == 200 ? "stored" : "refused") + "\n";
            counts.outlived += server[who][k] && !may; // on now, and not since that match
            if (wire.status == 200) ++counts.uploads, Expect(may && !words[who][k].Off(), "an upload of " + Setting(who, k) + " is stored, and the player did not allow it from the beginning of that match until now");
        }
        if (wire.what == kChange) {
            Expect(wire.cmd.account == kCodes[who], "a choice of one account goes to another one");
            const bool was = server[who][k];
            wire.status = Store(wire.cmd, server[who]);
            words[who][k].Stored(wire.hope, wire.cmd.i2, wire.status == 200);
            words[who][k].ServerHas(server[who][k]);
            counts.refused += wire.status == 409, counts.on_already += wire.cmd.i2 && was && wire.status == 200;
            story += "    " + Setting(who, k) + (wire.cmd.i2 ? " on" : " off") + ": " + std::to_string(wire.status) + ", number " + std::to_string(numbers[who][k]) + "\n";
        }
        wire.reply = AccountOf(who, server[who]);
    }
    // The client hears the answer, or gives up.
    void Hears(int pc, bool answer) {
        const Wire wire = *std::exchange(asks[pc], std::nullopt);
        SloppiClient &c = *pcs[pc].c;
        if (!wire.status) late.push_back(wire);
        const int status = answer ? wire.status : 0;
        Tell(pc, status ? "hears " + std::to_string(status) : "gives up");
        if (wire.what == kChange) {
            const int who = wire.cmd.account == kCodes[1], k = wire.cmd.i1;
            const bool waited = wire.cmd.i2 && c.consent.Waiting((sloppi::Upload)k) && c.consent.Now()[k] == wire.cmd.decision;
            c.PrivacyAnswerLocked(wire.cmd, status, status ? wire.reply : json());
            if (waited && status != 200 && status != 409) words[who][k].Off(pc); // the switch says OFF, and that is what the player knows
            if (status == 401) Expired(pc, wire.token);
        } else if (wire.what == kLookup) { // AskAccount
            bool clear = false;
            if (status == 401) Expired(pc, wire.token);
            else if (c.access_token == wire.token) {
                clear = status == 200 && wire.reply["friend_code"] == c.consent.Account();
                if (clear) c.ServerSaysLocked(wire.reply, wire.asked), c.SaveConfigLocked();
                else if (c.own.Held() && !c.settings_known) c.RepeatRefusalsLaterLocked();
            }
            const auto cmd = std::exchange(upload[pc], std::nullopt);
            if (cmd && clear && Allowed(pc, *cmd)) { // nothing here may look at the server's own state: this answer can be out of date
                const int who = c.consent.Account() == kCodes[1], k = cmd->a != "replay";
                Expect(!words[who][k].OffAt(pc), "it uploads " + Setting(who, k) + " after the player said \"off\" there");
                Tell(pc, "uploads " + cmd->a);
                asks[pc] = Wire{kUpload, *cmd, cmd->token};
            }
        } else if (wire.what == kUpload && status == 403 && Allowed(pc, wire.cmd)) c.queue.push_back(Command{CmdKind::RefreshMe}); // as the worker does it
    }
    void Late() {
        if (late.empty()) return;
        const size_t i = random() % late.size();
        Wire wire = late[i];
        if (chance(25)) ++counts.repeated; // and it will come once more
        else late.erase(late.begin() + i);
        story += "  late:\n";
        Arrives(wire);
    }
    void Website() {
        if (chance(30)) { // "Off" on My account, however old that page is
            const Page anywhere{int(random() % 2), int(random() % 2), 0};
            words[anywhere.who][anywhere.k].Off(-1);
            return Click(anywhere, false, 0);
        }
        if (pages.empty() || chance(40)) {
            const int who = random() % 2, k = random() % 2;
            return pages.push_back({who, k, numbers[who][k]});
        }
        const size_t i = random() % pages.size();
        const Page page = pages[i];
        if (chance(50)) pages.erase(pages.begin() + i); // or it is used again: Back, loaded again, sent twice, a second click
        Click(page, true, words[page.who][page.k].On(-1));
    }
    // Off and on again on the website, and both arrive at once. The game knows nothing of it.
    void Renew(int who, int k) {
        for (const bool on : {false, true}) {
            const Page page{who, k, numbers[who][k]};
            Click(page, on, on ? words[who][k].On(-1) : (words[who][k].Off(-1), 0));
            Wire wire = late.back();
            late.pop_back();
            Arrives(wire);
        }
    }
    void Click(const Page &page, bool on, int hope) {
        const int k = page.k;
        Command cmd{CmdKind::SetPrivacy};
        cmd.i1 = k, cmd.i2 = on, cmd.account = kCodes[page.who], cmd.id = Id(page.number);
        const std::string token = std::string("website-") + kCodes[page.who];
        sessions[token] = page.who;
        late.push_back(Wire{kChange, cmd, token, {}, hope});
        Tell(-1, Setting(page.who, k) + (on ? " on, " + cmd.id.substr(24) : " off"));
    }
    void Restart(int pc, bool kill) {
        if (asks[pc] && !asks[pc]->status) late.push_back(*asks[pc]);
        asks[pc].reset(), upload[pc].reset(), pressed[pc].clear(), match[pc] = {};
        kill ? pcs[pc].Kill() : pcs[pc].Close();
        pcs[pc].Start();
        Tell(pc, kill ? "is killed, and starts again" : "closes, and starts again");
    }
    void Check() {
        for (int who : {0, 1})
            for (int k : {0, 1}) Expect(!words[who][k].Off() || !server[who][k], "the server has " + Setting(who, k) + " on after the player's last word, an \"off\", was stored");
        for (int pc : {0, 1})
            for (int k : {0, 1})
                if (pcs[pc].Who() >= 0) Expect(!pcs[pc].c->consent.On((sloppi::Upload)k) || !words[pcs[pc].Who()][k].OffAt(pc), "PC " + std::to_string(pc) + " says ON after the player said \"off\" there");
    }
    void Work(int pc, int steps = 200) { // without any trouble
        for (; steps && (asks[pc] || !pcs[pc].c->queue.empty()) && !failures; --steps) {
            if (!asks[pc]) Send(pc);
            if (asks[pc] && !asks[pc]->status) Arrives(*asks[pc]);
            if (asks[pc]) Hears(pc, true);
            Check();
        }
    }
    void Step() {
        const int pc = random() % 2;
        SloppiClient &c = *pcs[pc].c;
        if (c.queue.size() > 8) return Work(pc, 4);
        switch (random() % 20) {
        case 0:
        case 1: return Press(pc, random() % 2, chance(70));
        case 2: return pcs[pc].Draw(0), pcs[pc].Draw(1);
        case 3: return Work(pc, 1 + random() % 6);
        case 4:
        case 5: return Send(pc);
        case 6:
        case 7:
            if (!asks[pc] || asks[pc]->status) return;
            if (chance(10)) late.push_back(*asks[pc]), ++counts.repeated; // something in between sends it twice
            return Arrives(*asks[pc]);
        case 8:
        case 9: return asks[pc] ? Hears(pc, asks[pc]->status && chance(80)) : void();
        case 10: return Website();
        case 11: return Late();
        case 12: return !c.access_token.empty() && chance(70) ? SignOut(pc) : SignIn(pc, random() % 2);
        case 13: return chance(30) ? Restart(pc, chance(50)) : chance(20) ? (void)sessions.erase(c.access_token) : void();
        case 14: return match[pc].began ? EndOfMatch(pc, chance(60)) : chance(40) ? Pair(pc) : Battle(pc);
        case 15:
        case 16:
        case 17:
        case 18: // often in a window that knows what the account allows, and with something that comes in between
            if (chance(70)) Work(pc);
            Battle(pc);
            for (int n = chance(50) ? random() % 4 : 0; n; --n) chance(50) ? Website() : Late();
            EndOfMatch(pc, chance(60));
            if (const int who = pcs[pc].Who(); chance(30) && who >= 0) { // up to somewhere in the middle of an upload
                for (int n = random() % 4; n; --n) {
                    if (!asks[pc]) Send(pc);
                    else if (!asks[pc]->status) Arrives(*asks[pc]);
                    else Hears(pc, true);
                }
                Renew(who, random() % 2);
            }
            return chance(60) ? Work(pc, 1 + random() % 6) : void();
        default:
            if (c.privacy_retry_ms) c.RepeatRefusalsLocked(), c.AskSettingsLocked();
        }
    }
    // Everything arrives, and both accounts sign in on both PCs.
    void Rest() {
        story += "  at rest:\n";
        for (int i = 0; i < 8 && !failures; ++i) {
            for (; !late.empty() && !failures; late.erase(late.begin())) Arrives(late[0]), Check(); // also what a restart leaves behind
            const int pc = i / 2 % 2, who = i % 2;
            Restart(pc, false), Work(pc);
            if (pcs[pc].Who() != who) SignIn(pc, who);
            Work(pc);
        }
        for (int who : {0, 1})
            for (int k : {0, 1}) Expect(words[who][k].on || !server[who][k], "the server still has " + Setting(who, k) + " on, and the player's last word was \"off\"");
        const int pc = random() % 2, who = random() % 2, k = random() % 2;
        SignIn(pc, who), Work(pc);
        for (const bool on : {true, false, true}) {
            if (pcs[pc].Is(k) == on) continue;
            Press(pc, k, true), Work(pc);
            Expect(server[who][k] == on && pcs[pc].Is(k) == on, on ? "a clear \"on\" does not count" : "a clear \"off\" does not count");
        }
        const int before = counts.uploads; // and a match under this permission is uploaded
        for (int other : {0, 1})
            if (other != k && pcs[pc].Is(other)) Press(pc, other, true), Work(pc);
        Battle(pc), EndOfMatch(pc, true), Work(pc);
        Expect(counts.uploads == before + 1, "a new match under a clear permission is not uploaded");
    }
};
static void EveryWay(unsigned games, unsigned first = 1) {
    Fresh("any way");
    Stop();
    std::filesystem::create_directories(base / "pc2");
    sloppi::quick = true;
    AnyWay::Counts n;
    for (unsigned seed = first; seed < first + games && !failures; ++seed) {
        test = "any way, seed " + std::to_string(seed);
        AnyWay way(seed, n);
        for (unsigned i = 0; i < 30 + seed % 90 && !failures; ++i) way.Step(), way.Check();
        if (!failures) way.Rest();
        if (failures) std::printf("%s", way.story.c_str());
    }
    sloppi::quick = false;
    if (!failures && games >= 100) // or it is no test
        Expect(n.uploads > int(games) / 10 && n.ons > int(games) && n.offs > int(games) && n.refused > int(games) / 5 && n.repeated > int(games) / 10 && n.on_already > int(games) / 50 && n.outlived > int(games) / 20, "too little happened");
    std::printf("%u games: %d times on, %d off, %d refused by the server, %d on already, %d requests sent twice, %d uploads, %d from before the permission\n", games, n.ons, n.offs, n.refused, n.on_already, n.repeated, n.uploads, n.outlived);
}

// ---------------------------------------------------------------------------------------------------------------- the end of a session
// A session that was signed out does not come back at the next start: not after others have signed in and out, not if the server never heard
// of it, and not if the settings file could not be written. The review of 24 December 2026, fourth round, finding 4.
static void EndedSessions() {
    const bool on[2] = {true, true};
    Copy copy;
    for (int bits = 0; bits < 16; ++bits) {
        const bool file = bits & 1, registry = bits & 2, killed = bits & 4, back_in = bits & 8;
        const std::string name = "a session that has ended, case " + std::to_string(bits);
        Fresh(name.c_str());
        Stop();
        copy.Start();
        copy.SignIn(0, on);
        copy.Close();
        copy.Start(); // the file has ALPHA#1's session
        Expect(copy.Who() == 0, "test set-up");
        const bool told = !file && !registry;
        {
            std::unique_ptr<NoSaving> unsaved(file ? nullptr : new NoSaving);
            Registry(registry);
            copy.c->SessionOverLocked();
            copy.SignIn(1, on);
            copy.c->SessionOverLocked();
            copy.SignIn(1, on);
            copy.c->SessionOverLocked();
            if (told) Expect(copy.Says("You are signed out, but this PC can't save that. Trying again."), "the player is not told");
            if (back_in) copy.SignIn(0, on); // a new session of the first player
            killed ? copy.Kill() : copy.Close();
        }
        Registry(true);
        copy.Start();
        Expect(copy.Who() == (told || (file && back_in) ? 0 : -1), "wrong account at the next start: " + Saved() + " " + Note());
        if (!told && !file) Expect(json::parse(Saved())["sign_in"] == "" && Note().empty() && SignedOutMark().empty(), "it stays in the file: " + Saved());
        copy.SignIn(0, on); // whoever signs in again stays signed in
        copy.Close();
        copy.Start();
        Expect(copy.Who() == 0, "a new session is lost");
        copy.Close();
    }

    // The order of the review: both windows have ALPHA#1's session, and the second one ends it, then has another player's, and ends that too.
    // The first window closes, before or after the second one, and the settings file still has ALPHA#1's sign-in.
    for (int bits = 0; bits < 24; ++bits) {
        const bool server_hears = bits & 1, others = bits & 2, killed = bits & 4, still_open = bits / 8 == 1, closes_first = bits / 8 == 2;
        const std::string name = "a session that was signed out in a second window, case " + std::to_string(bits);
        Fresh(name.c_str());
        Stop();
        copy.Start();
        copy.SignIn(0, on);
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        const std::string file = Saved(), token = Client().access_token;
        const auto sign_out = [&](const char *whose) {
            sloppi_client_logout();
            const auto call = Next("POST", "/v1/auth/logout");
            Expect(call->token == whose, "the server is told about another session");
            Answer(call, server_hears ? 200 : 0);
            Quiet();
        };
        sign_out(token.c_str());
        for (int i = 0; others && i < 3; ++i) { // the last one is ALPHA#1 again, in a new session
            LogIn(i < 2 ? "BRAVO#2" : "ALPHA#1");
            Answer(Next("POST", "/v1/auth/login"), 200, Session(i < 2 ? "BRAVO#2" : "ALPHA#1", kTokenB, true, true));
            Quiet();
            sign_out(kTokenB);
        }
        if (closes_first) {
            killed ? copy.Kill() : copy.Close();
            sloppi_client_set_region(1); // the fourth round's client took over here, and saved
        }
        Stop();
        Expect(Saved() == file && Note().empty(), "the second window saves");
        if (still_open) { // started again while the first window is still there
            Start();
            Quiet();
            Expect(!sloppi_client_is_signed_in(), "a session came back in the second window");
            Stop();
            Expect(copy.Owner() && copy.Who() == 0, "the first window lost its session");
        }
        if (!closes_first) killed ? copy.Kill() : copy.Close();
        for (int start = 0; start < 2; ++start) {
            Start();
            Quiet(); // it asks nothing with the ended session
            Expect(!sloppi_client_is_signed_in(), "a session came back");
            Stop();
            Expect(json::parse(Saved())["sign_in"] == "" && !OnDisk(token.c_str()), "it stays in the file");
        }
        Expect(SignedOutMark().empty(), "the mark stays");
        copy.Start(); // and whoever signs in again stays signed in
        copy.SignIn(0, on);
        copy.Close();
        copy.Start();
        Expect(copy.Who() == 0, "a new session is lost");
        copy.Close();
    }

    Fresh("a second window ends a session, and the first one has a newer one of the same player");
    Stop();
    Copy second;
    copy.Start();
    copy.SignIn(0, on);
    second.Start();
    copy.c->SessionOverLocked();
    copy.SignIn(0, on);
    second.c->SessionOverLocked();
    second.Close();
    copy.Close();
    copy.Start();
    Expect(copy.Who() == 0, "the newer session is lost");
    second.Start(); // now the same with the newer one, but the first window signs in once more after that
    second.c->SessionOverLocked();
    copy.SignIn(0, on);
    copy.Close();
    second.Close();
    copy.Start();
    Expect(copy.Who() == 0, "the newest session is lost");

    test = "a second window ends a session, and that can't be kept";
    second.Start();
    Registry(false);
    Expect(!second.c->SessionOverLocked(), "it takes that for kept");
    second.Close();
    second.Start();
    Expect(second.Who() < 0, "nobody can say whether the session has ended, and it came back");
    second.Close();
    Registry(true);
    const std::string kept_file = Saved();
    copy.Close();
    copy.Start();
    Expect(copy.Who() == 0, "a session is lost that nobody has ended for good");
    copy.Close();
    Registry(false);
    copy.Start();
    Expect(copy.Who() < 0 && !copy.c->unopened.empty(), "test set-up");
    Registry(true);
    copy.c->SessionOverLocked(); // signed out while it could not be opened
    copy.Close();
    copy.Start();
    Expect(copy.Who() < 0 && json::parse(Saved())["sign_in"] == "" && Saved() != kept_file, "a session came back that had not been opened");
    copy.Close();

    Fresh("a session that has ended in the first window, and a second window that starts");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    {
        NoSaving now;
        copy.c->SessionOverLocked(); // it stays in the file for now
        Start();
        Quiet(); // it asks nothing with that session
        Expect(!sloppi_client_is_signed_in(), "a session came back in the second window");
        Stop();
        copy.Kill();
    }

    for (const bool other : {false, true}) { // the second window ends the file's session, or another player's
        Fresh("an older version's sign-in that is sealed only after a second window has signed out");
        Stop();
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"region", "au"}}.dump(2);
        {
            NoSaving now;
            copy.Start();
            second.Start();
            Expect(copy.Who() == 0 && second.Who() == 0, "test set-up");
            if (other) second.SignIn(1, on);
            second.c->SessionOverLocked();
            second.Close();
        }
        copy.c->SaveConfigLocked();
        Expect(copy.Who() == 0 && json::parse(Saved()).contains("sign_in") && !OnDisk(kTokenA), "test set-up");
        copy.Close();
        copy.Start();
        Expect(copy.Who() == (other ? 0 : -1), other ? "a session is lost that nobody has ended" : "a session came back");
        copy.Close();
    }

    for (const bool plain : {false, true}) { // an older version of the game can have written the newer sign-in
        Fresh("a window with an older session signs out after one with the session that is in the file");
        Stop();
        Copy third;
        copy.Start();
        copy.SignIn(0, on);
        second.Start();
        copy.c->SessionOverLocked();
        copy.SignIn(1, on);
        if (plain) std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "BRAVO#2"}, {"access_token", kTokenB}, {"region", "au"}}.dump(2);
        third.Start();
        Expect(second.Who() == 0 && third.Who() == 1, "test set-up");
        third.c->SessionOverLocked();
        second.c->SessionOverLocked(); // ALPHA#1's old session is not in the file any more
        third.Close();
        second.Close();
        copy.Kill();
        copy.Start();
        Expect(copy.Who() < 0, "a session came back");
        copy.Close();
    }

    Fresh("an owner that ends a session which was never in the file");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    {
        NoSaving now;
        copy.c->SessionOverLocked();
        const std::string mark = SignedOutMark();
        copy.SignIn(1, on);
        Expect(!mark.empty() && copy.c->MarkEndedLocked(copy.c->access_token) && SignedOutMark() == mark, "the mark for the session in the file is lost");
        copy.Kill();
    }

    // An older version of the game knows no owner, and puts its own sign-in into the file while two windows are open.
    for (const bool ours : {true, false}) {
        Fresh("signing out while an older version of the game writes the settings");
        Stop();
        copy.Start();
        copy.SignIn(0, on);
        second.Start();
        std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "BRAVO#2"}, {"access_token", kTokenB}, {"region", "au"}}.dump(2);
        if (ours) {
            second.c->SessionOverLocked(); // ALPHA#1's session, which the first window still has and saves again
            copy.c->region = "us";
            copy.c->SaveConfigLocked();
            copy.Close();
        } else {
            second.Close();
            second.Start();
            Expect(second.Who() == 1, "test set-up");
            second.c->SessionOverLocked(); // BRAVO#2's, and then the first window can't replace the file
            NoSaving now;
            copy.c->SessionOverLocked();
            copy.SignIn(0, on);
            copy.Kill();
        }
        second.Close();
        copy.Start();
        Expect(copy.Who() < 0, "a session came back");
        copy.Close();
    }

    Fresh("a session that was signed out in a second window, and then Windows can't open it once");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    second.Start();
    second.c->SessionOverLocked();
    second.Close();
    copy.Close();
    sloppi::opening_fails = true;
    copy.Start();
    Expect(copy.Who() < 0 && !copy.c->unopened.empty(), "test set-up");
    copy.c->region = "us";
    copy.c->SaveConfigLocked(); // the sign-in stays in the file, still closed
    copy.Close();
    sloppi::opening_fails = false;
    Expect(json::parse(Saved())["region"] == "us" && json::parse(Saved())["sign_in"] != "" && !SignedOutMark().empty(), "the mark is lost, or the sign-in");
    copy.Start();
    Expect(copy.Who() < 0 && json::parse(Saved())["sign_in"] == "" && SignedOutMark().empty(), "a session came back");
    copy.Close();

    Fresh("a new sign-in while a saved one can't be opened, and nothing can be saved");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    copy.Close();
    Registry(false);
    copy.Start();
    Registry(true);
    {
        NoSaving now;
        copy.c->file_token.clear(); // as when Windows can't open it
        copy.c->file_closed = true;
        copy.SignIn(1, on);
        Expect(copy.Says("This PC can't save your new sign-in. Trying again."), "the player is not told, or something wrong");
        copy.c->SessionOverLocked();
        Expect(copy.Says("You are signed out, but this PC can't save that. Trying again."), "the player is not told");
        copy.Kill();
    }

    Fresh("a new sign-in in the place of another one, which can't be saved");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    {
        NoSaving now;
        copy.SignIn(1, on);
        copy.Kill();
    }
    copy.Start();
    Expect(copy.Who() < 0, "an older session came back");
    copy.Close();

    Fresh("an older version's sign-in, and nobody can say whether it has ended");
    Stop();
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"region", "au"}}.dump(2);
    Registry(false);
    copy.Start();
    Expect(copy.Who() < 0 && Saved().find(kTokenA) != std::string::npos, "it is used, or lost");
    copy.Close();
    Registry(true);
    copy.Start();
    Expect(copy.Who() == 0 && !OnDisk(kTokenA), "it is lost");
    copy.Close();

    Fresh("a second window that can't keep that the player has signed out");
    Stop();
    copy.Start();
    copy.SignIn(0, on);
    Start();
    Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
    Registry(false);
    sloppi_client_logout();
    const auto drop = Next("POST", "/v1/auth/logout");
    Expect(Status() == kEndNotKept, "the player is told only once the server has answered: " + Status());
    Answer(drop, 0);
    Quiet();
    Expect(Status() == kEndNotKept, "the player is not told: " + Status());
    Client().status_text = "Sign in failed (check code/password).";
    Expect(Status() == Client().status_text, "it hides the news: " + Status());
    Registry(true);
    Stop();
    copy.Close();

    Fresh("signing out while the server can't be reached");
    SignInAs("ALPHA#1", kTokenA, true, true);
    for (int i = 0; i < 2; ++i) {
        sloppi_client_logout();
        Answer(Next("POST", "/v1/auth/logout"), 0);
        Quiet();
        if (i == 0) SignInAs("BRAVO#2", kTokenB, true, true);
    }
    Stop();
    Start();
    Quiet(); // nobody is signed in, so it asks nothing
    Expect(!sloppi_client_is_signed_in() && !OnDisk(kTokenA) && !OnDisk(kTokenB), "a session came back");
    Stop();

    const std::string old = json{{"friend_code", "ALPHA#1"}, {"access_token", kTokenA}, {"region", "au"}}.dump(2);
    Fresh("signing out of an older version's session that can't be replaced yet");
    Stop();
    std::ofstream(folder / "sloppi_auth.json", std::ios::binary) << old;
    {
        NoSaving now;
        Start();
        Answer(Next("GET", "/v1/me"), 200, User("ALPHA#1", true, true));
        sloppi_client_logout();
        Answer(Next("POST", "/v1/auth/logout"), 0);
        Stop();
        Expect(Saved() == old && SignedOutMark().size() == 16 && std::string(kTokenA).find(SignedOutMark()) == std::string::npos, "test set-up");
    }
    Start();
    Quiet();
    Expect(!sloppi_client_is_signed_in() && !OnDisk(kTokenA) && SignedOutMark().empty(), "a session came back");
    Stop();
}

// ---------------------------------------------------------------------------------------------------------------- real processes
// This program starts itself again: `child ROLE` plays a copy of the game in the parent's folders.
static int Child(const std::string &role) {
    test = role;
    const bool on[2] = {true, true};
    Copy copy;
    if (role == "owner") { // it turns replays off, can't save that, and waits to be killed
        copy.Start();
        copy.SignIn(0, on);
        NoSaving now;
        copy.Press(kReplay);
        copy.Unheard();
        std::ofstream(base / "owner") << (copy.Owner() && copy.Is(kReplay) == 0 ? "ready" : "failed");
        std::this_thread::sleep_for(std::chrono::seconds(60));
        return 1;
    }
    if (role == "second") { // the settings under another spelling of their name
#ifdef _WIN32
        copy.config = (folder / ".." / "SETTINGS" / "Sloppi_Auth.JSON").wstring();
#else
        copy.config = folder / ".." / "settings" / "." / "sloppi_auth.json";
#endif
        copy.Start();
        copy.SignIn(1, on);
        copy.Press(kReplay);
        copy.c->SaveConfigLocked();
        Expect(!copy.Owner() && copy.Says(kOpenTwice) && copy.Is(kReplay) == 0 && copy.Is(kLog) == 0, "two owners");
        std::ofstream(base / "second") << (failures ? "failed" : "ready");
        return failures;
    }
    // "before-note", "after-note", "in-file", "after-answer": this process dies at that moment of turning replays off.
    copy.Start();
    copy.SignIn(0, on);
    std::ofstream(base / role) << "ready";
    const auto die = [] {
#ifdef _WIN32
        TerminateProcess(GetCurrentProcess(), 7);
#else
        kill(getpid(), SIGKILL);
#endif
    };
    if (role == "before-note") sloppi::before_noting = die;
    if (role == "after-note") sloppi::after_noting = die;
#ifdef _WIN32
    if (role == "in-file" || role == "signing-out") while_writing = die;
    if (role == "signing-out") copy.c->SessionOverLocked();
#endif
    copy.Press(kReplay);
    if (role == "after-answer") sloppi::before_noting = die; // the note goes once the server has confirmed it, after the file
    bool server[2] = {true, true};
    copy.Serve(server);
    return 1; // it did not die
}

struct Process {
#ifdef _WIN32
    PROCESS_INFORMATION info{};
    explicit Process(const char *role) {
        wchar_t self[1024];
        GetModuleFileNameW(nullptr, self, 1024);
        std::wstring line = L"\"" + std::wstring(self) + L"\" child " + std::filesystem::path(role).wstring() + L" \"" + base.wstring() + L"\"";
        STARTUPINFOW start{sizeof(start)};
        Expect(CreateProcessW(self, line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &start, &info), "test set-up: no process");
    }
    void Kill() { TerminateProcess(info.hProcess, 1); }
    int Wait() {
        DWORD code = 1;
        if (WaitForSingleObject(info.hProcess, 20000) != WAIT_OBJECT_0) Kill();
        WaitForSingleObject(info.hProcess, 5000);
        GetExitCodeProcess(info.hProcess, &code);
        return (int)code;
    }
    ~Process() { Kill(), CloseHandle(info.hThread), CloseHandle(info.hProcess); }
#else
    pid_t pid;
    explicit Process(const char *role) : pid(fork()) {
        if (pid == 0) execl("/proc/self/exe", "test", "child", role, base.c_str(), (char *)nullptr), _exit(1);
    }
    void Kill() { kill(pid, SIGKILL); }
    int Wait() {
        int status = 1;
        waitpid(pid, &status, 0);
        return WIFSIGNALED(status) ? 7 : WEXITSTATUS(status);
    }
#endif
};

static void RealProcesses() {
    Fresh("real processes");
    Stop();
    const auto said = [](const char *role) {
        for (int i = 0; i < 1000; ++i) {
            std::string word;
            std::ifstream(base / role) >> word;
            if (word == "ready" || word == "failed") return word;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return std::string("nothing");
    };
    bool server[2] = {true, true};
    Copy copy, next;
    {
        Process first("owner");
        Expect(said("owner") == "ready", "the first process says " + said("owner"));
        copy.Start();
        Expect(!copy.Owner() && copy.Says(kOpenTwice), "two owners");
        const std::string before = Saved();
#ifdef _WIN32 // elsewhere the note is not shared between processes
        Expect(Note().find("ALPHA#1") != std::string::npos, "the first process has not noted it");
#endif
        {
            Process second("second");
            Expect(said("second") == "ready" && second.Wait() == 0, "the second process owns the settings");
        }
        Expect(Saved() == before, "the second process saves");
        first.Kill();
        first.Wait();
    }
    std::filesystem::remove_all(folder / "sloppi_auth.json.new"); // what kept the first one from saving
    copy.c->SaveConfigLocked();
    Expect(!copy.Owner() && !copy.Press(kReplay) && copy.Is(kReplay) == 0, "the second copy took over");
    next.Start();
    Expect(next.Owner(), "the killed process still owns the settings");
#ifdef _WIN32
    next.Serve(server);
    Expect(!server[kReplay] && server[kLog] && next.Is(kReplay) == 0 && next.Is(kLog) == 1, "the killed process's refusal is lost");
#endif
    next.Close();
    copy.Close();

#ifdef _WIN32
    Fresh("a process that dies while the player signs out");
    Stop();
    std::filesystem::remove(base / "signing-out");
    {
        Process dying("signing-out"); // the server has not heard it either
        Expect(said("signing-out") == "ready" && dying.Wait() == 7, "it did not die");
    }
    next.Start();
    Expect(next.Owner() && next.Who() < 0 && json::parse(Saved())["sign_in"] == "", "the session came back");
    next.Close();
#endif

    // A process that dies while the player turns replays off. Only before the first step is done nothing has happened yet.
    for (const bool blocked : {false, true}) // and the settings file can't be written
        for (const char *const when : {"before-note", "after-note", "in-file", "after-answer"}) {
            if (blocked && !std::strstr(when, "-note")) continue;
#ifndef _WIN32
            if (!std::strcmp(when, "in-file")) continue;
#endif
            const std::string name = std::string("a process that dies while a switch is pressed, ") + when + (blocked ? ", blocked" : "");
            Fresh(name.c_str());
            Stop();
            std::filesystem::remove(base / when);
            std::unique_ptr<NoSaving> unsaved;
            if (blocked) {
                next.Start();
                next.SignIn(0, {true, true});
                next.Close();
                unsaved.reset(new NoSaving);
            }
            Process dying(when);
            Expect(said(when) == "ready" && dying.Wait() == 7, "it did not die");
            unsaved.reset();
#ifndef _WIN32
            continue; // the note is not shared between processes
#endif
            bool mine[2] = {true, true};
            next.Start();
            Expect(next.Owner(), "the dead process still owns the settings");
            if (next.Who() < 0) next.SignIn(0, mine);
            next.Serve(mine);
            const bool done = std::strcmp(when, "before-note") != 0;
            Expect(mine[kReplay] == !done && mine[kLog] && next.Is(kReplay) == !done, "wrong setting at the next start");
            next.Close();
        }
}

// Two copies of the game and two accounts, in random orders: opened, closed and killed at any moment, also in the middle of a save, with
// settings that can often not be saved, a server that often does not hear or whose answer is lost, and switches that are pressed long after
// they were drawn.
static void AnyCopies(unsigned games) {
    int kills = 0, inside = 0, told = 0, seconds = 0, refusals = 0, old_pictures = 0, late = 0, after_all = 0, refused = 0;
    for (unsigned seed = 1; seed <= games; ++seed) {
        const std::string name = "any copies, seed " + std::to_string(seed);
        Fresh(name.c_str());
        Stop();
        std::mt19937 random(seed);
        const auto chance = [&](unsigned percent) { return random() % 100 < percent; };
        bool server[2][2] = {{true, true}, {true, true}};
        LastWord words[2][2] = {{{true}, {true}}, {{true}, {true}}};
        std::map<uint64_t, int> pressed_on[2]; // the "on" of each decision in this copy
        bool registry = true, nothing_works = false;
        Copy copies[2];
        std::unique_ptr<NoSaving> unsaved;
        const auto kept = [&](int who, int k) { // on this PC, whichever copies are open, and whether or not the registry works just now
            Registry(true);
            const std::string places[2] = {Saved(), Note()};
            Registry(registry);
            for (const std::string &text : places) {
                const json j = json::parse(text, nullptr, false);
                if (j.is_object() && j.contains("uploads_refused") && j["uploads_refused"].contains(kCodes[who]) &&
                    j["uploads_refused"][kCodes[who]][k ? "debug" : "replays"]) return true;
            }
            return false;
        };
        // One request at a time is on its way from each copy, as with the real worker. The server can store it long after it was sent, also when the
        // client has given it up, and its answer can come long after that.
        struct Asked {
            Command cmd;
            sloppi::Consent::Stamp at;
            std::string token;
            int who, status = 0;
            json says;
            int hope = 0;
        };
        std::optional<Asked> asked[2];
        std::vector<Asked> adrift; // nobody waits for the answer any more
        const auto on_its_way = [&](int who, int k) { // an "on" that the server can still get
            const auto is = [&](const Asked &a) { return !a.status && a.cmd.kind == CmdKind::SetPrivacy && a.cmd.i2 && a.cmd.i1 == k && a.who == who && a.cmd.id == Id(numbers[who][k]); };
            return std::any_of(adrift.begin(), adrift.end(), is) || (asked[0] && is(*asked[0])) || (asked[1] && is(*asked[1]));
        };
        const auto refuses = [](const Copy &copy, int who, int k) {
            const auto saved = copy.c->consent.Saved();
            return saved.count(kCodes[who]) && saved.at(kCodes[who])[k];
        };
        // A copy ends. What it knew and nothing else does may be lost only if the player was told, or if the press was not over yet.
        const auto ends = [&](Copy &copy, bool said, const std::function<void()> &end, int pressed_who = -1, int pressed = -1) {
            const auto knew = copy.Owner() ? copy.c->consent.Saved() : decltype(copy.c->consent.Saved()){};
            end();
            for (int who : {0, 1})
                for (int k : {0, 1})
                    if (knew.count(kCodes[who]) && knew.at(kCodes[who])[k] && !kept(who, k) && (server[who][k] || on_its_way(who, k)) && !words[who][k].on) {
                        Expect(said || (who == pressed_who && k == pressed), "a refusal is lost, and the player was not told");
                        told += said;
                        words[who][k].on = true; // what is lost for good, and the player knows, does not count any more
                    }
        };
        const auto reaches = [&](Asked &a) {
            a.status = a.cmd.kind == CmdKind::SetPrivacy ? Store(a.cmd, server[a.who]) : 200;
            if (a.cmd.kind == CmdKind::SetPrivacy) words[a.who][a.cmd.i1].Stored(a.hope, a.cmd.i2, a.status == 200);
            a.says = AccountOf(a.who, server[a.who]);
        };
        const auto adrift_reaches = [&] {
            const size_t n = random() % adrift.size();
            reaches(adrift[n]);
            adrift.erase(adrift.begin() + n);
            ++after_all;
        };
        const auto answer = [&](int i, bool all) {
            Copy &copy = copies[i];
            if (!copy.Open()) return;
            while (asked[i] || !copy.c->queue.empty()) {
                if (!asked[i]) {
                    Command cmd = std::move(copy.c->queue.front());
                    copy.c->queue.pop_front();
                    if (cmd.kind != CmdKind::RefreshMe && cmd.kind != CmdKind::SetPrivacy) continue;
                    if (cmd.kind == CmdKind::RefreshMe && copy.Who() < 0) continue;
                    const int who = cmd.kind == CmdKind::RefreshMe ? copy.Who() : cmd.account == kCodes[1];
                    int hope = 0;
                    if (cmd.kind == CmdKind::SetPrivacy) {
                        if (!copy.c->StillWantedLocked(cmd)) continue;
                        const LastWord &word = words[who][cmd.i1];
                        if (const auto press = pressed_on[i].find(cmd.decision); cmd.i2 && press != pressed_on[i].end() && word.hopes.count(press->second)) hope = press->second;
                        Expect(copy.Owner(), "a second copy sends a choice");
                        Expect(cmd.i2 || !word.on, std::string("turned off for ") + kCodes[who] + ", who did not ask for it");
                        Expect(!cmd.i2 || hope, std::string("turned on for ") + kCodes[who] + ", who does not want it any more");
                    }
                    asked[i] = Asked{cmd, copy.c->consent.Now(), copy.c->access_token, who, 0, json(), hope};
                }
                if (!asked[i]->status && (all || chance(50))) reaches(*asked[i]);
                if (!all && chance(50)) return; // the player does something first
                Asked a = *std::exchange(asked[i], std::nullopt);
                late += !all;
                const bool heard = a.status && (all || chance(75)), same = copy.c->access_token == a.token;
                if (a.cmd.kind == CmdKind::RefreshMe) {
                    if (heard && same) copy.c->ServerSaysLocked(a.says, a.at), copy.c->SaveConfigLocked();
                    continue;
                }
                if (!a.status) adrift.push_back(a);
                const int k = a.cmd.i1;
                refused += heard && a.status == 409;
                copy.c->PrivacyAnswerLocked(a.cmd, heard ? a.status : 0, heard ? a.says : json());
                const bool newer = copy.Who() == a.who && copy.Is(k) == 2; // another "on" is on its way
                if (a.cmd.i2 && !heard && !newer && refuses(copy, a.who, k)) words[a.who][k].Off(i); // it shows OFF
            }
        };
        const auto check = [&] {
            for (const Copy &copy : copies)
                for (int k : {0, 1}) {
                    if (copy.Open() && !copy.Owner()) Expect(!copy.c->consent.On((sloppi::Upload)k) && !copy.c->consent.Waiting((sloppi::Upload)k), "a second copy has a permit");
                    if (!copy.Open() || copy.Is(k) == 0) continue;
                    Expect(copy.Owner(), "a second copy uploads");
                    if (copy.Is(k) == 1) Expect(words[copy.Who()][k].on, "on, and the player had turned it off");
                }
            Expect(!copies[0].Open() || !copies[1].Open() || !copies[0].Owner() || !copies[1].Owner(), "two owners");
        };
        const auto start = [&](Copy &copy) {
            // What an owner finds on this PC counts. An "off" there does also if the player took it back while nothing could be saved.
            const std::array<bool, 4> off = {kept(0, 0), kept(0, 1), kept(1, 0), kept(1, 1)};
            if (auto &last = asked[&copy - copies]) { // what the last process here had asked is answered to nobody
                if (!last->status && last->cmd.kind == CmdKind::SetPrivacy) adrift.push_back(*last);
                last.reset();
            }
            pressed_on[&copy - copies].clear();
            copy.Start();
            if (!copy.Owner()) ++seconds;
            else for (int i = 0; i < 4; ++i)
                if (off[i]) words[i / 2][i % 2].Off(0);
        };
        std::function<void(int, bool)> act = [&](int i, bool nested) {
            Copy &copy = copies[i];
            if (!copy.Open()) return start(copy);
            const bool was_owner = copy.Owner(), said = copy.Says(kNotKept);
            const std::string file = was_owner ? "" : Saved();
            int pressed_who = -1, pressed = -1;
            struct Unhook {
                ~Unhook() { sloppi::before_noting = nullptr; }
            };
            std::optional<Unhook> unhook;
            if (!nested) unhook.emplace();
            // In the middle of the next save the other copy does something, or this one is killed.
            if (!nested && chance(40)) sloppi::before_noting = [&, i] { ++inside, act(1 - i, true); };
            else if (!nested && chance(10)) sloppi::before_noting = [] { throw Killed{}; };
            try {
                switch (const int action = random() % 11) {
                case 0:
                    copy.c->SaveConfigLocked();
                    return ends(copy, copy.Says(kNotKept), [&] { copy.Close(); });
                case 1:
                    ++kills;
                    return ends(copy, said, [&] { copy.Kill(); });
                case 2:
                case 3: {
                    const int who = random() % 2;
                    if (action == 2) copy.SignIn(who, server[who]);
                    else copy.c->SessionOverLocked();
                    break;
                }
                case 4: copy.c->SaveConfigLocked(); break;
                case 5: copy.Draw(0), copy.Draw(1); break;
                default: {
                    const int k = random() % 2;
                    if (chance(70)) copy.Draw(k);
                    else ++old_pictures;
                    const SloppiClient::Drawn was = copy.c->drawn[k];
                    const bool unheard = copy.c->consent.Refuses((sloppi::Upload)k);
                    const bool off = was.says == SloppiClient::kOn || was.says == SloppiClient::kWaiting || was.says == SloppiClient::kChecking, current = was == copy.c->DrawLocked((sloppi::Upload)k);
                    const auto ons = [&] { return std::count_if(copy.c->queue.begin(), copy.c->queue.end(), [](const Command &cmd) { return cmd.kind == CmdKind::SetPrivacy && cmd.i2; }); };
                    const size_t before = copy.c->queue.size(), ons_before = ons();
                    if (off) pressed_who = was.account == kCodes[1], pressed = k, words[pressed_who][k].Off(i), ++refusals;
                    const bool counts = copy.c->PressLocked((sloppi::Upload)k);
                    Expect(!counts || was_owner, "a press in a second copy counts");
                    if (!off && counts) pressed_on[i][copy.c->consent.Now()[k]] = words[copy.Who()][k].On(i); // it counts once the server has it
                    if (off) Expect(counts, "a refusal does not count");
                    else if (!current || was.says != SloppiClient::kOff || was.account.empty() || unheard || was.id.empty())
                        Expect(!counts && (size_t)ons() == ons_before && (copy.c->queue.size() == before || unheard), "an old picture turned uploads on"); // an "off" that is owed goes out
                }
                }
                Expect(copy.Owner() == was_owner, "a copy took over");
                if (!was_owner && !nested) Expect(Saved() == file, "a second copy saves");
            } catch (const Killed &) {
                ++kills;
                ends(copy, said, [&] { copy.Kill(); }, pressed_who, pressed);
            }
            unhook.reset();
            if (!nested) answer(i, false);
            if (!nested && !adrift.empty() && chance(30)) adrift_reaches();
        };
        for (int step = 0; step < 100 && !failures; ++step) {
            if (chance(20)) nothing_works = !nothing_works;
            if (nothing_works != (unsaved != nullptr) || chance(20)) unsaved.reset(unsaved ? nullptr : new NoSaving);
            const int i = random() % 2;
            registry = !(nothing_works || chance(20)) || !copies[i].Open() || !copies[i].Owner(); // a new owner has to be able to read it
            Registry(registry);
            act(i, false);
            check();
        }
        Registry(registry = true);
        unsaved.reset();
        for (Copy &copy : copies) {
            if (!copy.Open()) continue;
            copy.c->SaveConfigLocked();
            copy.Close();
        }
        while (!adrift.empty()) adrift_reaches();
        // In the end the server knows every refusal.
        start(copies[0]);
        for (int turn = 0; turn < 3 && !failures; ++turn) {
            const int who = (seed + turn) % 2;
            copies[0].SignIn(who, server[who]);
            check();
            for (int tries = 0; tries < 30; ++tries) copies[0].c->RepeatRefusalsLocked(), answer(0, true);
            check();
            for (int k : {0, 1})
                if (!words[who][k].on) Expect(!server[who][k], "the server was not told");
        }
        copies[0].Close();
        if (failures) return;
    }
    test = "any copies";
    Expect(kills > (int)games && inside > (int)games / 4 && told > (int)games / 20 && seconds > (int)games && refusals > (int)games && old_pictures > (int)games && late > (int)games && after_all > (int)games && refused * 200 > (int)games,
           "too little happened: " + std::to_string(kills) + " kills, " + std::to_string(inside) + " in a save, " + std::to_string(told) + " told, " +
               std::to_string(seconds) + " second copies, " + std::to_string(refusals) + " refusals, " + std::to_string(old_pictures) + " old pictures, " + std::to_string(late) + " answers, " + std::to_string(after_all) + " requests after all, " + std::to_string(refused) + " refused by the server");
}

// ALPHA#1 turns replays off. A refusal can be kept in three places: the settings file, the registry and the server. Every combination of
// what works then and at the next start, how the game ends, whose sign-in the file held before, and who is back first.
static void Combinations(bool table) {
    enum File { kSaves, kOwnSession, kNobody, kOtherSession }; // saving works, or it doesn't and this is what the old file holds
    enum End { kClosed, kSignedOut, kKilled };
    const auto file_path = folder / "sloppi_auth.json";
    std::map<std::string, std::map<std::string, int>> results;
    int runs = 0;
    for (int bits = 0; bits < 64; ++bits)
        for (const File file : {kSaves, kOwnSession, kNobody, kOtherSession})
            for (const End end : {kClosed, kSignedOut, kKilled}) {
                const bool note_works = bits & 1, heard = bits & 2, file_reads = bits & 4, note_reads = bits & 8, other_first = bits & 16, damaged = bits & 32;
                if (file_reads && damaged) continue; // damaged: how the file can't be read
                if (!table && !file_reads && !damaged && (file != kOwnSession || end != kClosed)) continue; // the client waits half a second
#ifndef _WIN32
                if (!file_reads && !damaged) continue; // held by another program
#endif
                const std::string how = "file " + std::to_string(file) + ", end " + std::to_string(end) + ", bits " + std::to_string(bits);
                Fresh(how.c_str());
                ++runs;
                bool server[2][2] = {{true, true}, {true, true}}; // what the server has for each account: replays, debug
                const char *const codes[2] = {"ALPHA#1", "BRAVO#2"}, *const tokens[2] = {kTokenA, kTokenB};
                SignInAs(codes[file == kOtherSession], tokens[file == kOtherSession], true, true);
                if (file == kNobody) SignOut();
                std::string left, note;
                bool said;
                {
                    std::unique_ptr<NoSaving> unsaved(file == kSaves ? nullptr : new NoSaving);
                    if (file == kOtherSession) SignOut();
                    if (file == kNobody || file == kOtherSession) SignInAs("ALPHA#1", kTokenA, true, true);
                    Registry(note_works);
                    Turn(kReplay, false);
                    const auto off = NextChange(kR, false);
                    said = Status() == "This PC can't save your upload choices. Trying again.";
                    if (heard) server[0][0] = false;
                    Answer(off, heard ? 200 : 0, User("ALPHA#1", server[0][0], server[0][1]));
                    Quiet();
                    if (end == kSignedOut) {
                        sloppi_client_logout();
                        Answer(Next("POST", "/v1/auth/logout"), heard ? 200 : 0);
                        Quiet();
                    }
                    Registry(true);
                    left = Saved(), note = Note(); // all that is left if the game is killed now
                    Registry(note_works);
                    Stop();
                }
                Registry(true);
                if (end == kKilled) {
                    std::ofstream(file_path, std::ios::binary) << left;
                    sloppi::NoteRefusals(kRefusalNote, note, NoteName(sloppi::kRefusals).c_str());
                }
                if (!file_reads && damaged) std::ofstream(file_path, std::ios::binary) << left.substr(0, left.size() / 2);
#ifdef _WIN32
                HANDLE held = !file_reads && !damaged ? CreateFileW(file_path.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr) : nullptr;
#endif
                Registry(note_reads);
                Start();
#ifdef _WIN32
                if (held) CloseHandle(held);
#endif
                const bool uncertain = !file_reads || !note_reads, lost = file != kSaves && !note_works && !heard && !uncertain;
                auto serve = [&] {
                    for (int done = 0; done < 2;) {
                        const auto call = NextIfAny();
                        done = call ? 0 : done + 1;
                        if (!call) continue;
                        const int who = call->token == kTokenB;
                        if (call->path == "/v1/me/privacy") {
                            const json change = json::parse(call->body);
                            for (int k : {0, 1})
                                if (change.contains(k ? kD : kR)) {
                                    Expect(change[k ? kD : kR] == false, "turned on by the game itself");
                                    Expect(uncertain || (who == 0 && k == 0), std::string("a refusal of ALPHA#1's replays was sent for something else: ") + codes[who]);
                                    server[who][k] = false;
                                }
                        }
                        Answer(call, 200, User(codes[who], server[who][0], server[who][1]));
                    }
                };
                serve();
                std::string seen[2];
                const auto comes = [&](int who) {
                    if (Client().consent.Account() != codes[who]) {
                        if (!Client().consent.Account().empty()) sloppi_client_logout(), serve();
                        LogIn(codes[who]);
                        Answer(Next("POST", "/v1/auth/login"), 200, Session(codes[who], tokens[who], server[who][0], server[who][1]));
                        serve();
                    }
                    seen[who] = std::string("replays ") + (Is(kReplay) ? "on" : "off") + ", logs " + (Is(kLog) ? "on" : "off");
                    Expect(Is(kReplay) == server[who][0] && Is(kLog) == server[who][1], "the game and the server disagree");
                };
                comes(other_first);
                comes(!other_first);
                comes(other_first); // and it stays that way
                Expect(seen[0] == (uncertain ? "replays off, logs off" : lost ? "replays on, logs on" : "replays off, logs on"), "ALPHA#1 has " + seen[0]);
                Expect(seen[1] == (uncertain ? "replays off, logs off" : "replays on, logs on"), "BRAVO#2 has " + seen[1]);
                Expect(said == (file != kSaves && !note_works), "the player is told the wrong thing"); // before the server's answer
                Stop();
                if (failures) return;
                const auto word = [](bool ok, const char *yes, const char *no) { return ok ? yes : no; };
                results[std::string("| ") + word(file == kSaves, "saved", "**fails**") + " | " + word(note_works, "works", "**fails**") + " | " +
                        word(heard, "heard", "**not heard**") + " | " + word(file_reads, "read", "**unreadable**") + " | " + word(note_reads, "read", "**unreadable**")]
                       [seen[0] + " | " + seen[1] + " | " + word(said, "yes", "no")]++;
            }
    test = "all combinations";
    Expect(results.size() == 32, "only " + std::to_string(results.size()) + " kinds");
    if (!table) return;
    std::printf("| settings file | registry | server | file at the next start | registry at the next start | the player who turned replays off | "
                "another account | told that it can't be saved | runs |\n|---|---|---|---|---|---|---|---|---|\n");
    for (const auto &row : results)
        for (const auto &result : row.second) std::printf("%s | %s | %d |\n", row.first.c_str(), result.first.c_str(), result.second);
    std::printf("%d runs\n", runs);
}

// Two accounts, restarts, a bad connection, and settings that can often not be saved, in random orders.
static void AnyAccount(unsigned games = 100) {
    const char *const codes[2] = {"ALPHA#1", "BRAVO#2"}, *const keys[2] = {kR, kD};
    int sessions = 0;
    const auto new_token = [&](int who) { return (who ? kTokenB : kTokenA) + std::string("-") + std::to_string(++sessions); };
    int noted_restarts = 0, told = 0, switches = 0, refusals = 0, checking = 0, after_all = 0;
    for (unsigned seed = 1; seed <= games; ++seed) {
        const std::string name = "any account, seed " + std::to_string(seed);
        Fresh(name.c_str());
        std::mt19937 random(seed);
        auto chance = [&](unsigned percent) { return random() % 100 < percent; };
        bool server[2][2] = {{true, true}, {true, true}}, wanted[2][2] = {{true, true}, {true, true}};
        int who = -1; // nobody is signed in
        bool registry = true;
        std::unique_ptr<NoSaving> unsaved;
        // The server, with its numbers (Store). A request that the client has given up can reach it at any later time.
        uint64_t number[2][2] = {{1, 1}, {1, 1}};
        struct Adrift {
            int who;
            json change;
        };
        std::vector<Adrift> adrift;
        const auto account = [&](int who) {
            json j = json::parse(User(codes[who], server[who][0], server[who][1]));
            for (int k : {0, 1}) j[keys[k] + std::string("_id")] = Id(number[who][k]);
            return j;
        };
        const auto store = [&](int who, const json &change) { // the status that it answers with
            for (int k : {0, 1}) {
                if (!change.contains(keys[k])) continue;
                const bool on = change[keys[k]];
                if (on && change[keys[k] + std::string("_id")] != Id(number[who][k])) return 409;
                if (!on || !server[who][k]) ++number[who][k];
                server[who][k] = on;
            }
            return 200;
        };
        const auto on_its_way = [&](int who, int k) {
            return std::any_of(adrift.begin(), adrift.end(), [&](const Adrift &a) { return a.who == who && a.change.contains(keys[k]) && a.change[keys[k]] == true && a.change[keys[k] + std::string("_id")] == Id(number[who][k]); });
        };
        const auto arrives = [&] {
            const size_t n = random() % adrift.size();
            store(adrift[n].who, adrift[n].change);
            adrift.erase(adrift.begin() + n);
            ++after_all;
        };
        // Answers what the client asks, until it is done.
        auto serve = [&](unsigned lost) {
            for (int done = 0; done < 2;) { // like Quiet
                const auto call = NextIfAny();
                if (!call) {
                    ++done;
                    continue;
                }
                done = 0;
                const int from = call->token.find(kTokenB) == 0;
                bool stored = !chance(lost), heard = stored && !chance(lost);
                int status = 200;
                if (call->path == "/v1/me") heard = !lost || !chance(30); // without it no switch can be used
                if (call->path == "/v1/me/privacy") {
                    const json change = json::parse(call->body);
                    for (int k : {0, 1}) {
                        if (!change.contains(keys[k])) continue;
                        const bool on = change[keys[k]];
                        Expect(on || !wanted[from][k], std::string("turned off for ") + codes[from] + ", who did not ask for it");
                        if (on && !heard) wanted[from][k] = false; // it shows OFF
                    }
                    if (stored) status = store(from, change);
                    else if (chance(60)) adrift.push_back({from, change});
                } else if (call->path == "/v1/auth/logout") {
                    heard = true;
                }
                Answer(call, heard ? status : 0, account(from).dump());
            }
        };
        auto check = [&] {
            for (int k : {0, 1})
                if (who < 0 || !wanted[who][k]) Expect(Is(k) == 0, "shown as on, and the player had turned it off");
        };
        for (int step = 0; step < 25 && !failures; ++step) {
            if (chance(25)) unsaved.reset(unsaved ? nullptr : new NoSaving);
            if (chance(25)) Registry(registry = !registry);
            if (chance(20)) {
                sloppi_client_set_region(0); // saves, or says that it can't
                const std::string status = Status();
                const bool said = status == kNotKept, said_out = said || status == "You are signed out, but this PC can't save that. Trying again." ||
                                                          status == "This PC can't save your new sign-in. Trying again.";
                Stop();
                Registry(registry = true);
                noted_restarts += !Note().empty();
                told += said;
                const std::string text = Saved(), left = Note();
                Start();
                const json file = text.empty() ? json::object() : json::parse(text);
                const int before = who;
                who = !sloppi_client_is_signed_in() ? -1 : Client().friend_code == codes[1];
                Expect(who == before || who < 0 || said_out, "a session that had ended came back");
                Expect(who == before || unsaved, "the sign-in is lost, and it could be saved");
                // A refusal in the file still counts if the player took it back while nothing could be saved.
                const json noted = left.empty() ? json::object() : json::parse(left);
                for (int a : {0, 1})
                    for (int k : {0, 1}) {
                        bool kept = false;
                        for (const json &place : {file, noted})
                            kept = kept || (place.contains("uploads_refused") && place["uploads_refused"].contains(codes[a]) &&
                                            place["uploads_refused"][codes[a]][k ? "debug" : "replays"]);
                        if (kept) wanted[a][k] = false;
                        else if (!wanted[a][k] && (server[a][k] || on_its_way(a, k))) Expect(said, "a refusal is lost, and the player was not told"), wanted[a][k] = true;
                    }
                check();
            } else if (who < 0) {
                who = random() % 2;
                ++switches;
                LogIn(codes[who]);
                Answer(Next("POST", "/v1/auth/login"), 200, Session(codes[who], new_token(who).c_str(), server[who][0], server[who][1]));
            } else if (chance(35)) {
                sloppi_client_logout();
                who = -1;
            } else {
                const int k = random() % 2;
                if (Text(k) == "CHECKING") {
                    ++checking;
                    if (chance(50)) { // a "no" that does not wait for the answer
                        Expect(sloppi_client_press_upload(k) == 1, "the player can't say no");
                        wanted[who][k] = false, ++refusals;
                    }
                    std::lock_guard<std::mutex> lk(Client().mu);
                    Client().AskSettingsLocked(); // as when its time has come
                } else if (Is(k) == 0 && Client().consent.Refuses((sloppi::Upload)k)) {
                    Expect(!sloppi_client_press_upload(k), "it turns uploads on before the server has heard the \"off\"");
                } else {
                    wanted[who][k] = Is(k) == 0; // what the player sees is what they change
                    refusals += !wanted[who][k];
                    Turn(k, wanted[who][k]);
                }
            }
            serve(chance(60) ? 100 : 20);
            check();
            if (!adrift.empty() && chance(40)) arrives();
        }
        while (!adrift.empty()) arrives();
        unsaved.reset();
        Registry(true);
        serve(0);
        // In the end the server knows every refusal, whoever signs in first.
        for (int turn = 0; turn < 3 && !failures; ++turn) {
            if (who >= 0) sloppi_client_logout(), serve(0);
            who = (seed + turn) % 2;
            LogIn(codes[who]);
            Answer(Next("POST", "/v1/auth/login"), 200, Session(codes[who], new_token(who).c_str(), server[who][0], server[who][1]));
            serve(0);
            check();
            for (int k : {0, 1})
                if (!wanted[who][k]) Expect(!server[who][k], "the server was not told");
        }
        Stop();
        if (failures) return;
    }
    test = "any account";
    Expect(noted_restarts > 30 && told > 10 && switches > 100 && refusals > 100 && checking > 30 && after_all > 100, "too little happened: " + std::to_string(noted_restarts) + " restarts with a note, " + std::to_string(told) + " with neither, " +
                                                                       std::to_string(switches) + " sign-ins, " + std::to_string(refusals) + " refusals, " + std::to_string(checking) + " presses too early, " + std::to_string(after_all) + " requests after all");
}

#ifdef _WIN32
static void Sealing() {
    test = "sealing";
    const std::string secret = "synthetic secret \xC3\xA9\0 with any byte";
    const std::string sealed = sloppi::SealSecret(secret);
    Expect(!sealed.empty() && sealed.find("synthetic") == std::string::npos && sloppi::OpenSecret(sealed) == secret, "does not come back");
    Expect(sealed != sloppi::SealSecret(secret), "the same text twice gives the same result");
    std::string changed = sealed;
    changed[changed.size() / 2] = changed[changed.size() / 2] == 'A' ? 'B' : 'A';
    Expect(sloppi::OpenSecret(changed).empty(), "a changed one opens");
    Expect(sloppi::SealSecret("").empty() && sloppi::OpenSecret("").empty(), "empty");
}
#endif

// ---------------------------------------------------------------------------------------------------------------- the real server
// `server`: test_with_server.py starts this program, tells it what the player does, takes every request of the real worker to the server's own code,
// and brings the answers back whenever it wants to. One JSON object in each line, in both directions.
static int WithServer() {
    Fresh("with the real server");
    std::shared_ptr<Call> open;
    for (std::string line; std::getline(std::cin, line);) {
        const json asked = json::parse(line);
        const std::string what = asked["do"];
        json says = json::object();
        if (what == "next") { // the next request, if there is one. The worker waits for its answer
            says["call"] = nullptr;
            if (!(open = NextIfAny())) open = NextIfAny(); // the second one is behind what the first one's commands queued, as in Quiet
            if (open) {
                std::string hex;
                for (const unsigned char c : open->body) hex += "0123456789abcdef"[c >> 4], hex += "0123456789abcdef"[c & 15];
                says["call"] = {{"method", open->method}, {"path", open->path}, {"token", open->token}, {"type", open->type}, {"permission", open->permission}, {"body", hex}};
            }
        } else if (what == "answer") Answer(open, asked["status"], asked["body"]);
        else if (what == "log in") sloppi_client_login(asked["code"].get<std::string>().c_str(), asked["password"].get<std::string>().c_str());
        else if (what == "log out") sloppi_client_logout();
        else if (what == "press") says["counts"] = sloppi_client_upload_text(asked["k"]) && sloppi_client_press_upload(asked["k"]);
        else if (what == "watch") says["watch"] = sloppi_client_watch_text(); // the menu draws the row
        else if (what == "press watch") says["counts"] = sloppi_client_press_watch() != 0;
        else if (what == "leave page") sloppi_client_hide_uploads();
        else if (what == "pair") Client().HandleWsMessage(json{{"type", "match_paired"}, {"mode", "direct"}, {"match_id", asked["match"]}, {"opponent", "BRAVO#2"}}.dump());
        else if (what == "play") StartMatch(asked["match"].get<std::string>().c_str());
        else if (what == "finish") EndMatch(asked["match"].get<std::string>().c_str(), asked["desync"]);
        else if (what == "restart") { // whatever it still asks is lost
            while (const auto call = NextIfAny()) Answer(call, 0);
            Stop(), Start();
        }
        else if (what == "refresh") Client().Enqueue([] { Command ask{CmdKind::RefreshMe}; ask.i1 = 1; return ask; }());
        else return 1;
        for (const int k : {kReplay, kLog}) says["switches"].push_back(sloppi_client_upload_text(k));
        says["signed_in"] = sloppi_client_is_signed_in() != 0;
        std::printf("%s\n", says.dump().c_str());
    }
    std::_Exit(0); // the worker can still wait for an answer
}

int main(int argc, char **argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const bool child = argc == 4 && !std::strcmp(argv[1], "child");
    look_ms = SloppiClient::look_ms, start_tries = SloppiClient::start_tries;
    SloppiClient::look_ms = 0; // except in the tests for them
    SloppiClient::start_tries = 2;
    base = child ? std::filesystem::path(argv[3]) : std::filesystem::temp_directory_path() / ("sloppi-client-test-" + std::to_string(std::random_device{}()));
    folder = base / "settings";
    std::filesystem::create_directories(folder);
#ifdef _WIN32
    _putenv_s("SSB64_SLOPPI_CONFIG", (folder / "sloppi_auth.json").string().c_str());
    _putenv_s("SSB64_SLOPPI_URL", "http://test.invalid");
    OpenOwnRegistry(base / "registry");
    Sealing();
#else
    setenv("SSB64_SLOPPI_CONFIG", (folder / "sloppi_auth.json").string().c_str(), 1);
    setenv("SSB64_SLOPPI_URL", "http://test.invalid", 1);
#endif
    if (child) return Child(argv[2]);
    if (argc == 2 && !std::strcmp(argv[1], "server")) return WithServer();
    // The parts can run at the same time. Without a name: all of them.
    const std::string part = argc > 1 ? argv[1] : "";
    if (part.empty() || part == "rules") {
        OldAnswers();
        Repeats();
        Uploads();
        KeptButNotSent();
        AskedBeforeEachUpload();
        ConsentAlone();
        DuringAnUpload();
        Enabling();
        OnlyItsOwnAnswer();
        SeparateSettings();
        Sessions();
        Refusals();
        AnyOrder();
        Watching();
    }
    if (part.empty() || part == "saving") {
        SavedSignIn();
        FailedSaves();
        SeveralAccounts();
    }
    if (part.empty() || part == "stale") {
        StaleSignIns();
        StaleSwitches();
        EndedSessions();
    }
    if (part.empty() || part == "copies") {
        OpenTwice();
        RealProcesses();
        AnyCopies(250);
    }
    if (part.empty() || part == "combinations" || part == "table") Combinations(part == "table");
    if (part.empty() || part == "random") AnyAccount();
    if (part.empty() || part == "late") LateChoices();
    if (part.empty() || part == "wide") EveryWay(150);
    if (part.empty() || part == "orders") SameKeySameFuture(), TheSearchHasAnEnd();
    if (part == "wide" && argc == 4) EveryWay(std::atoi(argv[2]), std::atoi(argv[3])); // GAMES, FIRST SEED
#ifdef _WIN32
    if (part.empty() || part == "orders") EveryOrder(20, 4); // files take much longer here
#else
    if (part.empty() || part == "orders") EveryOrder(700, 100);
#endif
    if (part.rfind("all-orders", 0) == 0 && argc == 4) { // all-orders-1 (one PC), -2 (two PCs) or -3 (uploads), LIMIT and how many states at most: 0 is until there are no more
        Orders::limit = std::atoi(argv[2]);
        EveryOrder(std::atoi(argv[3]) ? std::atoi(argv[3]) : SIZE_MAX, 4000, part.back() - '1');
    }
    if (part == "more") AnyCopies(4000); // a few minutes
    if (part == "accounts") AnyAccount(1500); // the same
    if (test.empty()) Expect(false, "no part has the name " + part);
#ifdef _WIN32
    RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
    RegCloseKey(deleted_key);
    RegCloseKey(own_registry);
#endif
    std::error_code ec;
    std::filesystem::remove_all(base, ec);
    if (!failures) std::printf("client tests passed\n");
    return failures != 0;
}
