#pragma once
// The only way diagnostic text leaves the player's PC. Every debug and log-tail upload goes through SendUpload, which prepares
// the text, checks the result, and asks for the player's consent again just before sending. PRIVACY.md describes the result.
//
// Two steps, and a line has to pass both. Clean removes what is known to be private. KnownLines then keeps only lines that
// match, from the first to the last character, a format the game's netcode writes: fixed words with numbers, hashes and match ids
// between them. Text of any other form is left out, whatever it says, so nothing depends on recognising every kind of secret.

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace netplay::sanitize {

// What must not appear in an upload. Values are UTF-8.
struct Private {
    std::vector<std::string> names;  // user and computer names
    std::vector<std::string> paths;  // the user's folders
    std::vector<std::string> tokens; // session tokens, passwords and codes the game holds now

    // Sorts one environment variable's value into names and paths. Unknown keys and empty values are ignored.
    void AddEnvironment(std::string_view key, const std::string &value);
};

// USERPROFILE, USERNAME, COMPUTERNAME, APPDATA, LOCALAPPDATA, HOME and USER of this process.
Private FromEnvironment();

// The text with every private value, credential line, folder, email and network address removed. Cleaning cleaned text
// changes nothing.
std::string Clean(std::string_view text, const Private &secrets);

// The lines of `text` that have a known format, and "(N lines left out)" where there were others. Empty when no line has one.
std::string KnownLines(std::string_view text);
std::vector<std::string> KnownFormats();

// What an upload of this text holds: KnownLines of Clean.
std::string ForUpload(std::string_view text, const Private &secrets);

// The last `limit` bytes of a log as whole lines, ready for an upload. `cut` says that `raw` starts in the middle of the file: its
// first line may begin inside a private value, so it is dropped. So is a last line that is not finished.
std::string CleanTail(std::string_view raw, bool cut, size_t limit, const Private &secrets);

enum class Sent { Yes, NoConsent, Nothing, Refused };

// Builds and posts one upload. "debug" and "logtail" are text and go through ForUpload; "replay" is a file the game recorded, which
// is sent as it is if it has exactly that form; any other kind is refused. `consent` is asked before the work and again right before
// `post`, because the player can turn uploads off while one waits in the queue.
Sent SendUpload(const std::string &kind, const std::string &match_id, const std::string &raw, const Private &secrets,
                const std::function<bool()> &consent,
                const std::function<void(const std::string &content_type, const std::string &body)> &post);

} // namespace netplay::sanitize
