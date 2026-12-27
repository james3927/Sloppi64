/*
 * release_notice.h - what our signed update.json says about the newest release. No game code in here, so it can be
 * tested alone. The Windows version has its own reader, SloppiInstall.cpp, which also installs.
 */
#ifndef PORT_NETPLAY_RELEASE_NOTICE_H
#define PORT_NETPLAY_RELEASE_NOTICE_H

#include <cstdint>
#include <string>
#include <vector>

namespace sloppi::notice {

struct Release {
    uint64_t number = 0;        /* one higher each release */
    std::string version, notes; /* plain text for the player */
};

/* False unless one of the keys (128 hex digits, X then Y on P-256) signed the text and the fields are sound. */
bool Read(const std::string &envelope, const std::vector<std::string> &keys, Release *out);

} // namespace sloppi::notice

#endif
