// The small web server for the replay page. It gives the player's own browser the page, the browser
// engine and the five game files that the engine needs, all from this computer.
// Off until the player opens the page. It listens on 127.0.0.1 only, and answers only a browser that came in through a one-time link.
// The files are a fixed list in viewer_server.cpp, plus the replays that the game itself wrote: nothing out of a request is ever used as the
// name of a file.
#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace sloppi::viewer {

struct Folders {
    std::filesystem::path web;                                           // holds page/, engine/ and wasm/
    std::function<std::filesystem::path(const std::string &)> game_file; // where one of the game's own files is, or an empty path
    std::vector<std::filesystem::path> replays;                          // where the game keeps the replays of online matches
    std::string where;                                                   // the first of them, for the player to read: without their name in it
};

struct Replay {
    std::string name; // of the file
    std::filesystem::path path;
    uint64_t size = 0;
    int64_t time = 0; // when it was written, in seconds since 1970
};
// The replays in these folders, the newest first, at most 500. Only names like the game's: replay_<date and time>.slrp, and
// replay_<match id>.slrp from before.
std::vector<Replay> ListReplays(const std::vector<std::filesystem::path> &folders);

class Server {
  public:
    static constexpr uint64_t kLinkMs = 120000; // a link that nobody opened is dead after two minutes
    // The same place each time, because the browser keeps the player's bookmarks and settings for one address with its port. If another program,
    // or a second game, has it, any free one: the page then starts without them. What protects the page is the link and the cookie, not the port.
    static constexpr int kPort = 28640;

    explicit Server(Folders folders, std::function<uint64_t()> now_ms = {}, int first_port = kPort);
    ~Server();
    Server(const Server &) = delete;
    Server &operator=(const Server &) = delete;

    bool Start(); // true if it runs, also if it did before
    void Stop();
    bool running() const { return port_ != 0; }
    int port() const { return port_; }
    bool Complete() const; // every file is there
    std::string NewLink(); // the address to open in the browser. It works once, and the one before it stops working. "" if not running

  private:
    struct Visitor;
    struct Answer;
    void Run();
    Answer Reply(const std::string &request);
    bool UseKey(const std::string &key);
    std::filesystem::path Find(const std::string &address) const;
    std::string About() const;
    std::string Replays() const;

    Folders folders_;
    std::function<uint64_t()> now_;
    std::mutex mu_; // key_ and made_: the game makes links while the server's thread uses them
    std::string key_, pass_;
    uint64_t made_ = 0;
    std::atomic<bool> stop_{false};
    intptr_t listener_ = -1;
    int port_ = 0, first_port_;
    std::thread thread_;
};

} // namespace sloppi::viewer
