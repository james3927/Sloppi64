// What the running game does with a watch link and when it asks. No window, no game and no Windows here, so every case can be tested:
// sloppi_watch_ui.cpp says what the game is doing and draws what this says.
#pragma once

#include "sloppi_link.h"

#include <cstdint>
#include <functional>
#include <string>

namespace sloppi::watch {

// Free: title, intro, main menu, online menu. Menu: any other menu. Playing: a battle or a run of 1P, training or a replay.
enum class Scene { Free, Menu, Playing };
enum class Spectate { None, Joining, Watching };

struct Now {
    Scene scene = Scene::Free;
    bool signed_in = false;
    bool online = false;       // signed in, connected and doing nothing
    bool busy = false;         // a search, a match, a lobby, a room or a tournament set
    Spectate spectate = Spectate::None;
    bool held = false;         // another box of the game is on the screen
    bool may_register = false; // a released game that a player started: never a test
    int links = -1;            // the player's choice about the website's links: -1 not asked, 0 no, 1 yes
};

// Note: a line at the edge that takes no buttons and goes away. The others are boxes and take the pads.
enum class Show { Nothing, Note, AskLinks, AskWatch, Joining, Refused };
enum class Do { Nothing, Request, Leave, LinksOn, LinksOff };

constexpr unsigned kYes = 0x8000u, kNo = 0x4000u; // the N64's A and B

inline constexpr const char *kFinishFirst = "Finish this first, then click Watch again.";
inline constexpr const char *kSignIn = "To watch, sign in first: open Sloppi64's online menu.";
inline constexpr const char *kMainMenu = "Go back to the main menu to watch.";

class Flow {
  public:
    static constexpr uint64_t kNoteMs = 6000;

    Flow(link::Inbox &inbox, std::function<uint64_t()> now_ms = {});
    Do Tick(const Now &now, unsigned pressed); // once a frame; pressed: kYes and kNo, newly pressed
    Show show() const { return show_; }
    bool takes_pads() const { return show_ == Show::AskLinks || show_ == Show::AskWatch || show_ == Show::Joining || show_ == Show::Refused; }
    const std::string &id() const { return id_; }     // of the match asked about
    const char *note() const { return note_; }        // for Show::Note

  private:
    void Note(const char *text);
    void Close();
    link::Inbox &inbox_;
    std::function<uint64_t()> now_;
    Show show_ = Show::Nothing;
    std::string id_;
    const char *note_ = "";
    uint64_t until_ = 0;
};

} // namespace sloppi::watch
