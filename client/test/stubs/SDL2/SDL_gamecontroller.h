#pragma once
// For test_sloppi_client.cpp: no controller is connected.
struct SDL_GameController;
enum SDL_GameControllerButton { SDL_CONTROLLER_BUTTON_X };
inline int SDL_NumJoysticks() { return 0; }
inline int SDL_IsGameController(int) { return 0; }
inline int SDL_JoystickGetDeviceInstanceID(int) { return -1; }
inline SDL_GameController *SDL_GameControllerFromInstanceID(int) { return nullptr; }
inline unsigned char SDL_GameControllerGetButton(SDL_GameController *, SDL_GameControllerButton) { return 0; }
