#pragma once
// Copies numbers as the N64 stored them (big-endian, 4-byte pointers) into a table as the PC's compiler lays it out. The letters are
// explained in game/romdata.py.

#include <cstddef>
#include <cstdint>
#include <cstdlib>

namespace srd {

struct TableCopy {
    const uint8_t *rom;
    size_t romSize;
    uint8_t *table;
    size_t romAt = 0, at = 0;
    const char *wrong = nullptr;

    void Align(size_t size, size_t from) {
        at = (at + size - 1) / size * size;
        romAt = (romAt + from - 1) / from * from;
    }

    // One value: `size` bytes in the table from `from` bytes of the ROM, or only a step over it.
    void Value(size_t size, size_t from, bool write, bool sign = false) {
        Align(size, from);
        if (write && romAt + from > romSize) {
            wrong = "table outside the ROM data";
        } else if (write) {
            uint64_t value = 0;
            for (size_t i = 0; i < from; ++i) value = value << 8 | rom[romAt + i];
            if (sign && (value >> (8 * from - 1) & 1)) value |= ~uint64_t(0) << (8 * from);
            for (size_t i = 0; i < size; ++i) table[at + i] = static_cast<uint8_t>(value >> (8 * i));
        }
        at += size;
        romAt += from;
    }

    // Reads the layout up to its end or to the bracket that closes this part of it.
    const char *Run(const char *p) {
        while (*p && *p != ')' && !wrong) {
            unsigned long count = 1;
            if (*p >= '0' && *p <= '9') {
                char *end;
                count = std::strtoul(p, &end, 10);
                p = end;
            }
            if (*p == '(') {
                const char *after = p;
                for (; count && !wrong; --count) after = Run(p + 1);
                if (*after != ')') wrong = wrong ? wrong : "bad layout";
                else p = after + 1;
                continue;
            }
            const bool write = *p >= 'a'; // a capital is stepped over
            for (; count && !wrong; --count) {
                switch (*p | 0x20) {
                case 'a': Value(1, 1, write); break;
                case 'b': Value(2, 2, write); break;
                case 'c': Value(4, 4, write); break;
                case 'd': Value(8, 4, write); break;
                case 's': Value(8, 4, write, true); break;
                case 'h': Value(2, 4, write); break;
                case 'k': Value(4, 2, write); break;
                case 'l': Value(4, 1, write); break;
                case 'p': Value(8, 4, false); break; // a pointer stays what the source made it
                case 'x': Align(2, 2); break;
                case 'y': Align(4, 4); break;
                case 'z': Align(8, 4); break;
                default: wrong = "bad layout";
                }
            }
            ++p;
        }
        return p;
    }
};

// Nothing, or what is wrong.
inline const char *CopyTable(void *table, const uint8_t *rom, size_t romSize, const char *layout) {
    TableCopy copy{rom, romSize, static_cast<uint8_t *>(table)};
    const char *end = copy.Run(layout);
    return copy.wrong ? copy.wrong : *end ? "bad layout" : nullptr;
}

} // namespace srd
