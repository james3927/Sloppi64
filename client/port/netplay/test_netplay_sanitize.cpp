// No private value may reach an upload. Every name, folder and secret here is made up.
#include "netplay_sanitize.h"
#include "test_replay.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace netplay::sanitize;

static int failures = 0;

// {C} is a drive, {users} and {home} are the usual folders, {at} is @, {key} is what a key file says it holds. Written out, these made-up
// values would look like real ones to scripts/check_public.py, which must keep finding those.
static std::string Fill(std::string text) {
    for (size_t at = 0; (at = text.find('{', at)) != std::string::npos; ++at) {
        const size_t end = text.find('}', at);
        const std::string key = end == std::string::npos ? "" : text.substr(at + 1, end - at - 1);
        if (key.size() == 1) text.replace(at, 3, key + ":");
        else if (key == "users") text.replace(at, 7, "Users");
        else if (key == "home") text.replace(at, 6, "home");
        else if (key == "at") text.replace(at, 4, "@");
        else if (key == "key") text.replace(at, 5, "PRIVATE KEY");
    }
    return text;
}

static void Fail(const char *what, const std::string &detail) {
    std::printf("FAIL %s: %s\n", what, detail.c_str());
    ++failures;
}

static std::string Lower(std::string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return s;
}

static bool Contains(const std::string &text, const std::string &part) { return Lower(text).find(Lower(part)) != std::string::npos; }

// Two lines the netcode writes, to put around whatever is tested.
static const std::string kBefore = "SSB64 NetGekko: VS session start local_player=0 tick=100\n";
static const std::string kAfter = "SSB64 Netplay: DESYNC at frame 200 (local 0011aabb remote 2233ccdd)\n";

static std::string Posted(const std::string &kind, const std::string &raw, const Private &secrets) {
    std::string body;
    if (SendUpload(kind, "match-1", raw, secrets, [] { return true; },
                   [&](const std::string &, const std::string &b) { body = b; }) != Sent::Yes)
        Fail("not sent", kind + ": " + raw);
    return body;
}

// Sends one log both ways and checks that none of `hidden` is in either request, and that all of `kept` is still there after the
// first step, Clean. The second step then leaves the line out of the request, because its form is not a known one.
static void Check(const char *what, const std::string &line, const Private &secrets, const std::vector<std::string> &hidden,
                  const std::vector<std::string> &kept = {}) {
    const std::string raw = kBefore + Fill(line) + "\n" + kAfter;
    const std::string tail = CleanTail(raw, false, 4096, secrets), cleaned = Clean(raw, secrets);
    for (const auto &body : {cleaned, Posted("debug", raw, secrets), Posted("logtail", tail, secrets), Posted("logtail", raw, secrets)}) {
        for (const auto &h : hidden)
            if (Contains(body, h)) Fail(what, "still has \"" + h + "\" in " + body);
        if (!Contains(body, kBefore) || !Contains(body, kAfter)) Fail(what, "lost the lines around it");
    }
    for (const auto &k : kept)
        if (!Contains(cleaned, k)) Fail(what, "lost \"" + k + "\" in " + cleaned);
    if (Posted("debug", raw, secrets).find(kBefore + "(") == std::string::npos) Fail(what, "a line of another form was sent");
    if (Clean(cleaned, secrets) != cleaned) Fail(what, "cleaning twice changes it");
    if (ForUpload(tail, secrets) != tail || ForUpload(cleaned, secrets) != tail) Fail(what, "preparing twice changes it");
}

static Private Env(std::vector<std::pair<const char *, std::string>> values) {
    Private out;
    for (const auto &v : values) out.AddEnvironment(v.first, Fill(v.second));
    return out;
}

static void Paths() {
    const auto s = Env({{"USERPROFILE", "{C}\\{users}\\Testperson"}, {"USERNAME", "Testperson"}, {"COMPUTERNAME", "EXAMPLE-PC7"},
                        {"APPDATA", "{Q}\\Redirected Stuff\\Roaming"}, {"LOCALAPPDATA", "\\\\fileserver9\\profiles$\\tp\\Local"}});
    const std::vector<std::string> hidden{"testperson", "users", "redirected", "stuff", "roaming", "fileserver9", "profiles$", "example-pc7", "\\tp"};
    Check("profile path", "opened {C}\\{users}\\Testperson\\Games\\Sloppi64.exe ok", s, hidden, {"opened <path>Sloppi64.exe ok"});
    Check("mixed case", "opened {c}\\uSERS\\tESTPERSON\\games\\ssb64.log", s, hidden, {"opened <path>ssb64.log"});
    Check("forward slashes", "opened {C}/{users}/testPerson/Games/ssb64.log", s, hidden, {"<path>ssb64.log"});
    Check("escaped slashes", "{\"file\":\"{C}\\\\{users}\\\\Testperson\\\\Games\\\\ssb64.log\"}", s, hidden, {"<path>ssb64.log\"}"});
    Check("json slashes", "{\"file\":\"{C}\\/{users}\\/Testperson\\/ssb64.log\"}", s, hidden);
    Check("percent-encoded", "GET C%3A%5CUsers%5CTestperson%5Cssb64.log", s, hidden);
    Check("mixed slashes", "{C}\\{users}/Testperson\\\\Games//x y z", s, hidden);
    Check("appdata", "cfg {Q}\\Redirected Stuff\\Roaming\\BattleShip-Remix\\sloppi_auth.json missing", s, hidden, {"cfg <path>sloppi_auth.json missing"});
    Check("localappdata", "cfg \\\\fileserver9\\profiles$\\tp\\Local\\a.txt", s, hidden);
    Check("computer name", "adapter on Example-Pc7 ready", s, hidden, {"adapter on <name> ready"});
    Check("name inside a word", "from testpersonPC", s, hidden);
    Check("someone else's folder", "crash in {D}\\Work\\Another Person\\src\\port.cpp:12", s, {"another", "work"}, {"crash in <path>port.cpp:12"});
    Check("a folder that looks like a file", "at {D}\\Homes\\first.last and more", s, {"first", "last", "homes"});
    Check("another network share", "at \\\\otherserver\\share one\\b c", s, {"otherserver", "share", "b c"}, {"at <path>"});
    Check("a network share with slashes", "at //otherserver/share one/b.txt", s, {"otherserver", "share"}, {"at <path>b.txt"});
    Check("a web address stays", "GET https://example.com/v1/x 200", s, {"<path>"}, {"GET https://example.com/v1/x 200"});
    Check("posix", "at /{home}/someone/x.log and /{users}/other/y.log", s, {"someone", "other"});

    const auto odd = Env({{"HOME", "relative-home/kept here"}, {"USER", "zed-the-tester"}});
    Check("nonstandard profile", "using Relative-Home\\kept here\\deep\\ssb64.log", odd, {"relative", "kept", "deep"}, {"using <path>ssb64.log"});
}

static void Names() {
    const auto one = Env({{"USERNAME", "Q"}, {"USERPROFILE", "{C}\\{users}\\Q"}, {"COMPUTERNAME", "VX"}});
    Check("short names", "player Q on vx: quick queue, vxd ok", one, {" q ", " vx:"}, {"player <name> on <name>: quick queue, vxd ok"});
    Check("short name in a path", "{C}\\{users}\\Q\\a b\\c.txt", one, {"\\q", "a b"});

    const auto nested = Env({{"USERNAME", "robin"}, {"COMPUTERNAME", "robin-desk"}, {"USERPROFILE", "{C}\\{users}\\robin.EXAMPLE"},
                             {"APPDATA", "{C}\\{users}\\robin.EXAMPLE\\AppData\\Roaming"}});
    Check("overlapping names", "robin-desk, robin.example and robin", nested, {"robin", "-desk", "example"}, {"<name>, <name> and <name>"});
    Check("overlapping folders", "{C}\\{users}\\robin.EXAMPLE\\AppData\\Roaming\\x.json", nested, {"robin", "appdata"});

    for (const char *word : {"name", "path", "line", "removed", "address"}) {
        const auto s = Env({{"USERNAME", word}, {"COMPUTERNAME", "OTHERBOX"}});
        Check("a name that is in a placeholder", "OTHERBOX {C}\\x\\y.log 192.0.2.7", s, {"otherbox", "192.0.2.7"}, {"<name> <path>y.log <address>"});
    }

    const auto accents = Env({{"USERNAME", "Zo\xC3\xAB\xC3\x89t\xC3\xA9"}, {"USERPROFILE", "{C}\\{users}\\Zo\xC3\xAB\xC3\x89t\xC3\xA9"}});
    const std::vector<std::string> spelled{"zo\xC3\xAB", "zo\\u00eb", "zo%C3%AB", "\xC3\xA9", "00e9", "%A9"};
    Check("non-ASCII", "hello zo\xC3\xAB\xC3\x89t\xC3\xA9!", accents, spelled, {"hello <name>!"});
    Check("non-ASCII path", "{C}\\{users}\\Zo\xC3\xAB\xC3\x89t\xC3\xA9\\ssb64.log", accents, spelled, {"<path>ssb64.log"});
    Check("non-ASCII JSON", "{\"who\":\"Zo\\u00EB\\u00C9t\\u00e9\"}", accents, spelled, {"<name>"});
    Check("non-ASCII URL", "who=Zo%C3%AB%C3%89t%C3%A9;", accents, spelled, {"who=<name>;"});
#ifdef _WIN32
    Check("non-ASCII case", "hello ZO\xC3\x8B\xC3\x89T\xC3\x89!", accents, {"zo\xC3\x8B", "\xC3\x89"}, {"hello <name>!"});
#endif
    Check("CJK", "user \xE5\xB1\xB1\xE7\x94\xB0 joined", Env({{"USERNAME", "\xE5\xB1\xB1\xE7\x94\xB0"}}), {"\xE5\xB1\xB1"}, {"user <name> joined"});
}

static void Credentials() {
    Private s;
    const std::string session = "sYnThEtIc0-session_VALUE-1234567890abcdefXYZ", code = "K7QX2M";
    s.tokens = {session, code};
    const std::vector<std::string> hidden{session, session.substr(0, 8), session.substr(session.size() - 8), code, "hunter2"};
    Check("session token alone", "ws " + session + " open", s, hidden);
    Check("start of a token", "ws " + session.substr(0, 11), s, hidden);
    Check("end of a token", session.substr(session.size() - 10) + " open", s, hidden);
    Check("escaped token", "%73" + session.substr(1), s, hidden);
    Check("code", "enter " + code + " now", s, hidden);
    const Private none;
    for (const char *line : {"Authorization: Basic hunter2", "authorization:\nhunter2", "AUTHORIZATION: \r\nhunter2", "Bearer hunter2", "{\"password\":\"hunter2\"}",
                             "{\\\"passwd\\\":\\\"hunter2\\\"}", "Recovery code: hunter2", "recovery_code=hunter2", "Cookie: a=hunter2",
                             "Set-Cookie: sloppi=hunter2; HttpOnly", "session_id=hunter2", "GET /cb?code=hunter2&x=1", "GET /cb?x=1&sig=hunter2",
                             "GET /cb%3Fx%3D1%26state%3Dhunter2", "https://someone:hunter2{at}example.com/x", "access%5Ftoken=hunter2", "client_secret hunter2",
                             "eyJhbGciOiJub25lIn0.hunter2.sig", "key AbCdEfGhIjKlMnOpQrStUvWxYz012345hunter2"})
        Check(line, line, none, {"hunter2"}, {"<line removed>"});
    Check("ordinary lines stay", "session end rollbacks=3 avg=1.20 match=0b0f4c1e-1111-4222-8333-944445555666", none, {"<line removed>"},
          {"session end rollbacks=3 avg=1.20 match=0b0f4c1e-1111-4222-8333-944445555666"});
    Check("addresses", "peer 198.51.100.23:7400 [2001:db8::17] 00-00-5E-00-53-01 a.person{at}example.org v1.2.3 std::string 12:34:56", none,
          {"198.51", "2001:db8", "5E-00-53", "person"}, {"peer <address>:7400 [<address>] <address> <email> v1.2.3 std::string 12:34:56"});
    Check("a very long line", std::string(5000, 'x') + " hunter2", none, {"hunter2"});
}

// What the first version of this file let through, and what else can be hidden in the same ways.
static void Hidden() {
    const auto s = Env({{"USERNAME", "Testperson"}, {"USERPROFILE", "{C}\\{users}\\Testperson"}, {"COMPUTERNAME", "EXAMPLE-PC7"}});
    for (const char *line : {"peer:192.0.2.15", "peer=192.0.2.15", "peer 192.0.2.15:7400", "peer(192.0.2.15)", "peer_192.0.2.15", "ip192.0.2.15",
                             "peer=::ffff:192.0.2.15", "peer:::ffff:192.0.2.15", "peer:192%2E0%2E2%2E15", "peer:192.0.2.15,203.0.113.9 host:198.51.100.4"})
        Check(line, line, s, {"192.0", "192%2E", "0.2.15", ".2.15", "203.0.113", "198.51"});
    for (const char *line : {"host:2001:db8::10", "host=2001:db8::10", "host 2001:DB8::10", "[2001:db8::10]:7400", "host:2001:0db8:0000:0000:0000:0000:0000:0010",
                             "host 2001%3Adb8%3A%3A10", "host:fe80::10%eth0", "peerx2001:db8::10"})
        Check(line, line, s, {"db8", "::10", "%3A10", "fe80", ":0010"});
    for (const char *line : {"name=Test%70erson", "name=%54estperson", "name=Test%2570erson", "name=Test%252570erson", "name=Test\\u0070erson", "name=Test\\x70erson",
                             "name=Test&#112;erson", "name=Test&#x70;erson", "%5Cu0054estperson"})
        Check(line, line, s, {"testperson", "%70erson", "%54est", "2570", "u0070", "x70", "&#112", "u0054"});
    for (const char *line : {"email=demo%40example.invalid", "email=demo%2540example.invalid", "email=demo\\u0040example.invalid", "email=demo&#64;example.invalid",
                             "email=demo{at}example.invalid"})
        Check(line, line, s, {"demo", "example.invalid"});
    for (const char *line : {"pass=hunter2", "pass = hunter2", "PASS: hunter2", "\"pass\" : \"hunter2\"", "pw=hunter2", "pwd = hunter2", "session = hunter2",
                             "session\t=\thunter2", "session: hunter2", "'session' : 'hunter2'", "sid = hunter2", "auth : hunter2", "p%61ss=hunter2",
                             "pass%3Dhunter2", "sess\\u0069on=hunter2", "otp=hunter2", "x pin: hunter2",
                             "-----BEGIN {key}-----\nhunter2\nab+/hunter2==\n-----END {key}-----", "password:\n\nhunter2"})
        Check(line, line, s, {"hunter2"});
    if (ForUpload(kBefore + Fill("-----BEGIN {key}-----\n") + kAfter, s) != kBefore + "(2 lines left out)\n") Fail("a key that does not end", "sent the rest");
    Check("several on one line", "Testperson 192.0.2.15 demo{at}example.invalid {C}\\{users}\\Testperson\\a b\\c.txt host:2001:db8::10", s,
          {"testperson", "192.0", "demo", "a b", "db8"});
    Check("several with a credential", "Testperson pass=hunter2 token=hunter2 192.0.2.15", s, {"testperson", "hunter2", "192.0"});
    Check("things that only look private", "std::string 12:34:56 v1.2.3 0x1f 50% done", s, {}, {"std::string 12:34:56 v1.2.3 0x1f 50% done"});
    // Malformed escapes and bytes must neither crash nor open a way through.
    for (const std::string &line : {std::string("% %4 %zz \\u \\u12 \\x \\x1 &# &#; &#x; &#99999999; Testperson"), std::string("\xFF\xFE\x80 Testperson \xC3"),
                                    std::string("a\0Testperson", 12), std::string("Testperson\r"), std::string("\x1b[31mTestperson\x1b[0m")})
        Check("malformed", line, s, {"testperson"});
}

// A value for each slot of a format; `odd` gives one that must not fit.
static std::string Example(const std::string &format, bool odd) {
    std::string out;
    bool used = false;
    for (size_t f = 0; f < format.size(); ++f) {
        const bool wrong = odd && !used;
        if (format[f] == '#') out += wrong ? "abc" : "-12.5";
        else if (format[f] == '%') out += wrong ? "0123456789abcdef0" : "0011aabb";
        else if (format[f] == '@') out += wrong ? "0b0f4c1e-1111-4222-8333-94444555566" : "0b0f4c1e-1111-4222-8333-944445555666.g2";
        else if (format[f] == '{') {
            const size_t end = format.find_first_of("|}", f);
            out += wrong ? "Testperson" : format.substr(f + 1, end - f - 1);
            f = format.find('}', f);
        } else {
            out += format[f];
            continue;
        }
        used = true;
    }
    return odd && !used ? out + "x" : out;
}

static void Formats() {
    const Private none;
    const auto formats = KnownFormats();
    if (formats.size() < 50) Fail("formats", "there are only a few");
    for (const auto &format : formats) {
        const std::string good = Example(format, false) + "\n", bad = Example(format, true) + "\n";
        if (ForUpload(kBefore + good, none) != kBefore + good) Fail("a known line was changed", good);
        if (ForUpload(kBefore + bad, none) != kBefore + "(1 lines left out)\n") Fail("a line that does not fit was sent", bad);
        // Nothing can be put in front of a known line, behind it, or in place of one of its numbers.
        for (const auto &line : {"Testperson " + good, good.substr(0, good.size() - 1) + " Testperson\n", good.substr(0, good.size() - 1) + "\tTestperson\n"})
            if (Contains(ForUpload(kBefore + line, none), "Testperson")) Fail("text beside a known line was sent", line);
    }
    for (const char *line : {"SSB64 NetGekko: rmgk held ticks=192.0.2.15", "SSB64 NetGekko: rmgk held ticks=12345678901234", "SSB64 NetGekko: rmgk held ticks=1.1234567",
                             "SSB64 NetGekko: rmgk held ticks=", "SSB64 NetGekko: rmgk held ticks=5.", "ssb64 netgekko: rmgk held ticks=5",
                             "SSB64 Netplay: session up (2 players, port 7400, peers P2=192.0.2.15:7400, player 1, delay 2, rollback 7)",
                             "SSB64 Sloppi: registered SOMEONE#123", "a line nobody knows", "hunter2"})
        if (ForUpload(kBefore + line + "\n", none) != kBefore + "(1 lines left out)\n") Fail("sent", line);
    // A private value that fits a slot still goes: Clean comes first.
    Private digits;
    digits.names = {"4711"};
    digits.tokens = {"0011aabb"};
    if (ForUpload("SSB64 NetGekko: rmgk held ticks=4711\n" + kAfter + kBefore, digits) != "(2 lines left out)\n" + kBefore) Fail("private numbers", "sent");
    if (!ForUpload("nothing\nknown\n", none).empty() || !ForUpload("(3 lines left out)\n", none).empty()) Fail("formats", "sent a log without one known line");
    if (ForUpload("a\n\n" + kBefore + "b\r\n" + kAfter + "c", none) != "(2 lines left out)\n" + kBefore + "(1 lines left out)\n" + kAfter + "(1 lines left out)\n")
        Fail("formats", "wrong counts");
}

// Everything the request holds is known: the two headers, the match id and the prepared text.
static void Body() {
    Private s;
    s.AddEnvironment("USERNAME", "Testperson");
    const std::string raw = kBefore + "Testperson 192.0.2.15 pass=hunter2\n" + kAfter;
    for (const char *kind : {"debug", "logtail"}) {
        std::string type, body;
        SendUpload(kind, "match-1", raw, s, [] { return true; }, [&](const std::string &t, const std::string &b) {
            type = t;
            body = b;
        });
        const std::string line = "--" + type.substr(type.find("boundary=") + 9);
        const std::string want = line + "\r\nContent-Disposition: form-data; name=\"match_id\"\r\n\r\nmatch-1\r\n" + line +
                                 "\r\nContent-Disposition: form-data; name=\"file\"; filename=\"" + kind +
                                 ".bin\"\r\nContent-Type: application/octet-stream\r\n\r\n" + kBefore + "(1 lines left out)\n" + kAfter + "\r\n" + line + "--\r\n";
        if (body != want) Fail("request", body);
    }
}

static void Truncation() {
    Private s;
    s.tokens = {"sYnThEtIc0-session_VALUE-1234567890abcdefXYZ"};
    s.AddEnvironment("USERNAME", "Testperson");
    // The cut falls inside a name; the file ends inside a password.
    std::string out = CleanTail("person\\deep\n" + kBefore + "last pass", true, 4096, s);
    if (out != kBefore) Fail("cut lines", out);
    // The cut line goes even if what is left of it has a known form.
    if (CleanTail(kAfter + kBefore, true, 4096, s) != kBefore) Fail("cut lines", "the first line stayed");
    if (!CleanTail("no line end", true, 4096, s).empty() || !CleanTail("no line end", false, 4096, s).empty()) Fail("cut lines", "a fragment stayed");
    // Every limit leaves whole, clean lines.
    std::string raw;
    for (int i = 0; i < 40; ++i)
        raw += i % 2 ? "SSB64 NetGekko: rmgk held ticks=" + std::to_string(i) + "\n" : Fill("line Testperson {C}\\{users}\\Testperson\\a.log\n");
    for (size_t limit = 1; limit < 400; ++limit) {
        out = CleanTail(raw, false, limit, s);
        if (out.size() > limit || Contains(out, "person") || (!out.empty() && ((out.compare(0, 6, "SSB64 ") != 0 && out[0] != '(') || out.back() != '\n')))
            Fail("limit", std::to_string(limit) + ": " + out);
    }
    if (CleanTail(kAfter + kBefore + kAfter, false, kBefore.size() + kAfter.size(), s) != kBefore + kAfter) Fail("limit", "an exact fit lost a line");
}

// A replay as the game writes it: two players, and 8 bytes of inputs for each tick.
static std::string Replay(const std::string &inputs) { return TestReplay(TestReplayStart(2), inputs); }

static void Consent() {
    Private s;
    s.AddEnvironment("USERNAME", "Testperson");
    for (const std::string kind : {"debug", "logtail", "replay"}) {
        int posts = 0, asked = 0;
        const std::string content = kind == "replay" ? Replay("12345678") : kBefore;
        auto post = [&](const std::string &, const std::string &) { ++posts; };
        if (SendUpload(kind, "m", content, s, [] { return false; }, post) != Sent::NoConsent || posts) Fail("consent off", kind);
        // Turned off after the upload was taken from the queue.
        if (SendUpload(kind, "m", content, s, [&] { return ++asked == 1; }, post) != Sent::NoConsent || posts || asked != 2) Fail("consent withdrawn", kind);
        if (SendUpload(kind, "m", content, s, [] { return true; }, post) != Sent::Yes || posts != 1) Fail("consent on", kind);
        if (SendUpload(kind, "m\r\nX: y", content, s, [] { return true; }, post) != Sent::Refused || posts != 1) Fail("match id", kind);
        if (SendUpload(kind, "m", "", s, [] { return true; }, post) != Sent::Nothing || posts != 1) Fail("empty", kind);
    }
    int posts = 0;
    for (const char *kind : {"other", "", "Debug", "crash", "debug2", "replays"})
        if (SendUpload(kind, "m", kBefore, s, [] { return true; }, [&](const std::string &, const std::string &) { ++posts; }) != Sent::Refused || posts)
            Fail("unknown kind", std::string("sent ") + kind);
    // A replay is binary: not one byte may change, whatever it looks like.
    const char bytes[] = "\0Testperson\r\nC:\\{users}\\Testperson\\ password=x\xFF\n";
    const std::string inputs(bytes, sizeof(bytes) - 1), replay = Replay(inputs.substr(0, inputs.size() / 8 * 8));
    if (Posted("replay", replay, s).find("\r\n\r\n" + replay + "\r\n--") == std::string::npos) Fail("replay", "changed");
    // Another file, or one with something added to it or missing from it, is not a replay.
    const std::string ticks(16, 'i');
    std::vector<std::string> wrong{kBefore, "x" + replay, replay + "x", replay.substr(0, replay.size() - 1), TestReplay(TestReplayStart(2), ticks, 1)};
    for (size_t cut = 1; cut < replay.size(); cut += 7) wrong.push_back(replay.substr(0, cut));
    auto changed = [&](auto &&change) {
        auto start = TestReplayStart(2);
        change(start);
        wrong.push_back(TestReplay(start, ticks));
    };
    changed([](auto &start) { start.players = 1; });
    changed([](auto &start) { start.players = 3; });
    changed([](auto &start) { start.build ^= 1; });
    // Text cannot ride along in the settings or the start state.
    changed([](auto &start) { start.config.insert(start.config.end(), {'n', 'a', 'm', 'e'}); });
    changed([](auto &start) { start.config.pop_back(); });
    changed([](auto &start) { start.config.assign(200, 'x'); });
    changed([](auto &start) { start.config.resize(9); });
    changed([](auto &start) { start.config[13] = 85; }); // the metadata's length
    changed([](auto &start) { start.config[98] = 'x'; }); // a tap jump switch
    changed([](auto &start) { start.config[100] = 200; }); // the number of settings
    changed([](auto &start) { start.config[103] = 0xFF; }); // the number of toggles
    changed([](auto &start) { start.state.push_back(0); });
    changed([](auto &start) { start.state.assign(MATCH_STATE_BYTES, 'x'); });
    for (size_t i = 0; i < wrong.size(); ++i)
        if (SendUpload("replay", "m", wrong[i], s, [] { return true; }, [&](const std::string &, const std::string &) { ++posts; }) != Sent::Refused || posts)
            Fail("replay", "sent something else: " + std::to_string(i));
    for (int players : {2, 3, 4})
        if (SendUpload("replay", "m", TestReplay(TestReplayStart(players), std::string(size_t(players) * 8, 'i')), s, [] { return true; }, [](const std::string &, const std::string &) {}) != Sent::Yes)
            Fail("replay", "refused a match of " + std::to_string(players));
}

static void Environment() {
#ifdef _WIN32
    auto set = [](const char *key, const char *value) { _putenv_s(key, value); };
#else
    auto set = [](const char *key, const char *value) { setenv(key, value, 1); };
#endif
    const std::vector<std::pair<const char *, const char *>> values{
        {"USERPROFILE", "{R}\\Profiles\\Alpha Tester"}, {"USERNAME", "bravotester"}, {"COMPUTERNAME", "CHARLIEBOX"}, {"APPDATA", "delta-appdata/x"},
        {"LOCALAPPDATA", "echo-local/x"}, {"HOME", "/srv/foxtrot"}, {"USER", "golftester"}};
    for (const auto &v : values) set(v.first, Fill(v.second).c_str());
    std::string raw;
    for (const auto &v : values) raw += "value " + Fill(v.second) + "\n";
    raw += kBefore;
    const auto secrets = FromEnvironment();
    for (const char *h : {"alpha", "bravo", "charlie", "delta", "echo", "foxtrot", "golf"})
        if (Contains(Clean(raw, secrets), h)) Fail("environment", h);
    for (const char *kind : {"debug", "logtail"})
        for (const char *h : {"alpha", "bravo", "charlie", "delta", "echo", "foxtrot", "golf"})
            if (Contains(Posted(kind, raw, secrets), h)) Fail("environment", h);
}

int main() {
    Paths();
    Names();
    Credentials();
    Hidden();
    Formats();
    Body();
    Truncation();
    Consent();
    Environment();
    if (!failures) std::printf("sanitize tests passed\n");
    return failures != 0;
}
