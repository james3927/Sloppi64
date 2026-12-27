/* netplay_wait_overlay.cpp - "Waiting for the other player..." over the last picture while the RMG-K core waits for
 * another player's input (rmgk_core_shim.cpp, WaitTurn). Drawn by the port's interface, so it cannot touch the game. */
#if defined(SRD_NETPLAY) && defined(SRD_RMGK_CORE)

#include <ship/Context.h>
#include <ship/window/Window.h>
#include <ship/window/gui/Gui.h>
#include <ship/window/gui/GuiWindow.h>

#include <imgui.h>

#include <algorithm>
#include <memory>

extern "C" int port_rmgk_core_waiting(void);

namespace {

class WaitOverlay : public Ship::GuiWindow {
  public:
    WaitOverlay() : Ship::GuiWindow("", true, "Netplay Wait") {}
    void InitElement() override {}
    void UpdateElement() override {}
    /** Overrides GuiWindow::Draw, which opens an ImGui window even when there is nothing to say. */
    void Draw() override {
        if (port_rmgk_core_waiting() != 0) DrawElement();
    }
    void DrawElement() override {
        const ImGuiViewport *view = ImGui::GetMainViewport();
        /* Before Begin: inside, the size read back already includes this window's own scale. */
        const float scale = std::max(1.0f, view->Size.y / 22.0f / ImGui::GetFontSize());
        ImGui::SetNextWindowPos(ImVec2(view->Pos.x + view->Size.x * 0.5f, view->Pos.y + view->Size.y * 0.4f),
                                ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowBgAlpha(0.8f);
        ImGui::Begin("##netplay_wait", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav |
                         ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::SetWindowFontScale(scale);
        ImGui::TextUnformatted("Waiting for the other player...");
        if (port_rmgk_core_waiting() == 2) ImGui::TextUnformatted("Hold B to leave");
        ImGui::End();
    }
};

} // namespace

/* port_netplay_bootstrap, once the window exists. */
void port_netplay_add_wait_overlay(void) {
    auto context = Ship::Context::GetInstance();
    auto window = context ? context->GetWindow() : nullptr;
    if (window && window->GetGui()) window->GetGui()->AddGuiWindow(std::make_shared<WaitOverlay>());
}

#endif
