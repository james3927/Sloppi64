/*
 * build_id.h - the ids that say which executable this is. Matchmaking and the handshake compare them, and .slrp files
 * and live streams carry them.
 *
 * SLOPPI_SIM_BUILD_ID=0x........ is for the browser viewer only: the "stamp" id (logged at start-up) of the desktop
 * release whose simulation that engine was checked to reproduce. A desktop build must never claim another build's id,
 * because the id also decides who can play together.
 */
#ifndef PORT_NETPLAY_BUILD_ID_H
#define PORT_NETPLAY_BUILD_ID_H

#include <cstdint>

#if defined(SLOPPI_SIM_BUILD_ID) && !defined(__EMSCRIPTEN__)
#error "SLOPPI_SIM_BUILD_ID is for the browser viewer: a desktop build may not claim another build's id"
#endif

namespace netplay {

/* From the compile time of the file that passes `stamp`. */
inline uint32_t stamp_build_id(const char *stamp) {
#ifdef SLOPPI_SIM_BUILD_ID
    static_assert((SLOPPI_SIM_BUILD_ID) > 0 && (SLOPPI_SIM_BUILD_ID) <= 0xFFFFFFFFLL, "SLOPPI_SIM_BUILD_ID is a u32 id");
    (void)stamp;
    return (uint32_t)(SLOPPI_SIM_BUILD_ID);
#else
    uint32_t h = 2166136261u;
    for (const char *p = stamp; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    return h;
#endif
}

/* The cores' GekkoNet wire formats differ: peers on different cores must not pair, so the RMG-K core has its own id. */
inline uint32_t rmgk_build_id(uint32_t stamp_id) { return (stamp_id ^ 0x524D474Bu) * 16777619u; /* "RMGK" */ }

} // namespace netplay
#endif
