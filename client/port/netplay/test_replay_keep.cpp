// What stays of the player's own matches on this PC (replay_keep.cpp), and above all what is never deleted.
#include "replay_keep.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <random>
#include <set>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace fs = std::filesystem;
using netplay::keep::Limits;
using netplay::keep::Save;

static int failures = 0;
static void Expect(bool ok, const char *what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failures;
}
static std::string Read(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}
static void Write(const fs::path &p, const std::string &text) { std::ofstream(p, std::ios::binary) << text; }
static std::set<std::string> Names(const fs::path &folder) {
    std::set<std::string> names;
    for (const auto &e : fs::directory_iterator(folder)) names.insert(e.path().filename().string());
    return names;
}
static fs::path base;
static int cases = 0;
static fs::path Empty() { return base / ("case" + std::to_string(++cases)) / "replays"; } // it is made when the first match ends
static constexpr std::time_t kNoon = 1798286400; // 26 Dec 2026, 12:00 UTC

static void Naming() {
    const auto folder = Empty();
    const auto one = Save(folder, "one", kNoon), two = Save(folder, "two", kNoon), later = Save(folder, "later", kNoon + 61);
    Expect(Read(one) == "one" && Read(two) == "two" && Read(later) == "later", "a match is not saved, or over another one");
    const std::string name = one.filename().string();
    Expect(name.size() == 29 && name.compare(0, 14, "replay_2026-12") == 0 && name.find_first_not_of("0123456789-", 7) == 24, "the name is not the date and time");
    Expect(two.filename().string() == name.substr(0, 24) + "-2.slrp", "two matches in one second");
    Expect(Names(folder).size() == 4 && Save(folder, "", kNoon).empty(), "something else is in the folder");
    Write(base / "a file", "x");
    Expect(Save(base / "a file" / "replays", "one", kNoon).empty(), "a folder that can't be made");
    // A whole evening in one second must end, too.
    const auto full = Empty();
    size_t saved = 0;
    for (int i = 0; i < 105; ++i) saved += !Save(full, "x", kNoon).empty();
    Expect(saved == 99, "the same name for ever");
}

static void OldestGo() {
    const auto folder = Empty();
    const Limits few{3, 1000};
    fs::path saved[6];
    for (int i = 0; i < 6; ++i) saved[i] = Save(folder, std::string(10, char('a' + i)), kNoon + i, few);
    Expect(!fs::exists(saved[0]) && !fs::exists(saved[1]) && !fs::exists(saved[2]), "more files than allowed");
    Expect(Read(saved[3]) == "dddddddddd" && fs::exists(saved[4]) && fs::exists(saved[5]), "a newer one went");
    // By size: the big one alone is over the limit, but the newest always stays.
    const auto big = Save(folder, std::string(2000, 'z'), kNoon + 9, few);
    Expect(Names(folder) == std::set<std::string>{"kept.txt", big.filename().string()}, "more bytes than allowed, or the newest went");
    const auto next = Save(folder, "small", kNoon + 10, few);
    Expect(!fs::exists(big) && fs::exists(next), "the big one is not the oldest now");
    // The clock of a PC can go back. The order of saving counts.
    const auto back = Save(folder, "back", kNoon - 9999, Limits{1, 1000});
    Expect(fs::exists(back) && !fs::exists(next), "the clock went back, and the newest went");
}

// Whatever the player did in the folder stays.
static void PlayersFiles() {
    const auto folder = Empty();
    const Limits one{1, 1000000};
    const auto a = Save(folder, "aaaa", kNoon, one);
    fs::rename(a, folder / "my best match.slrp");
    const auto b = Save(folder, "bbbb", kNoon + 1, one);
    Write(b, "of the player");                                                   // another size
    const auto c = Save(folder, "cccc", kNoon + 2, one);
    Write(c, "CCCC");                                                            // the same size, another content
    Write(folder / "replay_2020-01-01-000000.slrp", "from a friend");            // a name like ours
    Write(folder / "replay_11111111-1111-4111-8111-111111111111.slrp", "beta5"); // from an earlier version
    Write(folder / "notes.txt", "mine");
    const auto d = Save(folder, "dddd", kNoon + 3, one);
    fs::copy_file(d, folder / "copy.slrp");
    const auto e = Save(folder, "eeee", kNoon + 4, one);
    Expect(!fs::exists(d) && Read(e) == "eeee" && Read(folder / "copy.slrp") == "dddd", "the game's own oldest file did not go, or its copy did");
    Expect(Read(folder / "my best match.slrp") == "aaaa", "a renamed file is gone");
    Expect(Read(b) == "of the player" && Read(c) == "CCCC", "a file that the player changed is gone");
    Expect(Read(folder / "replay_2020-01-01-000000.slrp") == "from a friend" && Read(folder / "notes.txt") == "mine" &&
               Read(folder / "replay_11111111-1111-4111-8111-111111111111.slrp") == "beta5", "a file that the game did not write is gone");
    // Without the list nothing is known to be the game's, so nothing goes.
    fs::remove(folder / "kept.txt");
    Save(folder, "ffff", kNoon + 5, one);
    Expect(fs::exists(e), "a file went that no list names");
}

// The list is only a text file: nothing in it can lead to a file elsewhere, or to a folder or link.
static void AStrangeList() {
    const auto folder = Empty();
    const Limits one{1, 1000000};
    Save(folder, "aaaa", kNoon, one);
    const fs::path outside = folder.parent_path() / "replay_2026-12-26-120000.slrp";
    Write(outside, "aaaa");
    Write(folder / "sloppi_auth.json", "aaaa");
    // Not the day of kNoon: the game names its files by local time, so in some time zone a match would have the same name.
    fs::create_directories(folder / "replay_2020-01-01-130000.slrp");
    std::ofstream list(folder / "kept.txt", std::ios::app | std::ios::binary);
    const std::string sum = Read(folder / "kept.txt").substr(Read(folder / "kept.txt").rfind(' ') + 1, 16);
    for (const std::string name : {"../replay_2026-12-26-120000.slrp", "sloppi_auth.json", "replay_2020-01-01-130000.slrp", "replay_/../../x.slrp", "replay_"})
        list << name << " 4 " << sum << "\n";
    list << "\n\n4\nreplay_2026-12-26-120000.slrp\n" << std::string(5000, 'x') << "\n";
    list.close();
    std::error_code ec;
#ifndef _WIN32
    fs::create_symlink(outside, folder / "replay_2020-01-01-140000.slrp", ec);
    std::ofstream(folder / "kept.txt", std::ios::app | std::ios::binary) << "replay_2020-01-01-140000.slrp 4 " << sum << "\n";
#endif
    const auto b = Save(folder, "bbbb", kNoon + 1, one), c = Save(folder, "cccc", kNoon + 2, one);
    Expect(Read(outside) == "aaaa" && Read(folder / "sloppi_auth.json") == "aaaa" && fs::is_directory(folder / "replay_2020-01-01-130000.slrp"), "the list led to another file");
#ifndef _WIN32
    Expect(fs::is_symlink(folder / "replay_2020-01-01-140000.slrp"), "a link went");
#endif
    Expect(!fs::exists(b) && Read(c) == "cccc", "the limit doesn't hold after a strange list");
    const std::string now = Read(folder / "kept.txt");
    Expect(now.find("..") == std::string::npos && now.find("sloppi_auth") == std::string::npos && now.size() < 400, "strange lines stay");
}

// Another program holds an old replay just when it should go: it stays in the list, and goes later.
static void HeldByAnother() {
    const auto folder = Empty();
    const Limits one{1, 1000000};
    const auto a = Save(folder, "aaaa", kNoon, one);
#ifdef _WIN32
    const HANDLE held = CreateFileW(a.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    Expect(held != INVALID_HANDLE_VALUE, "the test can't hold the file");
#else
    fs::permissions(a, fs::perms::none);
    if (std::ifstream(a).is_open()) return; // root reads everything
#endif
    const auto b = Save(folder, "bbbb", kNoon + 1, one);
    Expect(fs::exists(a) && fs::exists(b), "a file that is held, or the newest, went");
#ifdef _WIN32
    CloseHandle(held);
#else
    fs::permissions(a, fs::perms::owner_all);
#endif
    const auto c = Save(folder, "cccc", kNoon + 2, one);
    Expect(!fs::exists(a) && !fs::exists(b) && Read(c) == "cccc", "a file that was held once stays for ever");
}

int main() {
    base = fs::temp_directory_path() / ("sloppi-keep-test-" + std::to_string(std::random_device{}()));
    fs::create_directories(base);
    Expect(Limits{}.files == 200 && Limits{}.bytes == 104857600, "the limits are not those that the guide names");
    Naming();
    OldestGo();
    PlayersFiles();
    AStrangeList();
    HeldByAnother();
    std::error_code ec;
    fs::remove_all(base, ec);
    if (!failures) std::printf("replay keep tests passed\n");
    return failures != 0;
}
