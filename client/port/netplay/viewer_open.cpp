#include "viewer_open.h"

#if defined(SRD_NETPLAY) && (defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__))) && !defined(BATTLESHIP_UWP)

#include "../app_paths.h"
#include "../port_log.h"
#include "viewer_server.h"

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <spawn.h>
#include <sys/wait.h>
extern char **environ;
#endif

#include <memory>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

std::filesystem::path sloppi_client_folder(); // sloppi_client.cpp; empty if it is the folder the game runs in

namespace {
namespace fs = std::filesystem;

fs::path WebFolder() { return fs::path(ssb64::RealAppBundlePath()) / "viewer"; }

#ifdef _WIN32
bool OpenBrowser(const std::string &link) {
    return (INT_PTR)ShellExecuteW(nullptr, L"open", std::wstring(link.begin(), link.end()).c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32;
}
#else
// Without a shell. An AppImage sets library paths of its own, which break the system's programs.
bool OpenBrowser(const std::string &link) {
    std::vector<char *> env;
    for (char **e = environ; *e; ++e) {
        const std::string one = *e;
        if (one.compare(0, 16, "LD_LIBRARY_PATH=") != 0 && one.compare(0, 11, "LD_PRELOAD=") != 0) env.push_back(*e);
    }
    env.push_back(nullptr);
    std::string program = "xdg-open", address = link;
    char *args[] = {program.data(), address.data(), nullptr};
    pid_t child = 0;
    if (posix_spawnp(&child, "xdg-open", nullptr, nullptr, args, env.data()) != 0) return false;
    std::thread([child] { // it can stay as long as the browser does
        int unused = 0;
        waitpid(child, &unused, 0);
    }).detach();
    return true;
}
#endif
} // namespace

#ifndef _WIN32
bool sloppi_open_browser(const std::string &link) { return OpenBrowser(link); }
#endif

int viewer_available(void) {
    static const bool there = [] {
        try {
            std::error_code none;
            const fs::path web = WebFolder();
            return fs::is_regular_file(web / "page" / "index.html", none) && fs::is_regular_file(web / "wasm" / "sloppi64.wasm", none);
        } catch (const std::exception &) {
            return false;
        }
    }();
    return there ? 1 : 0;
}

int viewer_open(void) {
    static std::unique_ptr<sloppi::viewer::Server> server; // until the game ends
    try {
        if (!server) {
            sloppi::viewer::Folders folders;
            folders.web = WebFolder();
            folders.game_file = [](const std::string &name) { return fs::path(ssb64::LocateExistingFile(name)); };
            const fs::path own = sloppi_client_folder(); // up to beta5.1 the replays of uploaded matches lay there
            folders.replays = {own / "replays", own.empty() ? fs::path(".") : own};
#ifdef _WIN32
            folders.where = "%APPDATA%\\BattleShip-Remix\\replays"; // Explorer understands this, and it doesn't show the player's Windows name
#else
            folders.where = "~/.config/Sloppi64/replays";
#endif
            server = std::make_unique<sloppi::viewer::Server>(std::move(folders));
        }
        if (!server->Start()) {
            port_log("SSB64 replays: the page's server did not start\n");
            return 0;
        }
        const std::string link = server->NewLink(); // a secret: never in the log
        const bool opened = !link.empty() && OpenBrowser(link);
        port_log("SSB64 replays: page on port %d, files %s, browser %s\n", server->port(), server->Complete() ? "complete" : "missing",
                 opened ? "asked" : "not found");
        return opened ? 1 : 0;
    } catch (const std::exception &e) {
        port_log("SSB64 replays: %s\n", e.what());
        return 0;
    }
}

#else
int viewer_available(void) { return 0; }
int viewer_open(void) { return 0; }
#endif
