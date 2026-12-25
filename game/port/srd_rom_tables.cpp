// Fills the original game's data tables from the player's ROM.
//
// The build empties these tables in the source it downloads (game/romdata.py), so the program holds none of their numbers. At
// start-up, before anything reads them, srdRomTablesLoad() takes two blocks of the player's ROM from the archive that set-up made
// (yamls/remix/remix.yml) and copies each table into place. Tables inside functions are filled when the function runs.
#include "srd_rom_tables.h"
#include "srd_rom_layout.h"
#include "port_log.h"

#include <ship/Context.h>
#include <ship/resource/ResourceManager.h>
#include <ship/resource/type/Blob.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>

extern "C" void srdRomTablesFill(void); // srd_rom_tables_fill.c, written by the build

namespace {

struct Block {
    const char *path;
    uint32_t address; // of its first byte
    std::shared_ptr<Ship::Blob> blob;
};

// The program and data of the original game, at their place in the ROM file, and Smash Remix's additions, at their place in memory.
Block sBlocks[] = {{"__OTR__remix/base_data", 0x00001000u, nullptr}, {"__OTR__remix/ram_image", 0x80400000u, nullptr}};

[[noreturn]] void Fail(const char *what, uint32_t address) {
    port_log("SSB64: ROM tables: %s at 0x%08X\n", what, address);
    port_log_flush();
    std::abort();
}

} // namespace

extern "C" void srdRomTable(void *table, unsigned int address, const char *layout) {
    for (const Block &block : sBlocks) {
        if (!block.blob || address < block.address || address - block.address >= block.blob->Data.size()) continue;
        const size_t start = address - block.address;
        if (const char *wrong = srd::CopyTable(table, block.blob->Data.data() + start, block.blob->Data.size() - start, layout)) Fail(wrong, address);
        return;
    }
    Fail("no ROM data", address);
}

extern "C" int srdRomTablesLoad(void) {
    auto context = Ship::Context::GetInstance();
    for (Block &block : sBlocks) {
        block.blob = std::dynamic_pointer_cast<Ship::Blob>(context->GetResourceManager()->LoadResource(block.path));
        if (!block.blob || block.blob->Data.empty()) {
            port_log("SSB64: ROM tables: %s is not in the game archive\n", block.path);
            return 0;
        }
    }
    srdRomTablesFill();
    port_log("SSB64: ROM tables filled\n");
    return 1;
}
