/* remix_source.h - where the Smash Remix team's patch comes from (first_run.cpp, for a player who only has the original ROM).
 *
 * It is not in our download. The player says yes to one download of the team's own release from GitHub, or chooses the file. Both
 * are the same zip and go the same way. Only the patch with exactly kPatchSha256 is ever used. Nothing is written to the disk. */
#ifndef SRD_REMIX_SOURCE_H
#define SRD_REMIX_SOURCE_H

#include "remix_patch.h"

#include <atomic>
#include <filesystem>
#include <string>

namespace remix_source {

inline constexpr const char* kZipName = "smashremix2.0.1.zip";
inline constexpr const char* kPatchName = "smashremix2.0.1.xdelta"; /* the file in the zip, if the player unpacked it */
inline constexpr const char* kPage = "https://github.com/JSsixtyfour/smashremix/releases/tag/2.0.1"; /* for the player to look at */
inline constexpr size_t kZipSize = 66074199;

/* What the first-run window and the thread that works for it share. */
struct Source {
    std::string file;               /* a file that the player chose; empty: look beside the program and the ROM */
    bool skipFound = false;         /* the file found there was no good */
    bool mayDownload = false;       /* the player saw the size and the source, and said yes */
    remix_patch::Bytes patch;       /* once it is here it stays, so that a second try needs no second download */
    std::atomic<bool> downloading{ false }, cancel{ false };
    std::atomic<size_t> got{ 0 };
};

/* True if this build can download at all. */
bool CanDownload();

/* Each returns nothing when `patch` holds the right patch, otherwise a message for the player. */
std::string Load(const std::filesystem::path& zipOrPatch, remix_patch::Bytes& patch);
std::string Download(Source& source);

} // namespace remix_source

#endif
