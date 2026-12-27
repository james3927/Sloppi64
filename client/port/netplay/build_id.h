/*
 * build_id.h - the two ids of an executable: which fight it calculates, and which program it is.
 *
 * The play id says which fight it calculates. Matchmaking and the handshake compare it, and .slrp files, live streams
 * and match reports carry it. The code calls it the build id, as it did when there was only one.
 * The exact id says which executable it is: for the title screen, the log, and files that only this build may reuse.
 * On a desktop build the two are equal, unless it is a Linux build with
 *
 * SLOPPI_PLAY_ID=0x........: it takes over the play id ("stamp" in the start-up line) of the Windows release that it
 * calculates like, so the two can meet. Use it only if both programs, played with the same recordings, gave the same
 * checksums in every step: if they differ anywhere, the players see two different fights and the match counts for nobody.
 *
 * SLOPPI_SIM_BUILD_ID=0x........ is for the browser viewer only: the play id ("stamp" in the start-up line) of the
 * desktop release whose simulation that engine was checked to reproduce. A desktop build may not use it: the id also
 * decides who can play together, and the browser's check is not the proof that this needs.
 */
#ifndef PORT_NETPLAY_BUILD_ID_H
#define PORT_NETPLAY_BUILD_ID_H

#include <cstdint>

#if defined(SLOPPI_SIM_BUILD_ID) && !defined(__EMSCRIPTEN__)
#error "SLOPPI_SIM_BUILD_ID is for the browser viewer: a desktop build may not claim another build's id"
#endif
#if defined(SLOPPI_PLAY_ID) && !(defined(__linux__) && defined(__x86_64__))
#error "SLOPPI_PLAY_ID is for the Linux build on x86-64: no other build was shown to calculate the same fight as the Windows release"
#endif

namespace netplay {

/* The exact id, from the compile time of the file that passes `stamp`. */
inline uint32_t exact_stamp_id(const char *stamp) {
    uint32_t h = 2166136261u;
    for (const char *p = stamp; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    return h;
}

/* The play id. */
inline uint32_t play_stamp_id(const char *stamp) {
#ifdef SLOPPI_SIM_BUILD_ID
    static_assert((SLOPPI_SIM_BUILD_ID) > 0 && (SLOPPI_SIM_BUILD_ID) <= 0xFFFFFFFFLL, "SLOPPI_SIM_BUILD_ID is a u32 id");
    (void)stamp;
    return (uint32_t)(SLOPPI_SIM_BUILD_ID);
#elif defined(SLOPPI_PLAY_ID)
    static_assert((SLOPPI_PLAY_ID) > 0 && (SLOPPI_PLAY_ID) <= 0xFFFFFFFFLL, "SLOPPI_PLAY_ID is a u32 id");
    (void)stamp;
    return (uint32_t)(SLOPPI_PLAY_ID);
#else
    return exact_stamp_id(stamp);
#endif
}

/* The cores' GekkoNet wire formats differ: peers on different cores must not pair, so the RMG-K core has its own form of
 * either id. */
inline uint32_t rmgk_build_id(uint32_t stamp_id) { return (stamp_id ^ 0x524D474Bu) * 16777619u; /* "RMGK" */ }

} // namespace netplay
#endif
