// The watch link, sloppi64://watch/<match id>: reading it, registering it and handing it to the game that already runs.
// Nothing here talks to a server, opens a window or asks the player. The text of a link comes from a web page: trust none of it.
#pragma once

#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace sloppi::link {

// A server's match id: a lower-case UUID, and ".g2" to ".g99" for a later game of a rematch.
bool IsMatchId(std::string_view id);

// The match id of a link, or "" for anything that is not exactly sloppi64://watch/<id>, with at most one "/" after it.
std::string MatchId(std::string_view link);

// The program's arguments, the program's own name first. A link only if they are exactly `--link <link>`: with more, or other ones, all
// of it is ignored.
std::string FromArguments(const std::vector<std::string> &args);

// What waits for the player in the running game. One question at a time: links that come while it is on the screen are dropped.
class Inbox {
  public:
    static constexpr uint64_t kKeptMs = 120000; // for a player who has to sign in first

    explicit Inbox(std::function<uint64_t()> now_ms = {});
    void Offer(const std::string &id); // a newer link takes the place of one that was not asked about yet
    bool Waiting();                    // there is one that Take() would give
    std::string Take();                // the id to ask about now, or "". After one, nothing comes until Answered()
    void Answered();

  private:
    std::function<uint64_t()> now_;
    std::mutex mu_;
    std::string waiting_;
    uint64_t since_ = 0;
    bool asking_ = false;
};

#ifdef _WIN32
// The pipe between two copies of the game, one name for each Windows user.
std::wstring PipeName();
std::wstring UserSid(); // of the player, as text

// The running game's end. Only the first copy that runs gets the pipe; the others have listening() false.
class Listener {
  public:
    explicit Listener(Inbox &inbox, const std::wstring &name = PipeName());
    ~Listener();
    bool listening() const { return pipe_ != nullptr; }
    Listener(const Listener &) = delete;
    Listener &operator=(const Listener &) = delete;

  private:
    void Run();
    Inbox &inbox_;
    void *pipe_ = nullptr, *stop_ = nullptr, *thread_ = nullptr;
};

// The second copy's end. True: a running game of this player has the id, and this copy can end. False: start normally. A pipe that
// somebody else made gets nothing.
bool HandOver(const std::string &id, const std::wstring &name = PipeName(), const std::wstring &owner = UserSid(), unsigned timeout_ms = 2000);

// Writes the link under `classes` (an HKEY: Software\Classes of the current user) if it is missing or points somewhere else. The caller
// decides whether this build may: never a test run or a build without release keys.
bool Register(void *classes, const std::wstring &exe);
bool Unregister(void *classes);
#endif

} // namespace sloppi::link
