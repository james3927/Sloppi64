/*
 * release_notice_ui.cpp - the Linux version says at start-up that a newer Sloppi64 is out and opens the download page.
 * It installs nothing. The Windows version has SloppiUpdater.cpp instead; the start-up popup (port/gui/UpdatePopup.cpp)
 * is the same, and so is the file they ask for: update.json of the newest release on GitHub, once per start, signed
 * with a key that is kept off GitHub.
 */
#if defined(SLOPPI_CURL) && defined(SRD_NETPLAY)

#include "../enhancements/enhancements.h"
#include "../port_log.h"
#include "net_http.h"
#include "release_notice.h"
#include "rmgk_lobby.h"
#include "sloppi_client.h"
#include "viewer_open.h"

#include <libultraship/libultraship.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

/* From the release build, as for SloppiUpdater.cpp. 0 is a local build: it never checks. */
#ifndef SLOPPI_RELEASE
#define SLOPPI_RELEASE 0
#endif
#ifndef SLOPPI_VERSION
#define SLOPPI_VERSION "dev"
#endif
#ifndef SLOPPI_UPDATE_KEYS
#define SLOPPI_UPDATE_KEYS ""
#endif
#define NOTICE_STR2(x) #x
#define NOTICE_STR(x) NOTICE_STR2(x)

extern "C" unsigned char port_diag_get_scene_curr(void);

namespace ssb64::enhancements {
namespace {

constexpr const char *kHost = "https://github.com";
constexpr const char *kPath = "/james3927/Sloppi64/releases/latest/download/update.json";
constexpr const char *kDownloadPage = "https://github.com/james3927/Sloppi64/releases/latest";
constexpr const char *kMarker = "SLOPPI64_RELEASE=" NOTICE_STR(SLOPPI_RELEASE) ";"; /* the packaging looks for it in the program */
constexpr const char *kCheckCVar = "gNetplay.CheckUpdates"; /* the row in ONLINE & PRIVACY (mnnetplay.c) */
constexpr unsigned char kSceneTitle = 1, kSceneModeSelect = 7; /* scdef.h */
/* As on Windows. Here the request itself goes on, but an answer that comes later or is longer counts as none. */
constexpr auto kLatest = std::chrono::seconds(15);
constexpr size_t kLongest = 4 * 1024 * 1024;

std::atomic<bool> sStarted{false}, sChecking{false}, sNewer{false}, sFailed{false};
/* Never freed: a check that still runs when the player quits must not touch destroyed objects. */
struct Text {
    std::mutex mutex;
    sloppi::notice::Release release;
    std::string status;
};
Text &sText = *new Text;

/* The prompt's buttons: the pads are read in the game's code, and the prompt is drawn later in the frame. */
enum PadGate { kPadsFree, kPadsTaken, kPadsUntilReleased };
std::atomic<int> sPads{kPadsFree};
std::atomic<unsigned> sPressed{0};
unsigned short sHeld[4];

bool Set(const char *name) {
    const char *value = std::getenv(name);
    return value != nullptr && value[0] != '\0' && std::strcmp(value, "0") != 0;
}

/* Scripts, tests and the automatic mode have nobody to answer a popup, and it would hold the menus. */
bool Unattended() {
    const char *update = std::getenv("SLOPPI_UPDATE");
    if (update != nullptr && std::strcmp(update, "0") == 0) return true;
#ifdef SLOPPI_UPDATE_TEST
    if (Set("SLOPPI_UPDATE_TEST_SCRIPT")) return false; /* a script answers the prompt */
#endif
    return Set("SSB64_HEADLESS") || Set("SSB64_SLOPPI_AUTO") || Set("SSB64_INPUT_SCRIPT") || Set("SSB64_REPLAY_PLAY");
}

std::vector<std::string> Keys() {
    std::string list = SLOPPI_UPDATE_KEYS;
#ifdef SLOPPI_UPDATE_TEST
    if (const char *test = std::getenv("SLOPPI_UPDATE_TEST_KEYS")) list = test;
#endif
    std::vector<std::string> keys;
    for (size_t at = 0; at < list.size();) {
        const size_t end = std::min(list.find(',', at), list.size());
        if (end > at) keys.push_back(list.substr(at, end - at));
        at = end + 1;
    }
    return keys;
}

void SetStatus(const char *status) {
    std::lock_guard<std::mutex> lock(sText.mutex);
    sText.status = status;
}

void Check() {
    /* 0 until the first scene: archives, controllers and the first-run set-up all come first. */
    while (port_diag_get_scene_curr() == 0) std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::string host = kHost;
#ifdef SLOPPI_UPDATE_TEST /* test builds only */
    if (const char *port = std::getenv("SLOPPI_UPDATE_TEST_PORT")) host = std::string("http://127.0.0.1:") + port;
#endif
    const auto asked = std::chrono::steady_clock::now();
    const HttpResp answer = HttpRequest(host, "GET", kPath, "", "", "");
    sloppi::notice::Release release;
    if (answer.status != 200 || answer.body.size() > kLongest || std::chrono::steady_clock::now() - asked > kLatest) {
        port_log("Sloppi update: no answer\n");
        sFailed = true;
        SetStatus("Unable to check for updates.");
    } else if (!sloppi::notice::Read(answer.body, Keys(), &release)) {
        port_log("Sloppi update: unreadable or unsigned answer\n");
        sFailed = true;
        SetStatus("Unable to read update information.");
    } else if (release.number <= (uint64_t)SLOPPI_RELEASE) {
        port_log("Sloppi update: up to date (latest %u)\n", (unsigned)release.number);
        SetStatus("Up to date.");
    } else {
        port_log("Sloppi update: release %u is out\n", (unsigned)release.number);
        {
            std::lock_guard<std::mutex> lock(sText.mutex);
            sText.release = release;
            sText.status = "A newer Sloppi64 is out.";
        }
        sNewer = true;
    }
    sChecking = false;
}

/* Waiting for, in, or setting up a match or a room. */
bool BusyOnline() {
    switch (sloppi_client_state()) {
        case SLOPPI_CLI_QUEUED:
        case SLOPPI_CLI_DIRECT_WAIT:
        case SLOPPI_CLI_CONNECTING_UDP:
        case SLOPPI_CLI_IN_MATCH:
        case SLOPPI_CLI_ROOM_WAIT:
            return true;
        default:
            break;
    }
    const int room = rmgk_lobby_state();
    return room == RMGK_LOBBY_ROOM_BUSY || room == RMGK_LOBBY_IN_ROOM || room == RMGK_LOBBY_MATCH;
}

} // namespace

void CheckForUpdatesAsync(bool force) {
    if (sChecking || (sStarted && !force)) return;
    if (SLOPPI_RELEASE == 0 || Keys().empty() || Unattended()) return;
    if (!force && CVarGetInteger(kCheckCVar, 1) == 0) return;
    sStarted = true;
    sFailed = sNewer = false;
    sChecking = true;
    SetStatus("");
    port_log("Sloppi update: checking, this is %s (%s)\n", SLOPPI_VERSION, kMarker);
    std::thread([] {
        try {
            Check();
        } catch (const std::exception &) { /* no memory, for example: then there is no news, and the game goes on */
            sFailed = true;
            sChecking = false;
        }
    }).detach();
}

bool MayShowUpdatePrompt() {
    const unsigned char scene = port_diag_get_scene_curr();
    if ((scene != kSceneTitle && scene != kSceneModeSelect) || BusyOnline()) return false;
    port_log("Sloppi update: prompt shown in scene %u\n", (unsigned)scene);
    return true;
}

void TakePadsForUpdatePrompt(bool take) {
    if (take && sPads != kPadsTaken) {
        for (unsigned short &held : sHeld) held = 0xFFFF; /* a button already down is not an answer */
        sPressed = 0;
        sPads = kPadsTaken;
    } else if (!take && sPads == kPadsTaken) {
        sPads = kPadsUntilReleased; /* the A that answers must not also pick a menu item */
    }
}

unsigned TakeUpdatePromptButtons() { return sPressed.exchange(0); }

void OpenDownloadPage() {
#ifdef SLOPPI_UPDATE_TEST
    if (std::getenv("SLOPPI_UPDATE_TEST_PORT") != nullptr) {
        port_log("Sloppi update: would open %s\n", kDownloadPage);
        return;
    }
#endif
    port_log("Sloppi update: download page %s\n", sloppi_open_browser(kDownloadPage) ? "asked for" : "could not be opened");
}

void StartGameUpdate() { OpenDownloadPage(); } /* CanInstallUpdateInGame() is false here */

/* Always false: PortMenu.cpp reacts to it at once, even in a match. Only the popup, which waits for the menu, tells the player. */
bool IsUpdateAvailable() { return false; }
bool IsNewerReleaseOut() { return sNewer; }
bool DidUpdateCheckFail() { return sFailed; }
bool IsCheckingForUpdates() { return sChecking; }
std::string GetUpdateStatus() { std::lock_guard<std::mutex> lock(sText.mutex); return sText.status; }
std::string GetLatestVersion() { std::lock_guard<std::mutex> lock(sText.mutex); return sText.release.version; }
std::string GetUpdateNotes() { std::lock_guard<std::mutex> lock(sText.mutex); return sText.release.notes; }
std::string GetInstalledVersion() { return SLOPPI_VERSION; }

/* Installing is Windows' part. */
bool IsDownloading() { return false; }
bool IsDownloadComplete() { return false; }
std::string GetDownloadStatus() { return ""; }
bool CanRestartAfterUpdate() { return false; }
void RestartAfterUpdate() {}
std::string GetUpdateNotice() { return ""; }
bool UpdateNeedsRom() { return false; }
void CancelGameUpdate() {}
bool FinishUpdateAtStart() { return false; }

} // namespace ssb64::enhancements

/* Called for each port after every kind of pad, key and adapter has been turned into N64 buttons. */
extern "C" void port_update_prompt_filter(int port, unsigned short *button, signed char *stick_x, signed char *stick_y) {
    using namespace ssb64::enhancements;
    const int gate = sPads;
    if (gate == kPadsFree || port < 0 || port >= 4) return;
    if (gate == kPadsTaken) sPressed.fetch_or(*button & ~sHeld[port]);
    sHeld[port] = *button;
    if (gate == kPadsUntilReleased && (sHeld[0] | sHeld[1] | sHeld[2] | sHeld[3]) == 0) sPads = kPadsFree;
    *button = 0;
    *stick_x = 0;
    *stick_y = 0;
}

#endif // SLOPPI_CURL && SRD_NETPLAY
