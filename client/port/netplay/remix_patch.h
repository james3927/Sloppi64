/* remix_patch.h - the Smash Remix 2.0.1 ROM, made from the original Super Smash Bros. (US) ROM and the Smash Remix team's patch.
 *
 * first_run.cpp uses this when a player chooses the original ROM. The result has to be the Remix ROM byte for byte, so
 * everything after it is the same as for a player who chose that ROM.
 *
 * The patch is a plain VCDIFF file (RFC 3284), as xdelta3 writes it without its own compression (-S none). Where it comes from,
 * and the check that it is the right one, is in remix_source.h. Here nothing is taken for granted all the same:
 * Every number in the patch is checked before use: a damaged or made-up file gives a message, never a wrong read or write. */
#ifndef SRD_REMIX_PATCH_H
#define SRD_REMIX_PATCH_H

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

namespace remix_patch {

using Bytes = std::vector<uint8_t>;

/* No Nintendo 64 ROM is larger, and neither is the patch. A player can pick any file, also one that doesn't fit into memory. */
inline constexpr uint64_t kMaxFile = 64u << 20;

/* False if the file can't be opened or read to its end, or is larger than kMaxFile. */
inline bool ReadFile(const std::filesystem::path& path, Bytes& out) {
    std::error_code ec;
    const uint64_t size = std::filesystem::file_size(path, ec);
    if (ec || size > kMaxFile) return false;
    std::ifstream f(path, std::ios::binary);
    out.resize(static_cast<size_t>(size));
    f.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(size));
    return f && static_cast<uint64_t>(f.gcount()) == size;
}

/* A ROM in any of the three byte orders -> .z64 order. .v64 swaps each 16-bit pair, .n64 reverses each 32-bit word. */
inline void ToZ64(Bytes& d) {
    if (d.size() < 4) return;
    if (d[0] == 0x37 && d[1] == 0x80) {
        for (size_t i = 0; i + 1 < d.size(); i += 2) std::swap(d[i], d[i + 1]);
    } else if (d[0] == 0x40 && d[1] == 0x12) {
        for (size_t i = 0; i + 3 < d.size(); i += 4) {
            std::swap(d[i], d[i + 3]);
            std::swap(d[i + 1], d[i + 2]);
        }
    }
}

inline std::string Sha1(Bytes d) {
    uint32_t h[5] = { 0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u };
    const uint64_t bits = static_cast<uint64_t>(d.size()) * 8u;
    d.push_back(0x80);
    while (d.size() % 64 != 56) d.push_back(0);
    for (int i = 7; i >= 0; i--) d.push_back(static_cast<uint8_t>(bits >> (i * 8)));
    auto rol = [](uint32_t v, int n) { return (v << n) | (v >> (32 - n)); };
    for (size_t off = 0; off < d.size(); off += 64) {
        uint32_t w[80];
        for (int i = 0; i < 16; i++) {
            w[i] = (uint32_t(d[off + 4 * i]) << 24) | (uint32_t(d[off + 4 * i + 1]) << 16) |
                   (uint32_t(d[off + 4 * i + 2]) << 8) | uint32_t(d[off + 4 * i + 3]);
        }
        for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], e4 = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t fn, k;
            if (i < 20) { fn = (b & c) | (~b & e4); k = 0x5A827999u; }
            else if (i < 40) { fn = b ^ c ^ e4; k = 0x6ED9EBA1u; }
            else if (i < 60) { fn = (b & c) | (b & e4) | (c & e4); k = 0x8F1BBCDCu; }
            else { fn = b ^ c ^ e4; k = 0xCA62C1D6u; }
            const uint32_t t = rol(a, 5) + fn + e + k + w[i];
            e = e4; e4 = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += e4; h[4] += e;
    }
    char out[41];
    std::snprintf(out, sizeof(out), "%08x%08x%08x%08x%08x", h[0], h[1], h[2], h[3], h[4]);
    return out;
}

/* In hex, like Sha1. */
inline std::string Sha256(const Bytes& d) {
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be,
        0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa,
        0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85,
        0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f,
        0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2 };
    uint32_t h[8] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
    auto ror = [](uint32_t v, int n) { return (v >> n) | (v << (32 - n)); };
    auto block = [&](const uint8_t* p) {
        uint32_t w[64], v[8];
        for (int i = 0; i < 16; i++) w[i] = uint32_t(p[4 * i]) << 24 | uint32_t(p[4 * i + 1]) << 16 | uint32_t(p[4 * i + 2]) << 8 | p[4 * i + 3];
        for (int i = 16; i < 64; i++) {
            const uint32_t a = w[i - 15], b = w[i - 2];
            w[i] = w[i - 16] + (ror(a, 7) ^ ror(a, 18) ^ (a >> 3)) + w[i - 7] + (ror(b, 17) ^ ror(b, 19) ^ (b >> 10));
        }
        std::copy(h, h + 8, v);
        for (int i = 0; i < 64; i++) {
            const uint32_t t1 = v[7] + (ror(v[4], 6) ^ ror(v[4], 11) ^ ror(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + k[i] + w[i];
            const uint32_t t2 = (ror(v[0], 2) ^ ror(v[0], 13) ^ ror(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
            std::copy_backward(v, v + 7, v + 8);
            v[4] += t1;
            v[0] = t1 + t2;
        }
        for (int i = 0; i < 8; i++) h[i] += v[i];
    };
    const size_t whole = d.size() / 64 * 64;
    for (size_t at = 0; at < whole; at += 64) block(d.data() + at);
    Bytes end(d.begin() + static_cast<std::ptrdiff_t>(whole), d.end());
    end.push_back(0x80);
    while (end.size() % 64 != 56) end.push_back(0);
    for (int i = 7; i >= 0; i--) end.push_back(static_cast<uint8_t>(uint64_t(d.size()) * 8 >> (i * 8)));
    for (size_t at = 0; at < end.size(); at += 64) block(end.data() + at);
    char out[65];
    for (int i = 0; i < 8; i++) std::snprintf(out + 8 * i, 9, "%08x", h[i]);
    return out;
}

namespace detail {

/* A part of the patch, read from front to back. After a read past its end `ok` stays false and everything reads as 0. */
struct Reader {
    const uint8_t* at;
    size_t left;
    bool ok = true;

    uint8_t Byte() {
        if (left == 0) { ok = false; return 0; }
        left--;
        return *at++;
    }
    uint64_t Number() { /* 7 bits a byte, highest first; 5 bytes hold any 32-bit number */
        uint64_t v = 0;
        for (int i = 0; i < 5; i++) {
            const uint8_t b = Byte();
            v = (v << 7) | (b & 0x7F);
            if (!(b & 0x80)) return v;
        }
        ok = false;
        return 0;
    }
    Reader Part(uint64_t size) {
        if (size > left) { ok = false; size = 0; }
        Reader part{ at, static_cast<size_t>(size) };
        at += size;
        left -= static_cast<size_t>(size);
        return part;
    }
};

enum Op : uint8_t { kNoop, kAdd, kRun, kCopy };
struct Half { Op op; uint8_t size, mode; };
struct Code { Half half[2]; };

/* The default code table, RFC 3284 section 5.6. */
inline std::vector<Code> CodeTable() {
    std::vector<Code> t;
    const Half none{ kNoop, 0, 0 };
    auto u8 = [](int v) { return static_cast<uint8_t>(v); };
    t.push_back({ { { kRun, 0, 0 }, none } });
    for (int size = 0; size <= 17; size++) t.push_back({ { { kAdd, u8(size), 0 }, none } });
    for (int mode = 0; mode <= 8; mode++) {
        t.push_back({ { { kCopy, 0, u8(mode) }, none } });
        for (int size = 4; size <= 18; size++) t.push_back({ { { kCopy, u8(size), u8(mode) }, none } });
    }
    for (int mode = 0; mode <= 8; mode++)
        for (int add = 1; add <= 4; add++)
            for (int copy = 4; copy <= (mode < 6 ? 6 : 4); copy++)
                t.push_back({ { { kAdd, u8(add), 0 }, { kCopy, u8(copy), u8(mode) } } });
    for (int mode = 0; mode <= 8; mode++) t.push_back({ { { kCopy, 4, u8(mode) }, { kAdd, 1, 0 } } });
    return t;
}

} // namespace detail

enum class Result { Ok, Damaged, Unsupported };

/* Applies `patch` to `source`. Never makes more than `limit` bytes, whatever the patch says. */
inline Result Apply(const Bytes& source, const Bytes& patch, size_t limit, Bytes& out) {
    using namespace detail;
    static const std::vector<Code> table = CodeTable();
    out.clear();
    Reader in{ patch.data(), patch.size() };
    if (in.Byte() != 0xD6 || in.Byte() != 0xC3 || in.Byte() != 0xC4) return Result::Damaged;
    if (in.Byte() != 0) return Result::Unsupported;
    const uint8_t header = in.Byte();
    if (header & ~0x04) return Result::Unsupported; /* 1: xdelta3's own compression, 2: another code table */
    if (header & 0x04) in.Part(in.Number());        /* xdelta3's note with the file names */
    out.reserve(limit);

    while (in.ok && in.left > 0) {
        const uint8_t window = in.Byte();
        if (window & ~0x05) return Result::Unsupported; /* 1: copies from the source, 4: has a checksum; 2 is never written */
        uint64_t segment = 0, start = 0;
        if (window & 0x01) {
            segment = in.Number();
            start = in.Number();
            if (start > source.size() || segment > source.size() - start) return Result::Damaged;
        }
        Reader delta = in.Part(in.Number());
        const uint64_t size = delta.Number();
        if (size > limit - out.size()) return Result::Damaged;
        if (delta.Byte() != 0) return Result::Unsupported; /* compressed parts */
        const uint64_t dataSize = delta.Number(), codeSize = delta.Number(), addrSize = delta.Number();
        if (window & 0x04) delta.Part(4); /* of this window; the caller checks the whole result, which says more */
        Reader data = delta.Part(dataSize), codes = delta.Part(codeSize), addrs = delta.Part(addrSize);
        if (!in.ok || !delta.ok || delta.left != 0) return Result::Damaged;

        const size_t base = out.size();
        uint64_t nearAt[4] = {}, same[3 * 256] = {};
        int nextNear = 0;
        while (codes.left > 0) {
            const Code& code = table[codes.Byte()];
            for (const Half& h : code.half) {
                if (h.op == kNoop) continue;
                const uint64_t n = h.size ? h.size : codes.Number();
                const uint64_t made = out.size() - base;
                if (!codes.ok || n > size - made) return Result::Damaged;
                if (h.op == kAdd) {
                    const Reader bytes = data.Part(n);
                    if (!data.ok) return Result::Damaged;
                    out.insert(out.end(), bytes.at, bytes.at + n);
                } else if (h.op == kRun) {
                    out.insert(out.end(), static_cast<size_t>(n), data.Byte());
                } else {
                    const uint64_t here = segment + made;
                    uint64_t addr;
                    if (h.mode >= 6) {
                        addr = same[(h.mode - 6) * 256 + addrs.Byte()];
                    } else {
                        addr = addrs.Number();
                        if (h.mode == 1) addr = here - addr; /* too far back wraps around, and the next check refuses it */
                        else if (h.mode >= 2) addr += nearAt[h.mode - 2];
                    }
                    if (!addrs.ok || addr >= here) return Result::Damaged;
                    nearAt[nextNear] = addr;
                    nextNear = (nextNear + 1) % 4;
                    same[addr % (3 * 256)] = addr;
                    /* First what lies in the source, then what lies in this window. That may overlap its own end. */
                    const uint64_t fromSource = addr < segment ? std::min(n, segment - addr) : 0;
                    if (fromSource) {
                        const uint8_t* p = source.data() + start + addr;
                        out.insert(out.end(), p, p + fromSource);
                    }
                    size_t from = base + static_cast<size_t>(addr < segment ? 0 : addr - segment);
                    for (uint64_t i = fromSource; i < n; i++) out.push_back(out[from++]);
                }
            }
        }
        if (!data.ok || data.left || addrs.left || out.size() - base != size) return Result::Damaged;
    }
    return in.ok ? Result::Ok : Result::Damaged;
}

/* Makes the Remix ROM at `target` from the player's original ROM. Returns nothing on success, otherwise a message for the player,
 * and then there is no file at `target`. An older, half-written file there is replaced. */
inline std::string MakeRemixRom(const std::filesystem::path& original, const char* originalSha1, const Bytes& patch,
                                const std::filesystem::path& target, size_t remixSize, const char* remixSha1) {
    std::error_code ec;
    std::filesystem::remove(target, ec);
    Bytes rom, made;
    if (!ReadFile(original, rom)) return "Could not read that ROM.";
    ToZ64(rom);
    if (Sha1(rom) != originalSha1) return "That is not the original Super Smash Bros. (US) ROM.";
    if (Apply(rom, patch, remixSize, made) != Result::Ok || made.size() != remixSize || Sha1(made) != remixSha1) {
        return "The Remix patch is damaged, or it is not the one for Smash Remix 2.0.1. Your ROM is fine.";
    }
    std::ofstream f(target, std::ios::binary | std::ios::trunc);
    f.write(reinterpret_cast<const char*>(made.data()), static_cast<std::streamsize>(made.size()));
    f.close();
    if (!f) {
        std::filesystem::remove(target, ec);
        return "Could not write the game's files. Is the disk full? About " + std::to_string((remixSize >> 20) * 4) +
               " MB of free space is enough.";
    }
    return {};
}

} // namespace remix_patch

#endif
