#pragma once
// On Windows, keeps the sign-in token out of plain text on this PC. Windows does the encryption (DPAPI): only the same Windows user on the
// same PC can open the result. Programs that run as that user can, too, so this protects copies of the file, not a PC with malware.
// The Linux build encrypts nothing: it marks the token as not encrypted, and only the player's own account may read the file.

#include <string>

namespace sloppi {

// Text for the settings file, or "" if Windows can't protect it. Nothing is saved then, and the player signs in again next time.
std::string SealSecret(const std::string &secret);

// The secret again, or "" if this Windows user did not seal it.
std::string OpenSecret(const std::string &sealed);

// A second place, in the Windows registry of this user, for what must not be lost while the settings file can't be written: the uploads that
// players refused, which account each belongs to, and that the sign-in in the settings has ended. "" removes the note. False if this failed too.
// kSignedOut is also the one thing that a copy of the game writes which may not write the settings: one note for each session that has ended.
constexpr const char *kRefusals = "UploadsRefused", *kSignedOut = "SignedOut"; // the names start like this; each settings file has its own
bool NoteRefusals(const char *key, const std::string &note, const char *name);

// The note, or "" if there is none. False if Windows can't say, which is not the same: a refusal may be in it.
bool NotedRefusals(const char *key, std::string *note, const char *name);

// Removes every note whose name starts with `start`, except `keep`.
void ForgetNotes(const char *key, const std::string &start, const std::string &keep);

} // namespace sloppi
