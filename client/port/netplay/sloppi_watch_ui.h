// The watch link inside the game: the hand-over at the start, the question, and the switch for the website's links.
// Windows with netplay only; elsewhere it does nothing.
#pragma once

#include <memory>

namespace Ship {
class GuiWindow;
}

namespace sloppi::watch {

// First thing in main(). True: a game that already runs has the link, so this copy has nothing left to do.
bool AtStart(int argc, char **argv);
void Tick(); // once a frame, on the game's thread
std::shared_ptr<Ship::GuiWindow> MakeWindow();

} // namespace sloppi::watch

// The row WEBSITE LINKS in ONLINE & PRIVACY (mnnetplay.c).
extern "C" {
int sloppi_watch_links_shown(void); // 0 where there are no links
const char *sloppi_watch_links_text(void);
const char *sloppi_watch_links_help(void);
int sloppi_watch_links_press(void); // 0 if the press changed nothing
}
