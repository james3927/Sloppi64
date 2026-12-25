// Independent implementation from raphnet protocol documentation.
#include "raphnet_raw.h"

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <string>

namespace {

std::string mapping_label(raphnet::Mapping m) {
    if (m.adapter < 0)
        return "None";
    return "Adapter " + std::to_string(m.adapter) + " port " + std::to_string(m.channel);
}

std::string buttons(uint16_t mask) {
    static const char *const names[] = {
        "A", "B", "Z", "Start", "DU", "DD", "DL", "DR",
        "", "", "L", "R", "CU", "CD", "CL", "CR"
    };
    std::string result;
    for (int bit = 0; bit < 16; ++bit) {
        if ((mask & (0x8000 >> bit)) && *names[bit]) {
            if (!result.empty())
                result += ' ';
            result += names[bit];
        }
    }
    return result.empty() ? "-" : result;
}

void draw_pad(raphnet::Pad pad) {
    const float r = ImGui::GetTextLineHeightWithSpacing();
    const auto origin = ImGui::GetCursorScreenPos();
    const ImVec2 center(origin.x + r, origin.y + r);
    ImGui::Dummy(ImVec2(2 * r, 2 * r));
    if (ImGui::IsItemVisible()) {
        auto *draw = ImGui::GetWindowDrawList();
        const float x = pad.stick_x, y = pad.stick_y;
        const float scale = (r * 0.82f) / std::max(128.0f, std::sqrt(x * x + y * y));
        draw->AddCircle(center, r - 1, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        draw->AddCircleFilled(ImVec2(center.x + scale * x, center.y - scale * y), r * 0.16f,
                              ImGui::GetColorU32(pad.ok ? ImGuiCol_CheckMark : ImGuiCol_TextDisabled));
    }
    ImGui::SameLine();
    ImGui::BeginGroup();
    if (pad.ok)
        ImGui::TextColored(ImVec4(0.38f, 0.85f, 0.48f, 1.0f), "Controller connected");
    else
        ImGui::TextDisabled("Controller disconnected");
    ImGui::TextWrapped("X %d   Y %d   Buttons %s", pad.stick_x, pad.stick_y, buttons(pad.button).c_str());
    ImGui::EndGroup();
}

void draw_port(int port, const raphnet::Snapshot &s) {
    ImGui::PushID(port);
    ImGui::Text("Game port %d", port + 1);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-FLT_MIN);
    const auto current = s.ports[static_cast<size_t>(port)];
    if (ImGui::BeginCombo("##adapter", mapping_label(current).c_str())) {
        auto option = [&](raphnet::Mapping m) {
            bool selected = current.adapter == m.adapter && (m.adapter < 0 || current.channel == m.channel);
            if (ImGui::Selectable(mapping_label(m).c_str(), selected) && !selected)
                raphnet::set_mapping(port, m);
            if (selected)
                ImGui::SetItemDefaultFocus();
        };
        option({});
        for (size_t i = 0; i < s.adapters.size(); ++i)
            for (int c = 0; c < s.adapters[i].product.channels; ++c)
                option({static_cast<int>(i), c});
        ImGui::EndCombo();
    }
    draw_pad(s.pad(port));
    ImGui::PopID();
}

} // namespace

extern "C" void port_raphnet_draw_settings(void) {
    ImGui::PushID("raphnet");
    auto s = raphnet::snapshot();
    // Auto (the default) reads an adapter raw when one is found and leaves SDL pads alone otherwise.
    static const char *const kModes[] = {"Auto (raw when an adapter is found)", "On", "Off"};
    const int current = raphnet::mode();
    int choice = current == raphnet::kModeAuto ? 0 : (current == raphnet::kModeOn ? 1 : 2);
    if (ImGui::Combo("Raphnet N64 adapter (raw input)", &choice, kModes, 3)) {
        raphnet::set_mode(choice == 0 ? raphnet::kModeAuto : (choice == 1 ? raphnet::kModeOn : raphnet::kModeOff));
        s = raphnet::snapshot();
    }
    ImGui::TextDisabled("Raw input: %s", s.enabled ? "on" : (s.auto_mode ? "off (no adapter found)" : "off"));
    if (ImGui::Button("Rescan adapters")) {
        raphnet::rescan();
        s = raphnet::snapshot();
    }
    if (s.adapters.empty())
        ImGui::TextDisabled("No raw adapters found.");
    for (size_t i = 0; i < s.adapters.size(); ++i) {
        const auto &a = s.adapters[i];
        ImGui::TextWrapped("Adapter %d   %s   PID 0x%04X   %s", static_cast<int>(i), a.name.c_str(),
                           static_cast<unsigned>(a.product.pid), a.answering ? "ok" : "not answering");
        ImGui::TextWrapped("Firmware %s   Channels %d   BLOCK_IO %s",
                           a.version.empty() ? "unknown" : a.version.c_str(), a.product.channels,
                           a.product.block_io ? "yes" : "no");
    }
    ImGui::Separator();
    for (int port = 0; port < 4; ++port) {
        draw_port(port, s);
        ImGui::Separator();
    }
    ImGui::TextWrapped("%d polls/sec   Last round-trip %d \xC2\xB5s   Errors %llu",
                       s.polls_per_sec, s.round_trip_micros, static_cast<unsigned long long>(s.errors));
    if (ImGui::SliderInt("Poll period", &s.poll_micros, 250, 4000, "%d \xC2\xB5s", ImGuiSliderFlags_AlwaysClamp))
        raphnet::set_poll_micros(s.poll_micros);
    ImGui::TextWrapped("Don't also map this adapter in Controller Configuration; raw mode replaces it for mapped ports.");
    ImGui::PopID();
}
