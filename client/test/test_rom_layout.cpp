// How numbers get from the ROM's layout to the PC's (game/port/srd_rom_layout.h). The bytes are made up.
#include "srd_rom_layout.h"

#include <cstdio>
#include <cstring>
#include <initializer_list>

static int failures = 0;
static void Expect(bool ok, const char *what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failures;
}

int main() {
    uint8_t rom[64];
    for (int i = 0; i < 64; ++i) rom[i] = uint8_t(0x81 + i);
    auto copy = [&](void *table, const char *layout, size_t size = sizeof(rom)) { return srd::CopyTable(table, rom, size, layout); };

    uint8_t bytes[4] = {};
    Expect(!copy(bytes, "4a") && bytes[0] == 0x81 && bytes[3] == 0x84, "bytes");
    uint16_t halves[2] = {};
    Expect(!copy(halves, "2b") && halves[0] == 0x8182 && halves[1] == 0x8384, "halfwords");
    float number = 0;
    const uint8_t minus_two[4] = {0xC0, 0, 0, 0};
    Expect(!srd::CopyTable(&number, minus_two, 4, "c") && number == -2.0f, "a float");
    uint64_t wide[2] = {};
    Expect(!copy(wide, "ds") && wide[0] == 0x81828384u && wide[1] == 0xFFFFFFFF85868788u, "words widened without and with their sign");
    uint16_t narrow[2] = {};
    Expect(!copy(narrow, "2h") && narrow[0] == 0x8384 && narrow[1] == 0x8788, "halfwords from words");
    int32_t from_halves[2] = {};
    Expect(!copy(from_halves, "2k") && from_halves[0] == 0x8182 && from_halves[1] == 0x8384, "words from halfwords");
    int32_t from_bytes[2] = {};
    Expect(!copy(from_bytes, "2l") && from_bytes[0] == 0x81 && from_bytes[1] == 0x82, "words from bytes");

    // On the N64 this is 12 bytes: a byte, a word, a pointer. On the PC it is 16, and the pointer keeps its value.
    struct Row { uint8_t kind; uint32_t value; const char *name; } table[3] = {{1, 1, "a"}, {2, 2, "b"}, {3, 3, "c"}};
    Expect(!copy(table, "2(acP)"), "structs");
    Expect(table[0].kind == 0x81 && table[0].value == 0x85868788 && !std::strcmp(table[0].name, "a"), "the first struct");
    Expect(table[1].kind == 0x8D && table[1].value == 0x91929394 && !std::strcmp(table[1].name, "b"), "the second struct");
    Expect(table[2].kind == 3 && table[2].value == 3, "the struct after the last");
    struct Tail { uint32_t value; uint8_t kind; } tails[2] = {}; // three bytes to skip at the end of each
    Expect(!copy(tails, "2(cay)") && tails[1].value == 0x898A8B8C && tails[1].kind == 0x8D, "padding at the end of a struct");
    uint32_t kept[3] = {7, 7, 7};
    Expect(!copy(kept, "cCc") && kept[0] == 0x81828384 && kept[1] == 7 && kept[2] == 0x898A8B8C, "a value that stays");
    uint16_t nested[6] = {};
    Expect(!copy(nested, "2(b2(b))") && nested[5] == 0x8B8C, "brackets in brackets");

    uint32_t whole[2] = {9, 9};
    Expect(!copy(whole, "2c", 8) && copy(whole, "2c", 7) && copy(whole, "c", 0), "the end of the ROM data");
    whole[1] = 9;
    Expect(copy(whole, "2c", 6) && whole[1] == 9, "nothing is written past it");
    for (const char *bad : {"q", "2", "(c", "c)", "2(cq)", "c c"}) Expect(copy(whole, bad) != nullptr, bad);
    if (!failures) std::printf("layout tests passed\n");
    return failures != 0;
}
