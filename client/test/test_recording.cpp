// What netplay_telemetry.cpp keeps of a match: the recording for a replay, and where the end of the log begins.
#include "netplay_telemetry.h"
#include "test_replay.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <random>
#include <sstream>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static std::filesystem::path folder;
static int log_file = -1;
static bool starts = true;
extern "C" void port_log(const char *, ...) {}
extern "C" void port_log_flush(void) {}
extern "C" int port_log_get_fd(void) { return log_file; }
extern "C" void port_netplay_telemetry_metadata(uint32_t tick); // a battle begins
namespace netplay {
bool match_start_capture(MatchStart &out) { return out = TestReplayStart(2), starts; }
}
using namespace netplay::telemetry;

static int failures = 0;
static void Expect(bool ok, const char *what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failures;
}
static std::string Read(const std::filesystem::path &path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream all;
    all << in.rdbuf();
    return all.str();
}
static void Battle(uint32_t button) {
    port_netplay_telemetry_metadata(0);
    for (uint32_t tick = 0; tick < 5; ++tick) {
        const uint32_t inputs[2] = {button + tick, button};
        RecordInputs(tick, inputs, 2);
    }
    FinishCounts(5, 2, 0, 0, 0, 0, 0, 0);
}
static std::string Replay() {
    const auto path = WriteReplay(folder / "replays");
    return path.empty() ? std::string() : Read(path);
}

static void Recordings() {
    BeginManual(7, 2, 0, 7, false, true);
    Battle(0x1111);
    const std::string one = Replay();
    Expect(one.size() > 40, "a match that is recorded has no replay");
    Expect(Replay().empty(), "a match is kept twice");
    BeginManual(7, 2, 0, 7, false, true);
    Battle(0x2222);
    const std::string two = Replay();
    Expect(two.size() == one.size() && two != one, "the next match has no recording of its own");
    // The session of a match can come up without Begin: over the direct connection, after the first try failed (netplay_gekko.cpp).
    port_netplay_telemetry_metadata(0);
    Expect(Replay().empty(), "an earlier match is kept as this one");
    BeginManual(7, 2, 0, 7, false, false);
    Battle(0x4444);
    Expect(Replay().empty(), "a match is recorded that must not be");
    BeginManual(7, 2, 0, 7, false, true);
    starts = false;
    Battle(0x5555);
    Expect(Replay().empty(), "a replay without its start");
    starts = true;
    // A session that ended before its next battle, and then a match that this player only watches: its start alone is no replay.
    BeginManual(7, 2, 0, 7, false, true);
    port_netplay_telemetry_metadata(0);
    Expect(Replay().empty(), "a match without its inputs is kept");
    // The other player left while the battle loaded: it ends before its first tick, and the next match is kept as always.
    BeginManual(7, 2, 0, 7, false, true);
    port_netplay_telemetry_metadata(0);
    FinishCounts(0, 2, 0, 0, 0, 0, 0, 0);
    Expect(Replay().empty(), "a match without a single tick is kept");
    BeginManual(7, 2, 0, 7, false, true);
    Battle(0x6666);
    Expect(Replay().size() == one.size(), "the match after one without a tick is not kept");
}

static void Log() {
    const auto path = folder / "ssb64.log";
    const auto add = [&](const char *frame) {
        std::ofstream(path, std::ios::binary | std::ios::app) << "SSB64 Netplay: DESYNC at frame " << frame << " (local 0011aabb remote 2233ccdd)\n";
    };
    add("111");
#ifdef _WIN32
    log_file = _wopen(path.c_str(), _O_RDONLY | _O_BINARY);
#else
    setenv("SSB64_LOG_PATH", path.c_str(), 1);
#endif
    const int64_t from = LogSize();
    Expect(from > 0 && LogTail({}, from).empty(), "a log that has nothing after its beginning");
    add("222");
    const std::string tail = LogTail({}, from);
    Expect(tail.find("frame 222") != std::string::npos && tail.find("frame 111") == std::string::npos, "it has something from before its beginning");
    Expect(LogTail({}, -1).empty(), "nobody knows where it begins, and it is sent");
#ifdef _WIN32
    _close(log_file);
#endif
}

int main() {
    folder = std::filesystem::temp_directory_path() / ("sloppi-recording-test-" + std::to_string(std::random_device{}()));
    std::filesystem::create_directories(folder);
    Recordings();
    Log();
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    if (!failures) std::printf("recording tests passed\n");
    return failures != 0;
}
