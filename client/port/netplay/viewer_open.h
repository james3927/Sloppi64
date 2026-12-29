// "Watch replays": opens the replay page in the player's own browser. REPLAYS in the online menu's hub does it (mnnetplay.c).
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// 1 if this copy of the game came with the page and its engine. Builds without them don't show REPLAYS.
int viewer_available(void);
// Starts the page's server if it is not running (viewer_server.h) and opens the browser. 1 if the browser was asked to open it.
int viewer_open(void);

// SIGN IN opens the website's page with the code filled in. Only an https page, or one on this PC (a test server), made of
// the characters such an address needs: the server names it. 1 if this copy can open it.
int viewer_can_open_web(const char *address);
// 1 if the browser was asked to open it.
int viewer_open_web(const char *address);

#ifdef __cplusplus
}
#ifndef _WIN32
#include <string>
// Asks the desktop to open an address in the player's browser. False if there is nothing that could.
bool sloppi_open_browser(const std::string &link);
#endif
#endif
