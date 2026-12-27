/* Sloppi64 brand sprites (see sloppi_brand.h). Sprite and Bitmap layout as in port/css_icons/port_css_stage_assets.cpp:
 * RGBA16 big-endian pixels, split into strips of 16 rows so each strip fits texture memory. */
#include "sloppi_brand.h"
#include "sloppi_brand_data.h"

#include "../bridge/lbreloc_byteswap.h"
#include "../resource/RelocPointerTable.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>

extern "C" void gfxRegisterTrustedLowVARange(const void *base, size_t size);

namespace {

constexpr uint8_t kFmtRGBA16 = 0; /* G_IM_FMT_RGBA */
constexpr uint8_t kSiz16b = 2;    /* G_IM_SIZ_16b */
constexpr int kStripRows = 16;

void put_s16(uint8_t *b, unsigned off, int16_t v) {
    uint16_t u;
    std::memcpy(&u, &v, 2);
    b[off] = (uint8_t)(u & 0xFF);
    b[off + 1] = (uint8_t)(u >> 8);
}
void put_u16(uint8_t *b, unsigned off, uint16_t v) {
    b[off] = (uint8_t)(v & 0xFF);
    b[off + 1] = (uint8_t)(v >> 8);
}
void put_u32(uint8_t *b, unsigned off, uint32_t v) {
    for (int i = 0; i < 4; ++i) b[off + i] = (uint8_t)(v >> (8 * i));
}
void put_f32(uint8_t *b, unsigned off, float v) {
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    put_u32(b, off, bits);
}

struct Built {
    void *sprite = nullptr;
    void *bitmaps = nullptr;
    void **strips = nullptr;
    int nbitmaps = 0;
};

/* A Sprite over a copy of `pixels` (w x h RGBA16 BE, h a multiple of kStripRows or smaller than it). */
Built build(const uint8_t *pixels, int w, int h) {
    const int rows = (h < kStripRows) ? h : kStripRows;
    const int nbitmaps = (h + rows - 1) / rows;
    const size_t bytes = (size_t)w * (size_t)h * 2;
    uint8_t *buf = static_cast<uint8_t *>(std::malloc(bytes));
    uint8_t *sp = static_cast<uint8_t *>(std::calloc(1, 68));
    uint8_t *bm = static_cast<uint8_t *>(std::calloc((size_t)nbitmaps, 16));
    void **ptrs = static_cast<void **>(std::malloc((size_t)nbitmaps * sizeof(void *)));
    if (!buf || !sp || !bm || !ptrs) {
        std::free(buf); std::free(sp); std::free(bm); std::free(ptrs);
        return Built{};
    }
    std::memcpy(buf, pixels, bytes);
    for (int i = 0; i < nbitmaps; ++i) {
        uint8_t *strip = buf + (size_t)i * (size_t)w * rows * 2;
        uint8_t *b = bm + i * 16;
        put_s16(b, 0x00, (int16_t)w);
        put_s16(b, 0x02, (int16_t)w);
        put_u32(b, 0x08, portRelocRegisterPointer(strip));
        put_s16(b, 0x0C, (int16_t)rows);
        ptrs[i] = strip;
    }
    put_s16(sp, 0x04, (int16_t)w);
    put_s16(sp, 0x06, (int16_t)h);
    put_f32(sp, 0x08, 1.0f);
    put_f32(sp, 0x0C, 1.0f);
    sp[0x18] = sp[0x19] = sp[0x1A] = sp[0x1B] = 0xFF;
    put_u32(sp, 0x20, portRelocRegisterPointer(nullptr));
    put_s16(sp, 0x26, 1);
    put_s16(sp, 0x28, (int16_t)nbitmaps);
    put_s16(sp, 0x2A, (int16_t)h);
    put_s16(sp, 0x2C, (int16_t)rows);
    put_s16(sp, 0x2E, (int16_t)rows);
    sp[0x30] = kFmtRGBA16;
    sp[0x31] = kSiz16b;
    put_u32(sp, 0x34, portRelocRegisterPointer(bm));
    put_u32(sp, 0x38, portRelocRegisterPointer(nullptr));
    put_u32(sp, 0x3C, portRelocRegisterPointer(nullptr));
    (void)put_u16;
    gfxRegisterTrustedLowVARange(buf, bytes); /* heap pixels may sit below the renderer's low-VA guard */
    return Built{ sp, bm, ptrs, nbitmaps };
}

std::mutex g_mu;
Built g_sprites[SLOPPI_BRAND_COUNT];

} // namespace

extern "C" void *sloppi_brand_sprite(int which) {
    std::lock_guard<std::mutex> lk(g_mu);
    if (which < 0 || which >= SLOPPI_BRAND_COUNT) return nullptr;
    Built &b = g_sprites[which];
    if (!b.sprite) {
        switch (which) {
        case SLOPPI_BRAND_WORDMARK:
            b = build(kSloppiBrandWordmark, SLOPPI_BRAND_WORDMARK_W, SLOPPI_BRAND_WORDMARK_H);
            break;
        case SLOPPI_BRAND_MASCOT:
            b = build(kSloppiBrandMascot, SLOPPI_BRAND_MASCOT_W, SLOPPI_BRAND_MASCOT_H);
            break;
        case SLOPPI_BRAND_BRACKET:
            b = build(kSloppiBrandBracket, SLOPPI_BRAND_BRACKET_W, SLOPPI_BRAND_BRACKET_H);
            break;
        case SLOPPI_BRAND_BRACKET_DARK:
            b = build(kSloppiBrandBracketDark, SLOPPI_BRAND_BRACKET_DARK_W, SLOPPI_BRAND_BRACKET_DARK_H);
            break;
        case SLOPPI_BRAND_REPLAY:
            b = build(kSloppiBrandReplay, SLOPPI_BRAND_REPLAY_W, SLOPPI_BRAND_REPLAY_H);
            break;
        default:
            b = build(kSloppiBrandReplayDark, SLOPPI_BRAND_REPLAY_DARK_W, SLOPPI_BRAND_REPLAY_DARK_H);
            break;
        }
        if (!b.sprite) return nullptr;
    }
    /* Every call: scene changes clear the fixup tracking that keeps the game from byte-swapping these again. */
    portMarkSyntheticSprite(b.sprite, b.bitmaps, (unsigned int)b.nbitmaps, b.strips);
    return b.sprite;
}
