// sloppi_watch.cpp decides; this says what the game is doing, does what it decided and draws the boxes.
#include "sloppi_watch_ui.h"

#if defined(_WIN32) && defined(SRD_NETPLAY)

#include "enhancements/enhancements.h"
#include "netplay_lobby.h"
#include "rmgk_lobby.h"
#include "sloppi_client.h"
#include "sloppi_link.h"
#include "sloppi_watch.h"

#include <libultraship/libultraship.h>
#include <ship/window/gui/GuiWindow.h>

#include <imgui.h>

#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

extern "C" {
#include "port_log.h"
int32_t sloppi_watch_scene(void); // decomp/src/mn/mncommon/mnnetplay.c
}

namespace sloppi::watch {
namespace {

constexpr const char *kChoiceCVar = "gNetplay.WebsiteLinks"; // no value: the player has not been asked

std::string sStartLink; // the match of the link that started this copy
link::Inbox sInbox;
Flow sFlow(sInbox);
std::unique_ptr<link::Listener> sListener;
unsigned sClicked = 0; // a box's buttons, clicked with the mouse
bool sHolding = false; // the pads are ours
bool sWritten = false; // the link has been written or removed since this start

bool Set(const char *name) {
    const char *value = std::getenv(name);
    return value && *value;
}

// Scripts and tests: nobody is there to answer, and a test copy must never take a player's link.
bool TestRun() {
    for (const char *name : { "SSB64_HEADLESS", "SSB64_SLOPPI_AUTO", "SSB64_INPUT_SCRIPT", "SSB64_REPLAY_PLAY", "SSB64_NETPLAY_LOBBY_AUTO" })
        if (Set(name)) return true;
    return false;
}

// A test's own pipe, so that two test copies find each other and never a player's game.
std::wstring Pipe() {
    const char *test = std::getenv("SSB64_WATCH_PIPE");
    if (!test || !*test) return link::PipeName();
    return link::PipeName() + L"-test-" + std::wstring(test, test + std::strlen(test));
}

std::wstring Exe() {
    wchar_t path[1024];
    const DWORD size = GetModuleFileNameW(nullptr, path, 1024);
    return size && size < 1024 ? std::wstring(path, size) : std::wstring();
}

bool WriteLinks(bool on) {
    HKEY classes = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Classes", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &classes, nullptr) != ERROR_SUCCESS)
        return false;
    const bool ok = on ? link::Register(classes, Exe()) : link::Unregister(classes);
    RegCloseKey(classes);
    port_log("SSB64 Watch: website links %s: %s\n", on ? "on" : "off", ok ? "done" : "Windows refused");
    return ok;
}

int Choice() { return CVarGetInteger(kChoiceCVar, -1); }

void Choose(bool on) {
    sWritten = true;
    const bool written = WriteLinks(on);
    CVarSetInteger(kChoiceCVar, on && written ? 1 : 0); // the row says ON only when Windows took the link
    CVarSave();
}

// A tournament set the player is still in. Its id stays after the set is over, so its state is asked too.
bool InSet() {
    if (!*sloppi_client_set_id()) return false;
    const std::string status = sloppi_client_set_status();
    return status != "complete" && status != "needs_to" && status != "cancelled";
}

Now Look() {
    Now now;
    const int scene = sloppi_watch_scene();
    now.scene = scene == 2 ? Scene::Playing : scene == 1 ? Scene::Menu : Scene::Free;
    const int client = sloppi_client_state();
    now.signed_in = sloppi_client_is_signed_in() != 0;
    now.online = now.signed_in && client == SLOPPI_CLI_ONLINE;
    const int lobby = port_netplay_lobby_state();
    const int room = rmgk_lobby_state();
    now.busy = client == SLOPPI_CLI_QUEUED || client == SLOPPI_CLI_DIRECT_WAIT || client == SLOPPI_CLI_CONNECTING_UDP ||
               client == SLOPPI_CLI_IN_MATCH || client == SLOPPI_CLI_ROOM_WAIT || (lobby != NP_LOBBY_IDLE && lobby != NP_LOBBY_ERROR) ||
               room == RMGK_LOBBY_ROOM_BUSY || room == RMGK_LOBBY_IN_ROOM || room == RMGK_LOBBY_MATCH || InSet() ||
               sloppi_client_playing() != 0; // a Friend Code room or a Quick Play lobby: its match may start at any moment
    const int spectate = sloppi_client_spectate_state();
    now.spectate = spectate == SLOPPI_SPECTATE_NONE ? Spectate::None
                 : spectate == SLOPPI_SPECTATE_WATCHING ? Spectate::Watching : Spectate::Joining;
    now.held = !sHolding && ssb64::enhancements::UpdatePromptHasPads();
    now.may_register = ssb64::enhancements::MayWriteWindowsLinks();
    now.links = Choice();
    return now;
}

// The second copy, which the click started, has let this one come to the front.
void ComeToFront() {
    EnumWindows(
        [](HWND window, LPARAM) -> BOOL {
            DWORD process = 0;
            GetWindowThreadProcessId(window, &process);
            if (process != GetCurrentProcessId() || !IsWindowVisible(window) || GetWindow(window, GW_OWNER)) return TRUE;
            if (IsIconic(window)) ShowWindow(window, SW_RESTORE);
            SetForegroundWindow(window);
            return FALSE;
        },
        0);
}

const char *Name(Show show) {
    switch (show) {
    case Show::Nothing: return "nothing";
    case Show::Note: return "a line";
    case Show::AskLinks: return "asks about website links";
    case Show::AskWatch: return "asks to watch";
    case Show::Joining: return "joining";
    case Show::Refused: return "refused";
    }
    return "?";
}

class WatchWindow : public Ship::GuiWindow {
  public:
    WatchWindow() : Ship::GuiWindow("", true, "Sloppi Watch") {}
    void InitElement() override {}
    void UpdateElement() override {}
    // Overrides GuiWindow::Draw, which opens an ImGui window even when there is nothing to say.
    void Draw() override {
        if (sFlow.show() != watch::Show::Nothing) DrawElement();
    }
    void DrawElement() override {
        const watch::Show show = sFlow.show(); // GuiWindow has a Show() of its own
        const bool box = sFlow.takes_pads();
        const ImGuiViewport *view = ImGui::GetMainViewport();
        ImGui::SetNextWindowViewport(view->ID);
        ImGui::SetNextWindowPos(ImVec2(view->Pos.x + view->Size.x * 0.5f, view->Pos.y + view->Size.y * (box ? 0.5f : 0.1f)),
                                ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::Begin(box ? "Watch##sloppi" : "##sloppi_watch_line", nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_AlwaysAutoResize |
                         (box ? 0 : ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing));
        switch (show) {
        case watch::Show::Note:
            ImGui::TextUnformatted(sFlow.note());
            break;
        case watch::Show::AskLinks:
            ImGui::TextUnformatted("Let the Watch button on our website open Sloppi64?");
            ImGui::TextUnformatted("Sloppi64 then adds its own kind of link, sloppi64://, for your Windows user.");
            ImGui::TextUnformatted("You can change this in OPTIONS > ONLINE & PRIVACY > WEBSITE LINKS.");
            Button("Yes (A)", kYes);
            ImGui::SameLine();
            Button("No (B)", kNo);
            break;
        case watch::Show::AskWatch:
            ImGui::TextUnformatted("Watch this match?");
            ImGui::TextUnformatted("A link on a web page asks for it.");
            Button("Watch (A)", kYes);
            ImGui::SameLine();
            Button("No (B)", kNo);
            break;
        case watch::Show::Joining:
            ImGui::TextUnformatted(sloppi_client_status_text()); // plain text: never a format string
            Button("Cancel (B)", kNo);
            break;
        case watch::Show::Refused:
            ImGui::TextUnformatted(sloppi_client_status_text());
            Button("OK (A)", kYes);
            break;
        case watch::Show::Nothing:
            break;
        }
        ImGui::End();
    }

  private:
    static void Button(const char *label, unsigned button) {
        if (ImGui::Button(label)) sClicked |= button;
    }
};

} // namespace

bool AtStart(int argc, char **argv) {
    if (argc < 2 || std::strcmp(argv[1], "--link") != 0) return false;
    const std::string id = link::FromArguments(std::vector<std::string>(argv, argv + argc));
    if (!id.empty() && link::HandOver(id, Pipe())) return true;
    // Started by the browser, the current folder is the browser's. The game's files are looked up in its own, also when the
    // link is not one of ours: otherwise the settings, the save and the logs go there.
    const std::wstring exe = Exe();
    const size_t slash = exe.find_last_of(L'\\');
    if (slash != std::wstring::npos) SetCurrentDirectoryW(exe.substr(0, slash).c_str());
    sStartLink = id;
    return false;
}

void Tick() {
    static bool started = false;
    static Show shown = Show::Nothing;
    static const char *noted = "";
    if (!started) {
        started = true;
        if (!TestRun() || Set("SSB64_WATCH_PIPE")) sListener = std::make_unique<link::Listener>(sInbox, Pipe());
        if (!sStartLink.empty()) sInbox.Offer(sStartLink);
    }
    const Now now = Look();
    // A game that was moved, or another copy of it: the link points here again.
    if (!sWritten && now.may_register && now.links == 1 && now.signed_in) sWritten = true, WriteLinks(true);

    unsigned pressed = sClicked;
    sClicked = 0;
    if (sHolding) pressed |= ssb64::enhancements::TakeUpdatePromptButtons();
    // A test without a window answers by setting: SSB64_WATCH_ANSWER=yes or no.
    if (const char *answer = std::getenv("SSB64_WATCH_ANSWER"); answer && Set("SSB64_HEADLESS") && sFlow.takes_pads() &&
                                                                sFlow.show() != Show::Joining)
        pressed |= std::strcmp(answer, "yes") == 0 ? kYes : kNo;

    switch (sFlow.Tick(now, pressed)) {
    case Do::Request:
        port_log("SSB64 Watch: asking to watch %s\n", sFlow.id().c_str());
        sloppi_client_spectate_request(sFlow.id().c_str());
        break;
    case Do::Leave: sloppi_client_spectate_leave(); break;
    case Do::LinksOn: Choose(true); break;
    case Do::LinksOff: Choose(false); break;
    case Do::Nothing: break;
    }
    if (sFlow.takes_pads() != sHolding) {
        sHolding = !sHolding;
        ssb64::enhancements::TakePadsForUpdatePrompt(sHolding); // the same gate as the update's box, one at a time
    }
    const char *note = sFlow.show() == Show::Note ? sFlow.note() : "";
    if (sFlow.show() != shown || note != noted) {
        if (shown == Show::Nothing && (sFlow.show() == Show::AskWatch || sFlow.show() == Show::Note)) ComeToFront();
        shown = sFlow.show();
        noted = note;
        const char *says = shown == Show::Note ? sFlow.note() : shown == Show::Refused ? sloppi_client_status_text() : "";
        port_log("SSB64 Watch: %s%s%s\n", Name(shown), *says ? ": " : "", says);
    }
}

std::shared_ptr<Ship::GuiWindow> MakeWindow() { return std::make_shared<WatchWindow>(); }

} // namespace sloppi::watch

extern "C" int sloppi_watch_links_shown(void) { return 1; }
extern "C" const char *sloppi_watch_links_text(void) {
    return ssb64::enhancements::MayWriteWindowsLinks() && sloppi::watch::Choice() == 1 ? "ON" : "OFF";
}
extern "C" const char *sloppi_watch_links_help(void) {
    return ssb64::enhancements::MayWriteWindowsLinks() ? "THE WEBSITE'S WATCH BUTTON OPENS SLOPPI64" : "ONLY A RELEASED SLOPPI64 CAN DO THIS";
}
extern "C" int sloppi_watch_links_press(void) {
    if (!ssb64::enhancements::MayWriteWindowsLinks()) return 0;
    sloppi::watch::Choose(sloppi::watch::Choice() != 1);
    return 1;
}

#else

extern "C" int sloppi_watch_links_shown(void) { return 0; }
extern "C" const char *sloppi_watch_links_text(void) { return ""; }
extern "C" const char *sloppi_watch_links_help(void) { return ""; }
extern "C" int sloppi_watch_links_press(void) { return 0; }

#endif
