/* test_remix_patch.cpp - making the Remix ROM from the original one (remix_patch.h), with made-up ROMs and a made-up patch.
 *   test_remix_patch                              the tests
 *   test_remix_patch ORIGINAL PATCH OUT SIZE SHA1    the same with real files: makes OUT, whose SHA-1 has to be SHA1 */
#include "remix_patch.h"

#include <cstdlib>
#include <cstring>

#ifndef _WIN32
#include <csignal>
#include <sys/resource.h>
#endif

using namespace remix_patch;
namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); } } while (0)

static void Put(Bytes& out, std::initializer_list<int> v) { for (int b : v) out.push_back(uint8_t(b)); }
static void Put(Bytes& out, const Bytes& v) { out.insert(out.end(), v.begin(), v.end()); }
static void Copy(Bytes& out, const Bytes& from, size_t at, size_t n) { out.insert(out.end(), from.begin() + at, from.begin() + at + n); }
static void Number(Bytes& out, uint32_t v) {
    for (int shift = 28; shift > 0; shift -= 7) if (v >> shift) out.push_back(uint8_t(0x80 | ((v >> shift) & 0x7F)));
    out.push_back(uint8_t(v & 0x7F));
}
static Bytes Text(const char* s) { return Bytes(s, s + std::strlen(s)); }

static Bytes Window(int segment, int start, uint32_t size, const Bytes& data, const Bytes& codes, const Bytes& addrs, bool checksum) {
    Bytes delta, out;
    Number(delta, size);
    Put(delta, { 0 });
    Number(delta, uint32_t(data.size())); Number(delta, uint32_t(codes.size())); Number(delta, uint32_t(addrs.size()));
    if (checksum) Put(delta, { 1, 2, 3, 4 });
    Put(delta, data); Put(delta, codes); Put(delta, addrs);
    Put(out, { (segment ? 1 : 0) | (checksum ? 4 : 0) });
    if (segment) { Number(out, uint32_t(segment)); Number(out, uint32_t(start)); }
    Number(out, uint32_t(delta.size()));
    Put(out, delta);
    return out;
}

static Bytes Original() {
    Bytes d = { 0x80, 0x37, 0x12, 0x40 };
    uint32_t x = 12345;
    while (d.size() < 4096) { x = x * 1103515245u + 12345u; d.push_back(uint8_t(x >> 16)); }
    return d;
}

/* A patch with every kind of instruction and address, and what it makes. */
static Bytes Patch(const Bytes& s, Bytes& made) {
    Bytes data, codes, addrs, t;
    Put(codes, { 4 }); Put(data, Text("abc")); Put(t, Text("abc"));                             /* add 3 */
    Put(codes, { 0, 10 }); Put(data, Text("z")); t.insert(t.end(), 10, 'z');                    /* run */
    Put(codes, { 19, 40 }); Number(addrs, 500); Copy(t, s, 600, 40);                            /* copy, plain address */
    Put(codes, { 51, 20 }); Number(addrs, 7); Copy(t, s, 607, 20);                              /* near the first one */
    Put(codes, { 131, 20 }); Put(addrs, { 500 % 256 }); Copy(t, s, 600, 20);                    /* the same as the first one */
    Put(codes, { 35, 9 }); Number(addrs, 2);                                                    /* 2 back, over its own end */
    for (int i = 0; i < 9; i++) t.push_back(t[t.size() - 2]);
    Put(codes, { 19, 25 }); Number(addrs, 990); Copy(t, s, 1090, 10); { const Bytes w = t; Copy(t, w, 0, 15); } /* source, then window */
    Put(codes, { 163 }); Put(data, Text("Q")); Number(addrs, 0); Put(t, Text("Q")); Copy(t, s, 100, 4);  /* add and copy in one */
    Put(codes, { 247 }); Number(addrs, 1); Put(data, Text("!")); Copy(t, s, 101, 4); Put(t, Text("!"));  /* copy and add in one */
    Bytes patch = { 0xD6, 0xC3, 0xC4, 0, 4, 5, 'n', 'a', 'm', 'e', 's' };
    Put(patch, Window(1000, 100, uint32_t(t.size()), data, codes, addrs, true));
    Put(patch, Window(0, 0, 3, Text("end"), { 1, 3 }, {}, false));
    made = t;
    Put(made, Text("end"));
    return patch;
}

static void WriteFile(const fs::path& path, const Bytes& d) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    f.write(reinterpret_cast<const char*>(d.data()), std::streamsize(d.size()));
}

static void TestSha1() {
    CHECK(Sha1(Text("abc")) == "a9993e364706816aba3e25717850c26c9cd0d89d");
    CHECK(Sha1({}) == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
    CHECK(Sha1(Bytes(1000000, 'a')) == "34aa973cd4c4daa4f61eeb2bdbad27316534016f");
    CHECK(Sha256({}) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(Sha256(Text("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(Sha256(Text("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")) == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    CHECK(Sha256(Bytes(1000000, 'a')) == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
}

static void TestApply() {
    const Bytes s = Original();
    Bytes want, out;
    const Bytes patch = Patch(s, want);
    CHECK(Apply(s, patch, want.size(), out) == Result::Ok);
    CHECK(out == want);
    CHECK(Apply(s, patch, want.size() - 1, out) == Result::Damaged); /* never more than the limit */
    CHECK(Apply({}, patch, want.size(), out) == Result::Damaged);
    CHECK(Apply(s, {}, 100, out) == Result::Damaged);

    /* Cut off anywhere: never the whole result. (Cut between two windows it is a whole patch, for a shorter file.) */
    for (size_t n = 0; n < patch.size(); n++) {
        const Result r = Apply(s, Bytes(patch.begin(), patch.begin() + n), want.size(), out);
        CHECK(r != Result::Ok || out.size() < want.size());
    }
    /* Any byte changed to anything: it ends, stays below the limit, and (under the sanitizer) reads and writes nothing it shouldn't. */
    for (size_t i = 0; i < patch.size(); i++) {
        Bytes bad = patch;
        for (int v = 0; v < 256; v++) {
            bad[i] = uint8_t(v);
            Apply(s, bad, want.size(), out);
            CHECK(out.size() <= want.size());
        }
    }

    Bytes packed = patch;
    packed[4] = 1; /* xdelta3 -S lzma or djw */
    CHECK(Apply(s, packed, want.size(), out) == Result::Unsupported);
    const Bytes head = { 0xD6, 0xC3, 0xC4, 0, 0 };
    Bytes p = head;
    Put(p, Window(0, 0, 0xFFFFFFFF, {}, { 0, 0x8F, 0xFF, 0xFF, 0xFF, 0x7F }, {}, false)); /* wants 4 GB */
    CHECK(Apply(s, p, 1000, out) == Result::Damaged);
    p = head;
    Put(p, Window(100, 4000, 4, {}, { 20 }, { 0 }, false)); /* past the end of the source */
    CHECK(Apply(s, p, 1000, out) == Result::Damaged);
    p = head;
    Put(p, Window(100, 0, 4, {}, { 20 }, { 100 }, false)); /* copies what isn't written yet */
    CHECK(Apply(s, p, 1000, out) == Result::Damaged);
    p = head;
    Put(p, Window(100, 0, 4, {}, { 36 }, { 101 }, false)); /* further back than the start */
    CHECK(Apply(s, p, 1000, out) == Result::Damaged);
}

static void TestMakeRom() {
    const fs::path dir = fs::temp_directory_path() / ("remix-patch-test-" + std::to_string(std::rand()) + std::to_string(size_t(&failures)));
    fs::create_directories(dir);
    const fs::path rom = dir / "rom", out = dir / "made.z64";
    const Bytes s = Original();
    Bytes want, got;
    Bytes patch = Patch(s, want);
    const std::string from = Sha1(s), to = Sha1(want);
    auto make = [&](const fs::path& target) { return MakeRemixRom(rom, from.c_str(), patch, target, want.size(), to.c_str()); };
    auto says = [](const std::string& message, const char* words) { return message.find(words) != std::string::npos; };

    CHECK(says(make(out), "Could not read that ROM"));
    WriteFile(rom, s);
    fs::resize_file(rom, kMaxFile + 1); /* too large to be a ROM: not even read */
    CHECK(says(make(out), "Could not read that ROM"));
    WriteFile(rom, s);
    WriteFile(out, Text("half of a file, from a start that was stopped"));
    CHECK(make(out).empty());
    CHECK(ReadFile(out, got) && got == want);

    Bytes v64 = s, n64 = s; /* the other two byte orders */
    for (size_t i = 0; i < s.size(); i++) { v64[i] = s[i ^ 1]; n64[i] = s[i ^ 3]; }
    for (const Bytes& order : { v64, n64 }) {
        fs::remove(out);
        WriteFile(rom, order);
        CHECK(make(out).empty());
        CHECK(ReadFile(out, got) && got == want);
    }

    Bytes other = s;
    other[2000] ^= 1;
    WriteFile(rom, other);
    CHECK(says(make(out), "not the original"));
    CHECK(!fs::exists(out)); /* also not the one that was there */
    WriteFile(rom, s);

    /* One wrong bit anywhere in the patch: either it still makes the same ROM (the names, the checksum), or there is a message and no file. */
    int refused = 0;
    const Bytes right = patch;
    for (size_t i = 0; i < right.size(); i++) {
        patch = right;
        patch[i] ^= 0x10;
        const std::string message = make(out);
        if (message.empty()) { CHECK(ReadFile(out, got) && got == want); }
        else { refused++; CHECK(says(message, "damaged") && !fs::exists(out)); }
    }
    CHECK(refused > int(patch.size()) / 2);
    patch = Bytes(right.begin(), right.end() - 1);
    CHECK(says(make(out), "damaged"));
    patch = right;


    CHECK(says(make(dir / "no such folder" / "x"), "Could not write"));
#ifndef _WIN32
    /* A full disk: no file may grow past 100 bytes. */
    std::signal(SIGXFSZ, SIG_IGN);
    rlimit before{}, small{};
    getrlimit(RLIMIT_FSIZE, &before);
    small = before;
    small.rlim_cur = 100;
    setrlimit(RLIMIT_FSIZE, &small);
    const std::string full = make(out);
    setrlimit(RLIMIT_FSIZE, &before);
    CHECK(says(full, "disk full"));
    CHECK(!fs::exists(out));
#endif
    CHECK(make(out).empty()); /* and afterwards it works again */
    fs::remove_all(dir);
}

int main(int argc, char** argv) {
    if (argc == 6) {
        /* argv[5] is the SHA-1 that the result has to have. The original's own is read from the file: the caller knows which one it gave. */
        Bytes rom, patch;
        if (!ReadFile(argv[1], rom) || !ReadFile(argv[2], patch)) return 2;
        ToZ64(rom);
        const std::string message = MakeRemixRom(argv[1], Sha1(rom).c_str(), patch, argv[3], std::strtoull(argv[4], nullptr, 10), argv[5]);
        std::printf("%s\n", message.empty() ? "ok" : message.c_str());
        return message.empty() ? 0 : 1;
    }
    TestSha1();
    TestApply();
    TestMakeRom();
    std::printf(failures ? "%d failures\n" : "remix_patch: all passed\n", failures);
    return failures ? 1 : 0;
}
