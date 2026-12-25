#include "netplay_lobby.h"
#include "netplay_scene_bridge.h"

#include <imgui.h>
#include <cfloat>
#include <cstdio>

namespace {

void connection_form(netplay::Lobby &lobby) {
    static int host_port = 7000, join_port = 7001, max_players = NETPLAY_MAX_PLAYERS;
    static char address[64] = {};

    ImGui::SeparatorText("Host a game (2-4 PLAYERS)");
    ImGui::InputInt("Host UDP port", &host_port);
    ImGui::SliderInt("Max players", &max_players, 2, NETPLAY_MAX_PLAYERS, "%d", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::Button("Host")) lobby.host(host_port, max_players);

    ImGui::SeparatorText("Join a game");
    ImGui::InputTextWithHint("Host address", "ip[:port]", address, sizeof(address));
    ImGui::InputInt("Your UDP port", &join_port);
    if (ImGui::Button("Join")) lobby.join(address, join_port);
}

bool kind_combo(const char *label, int &kind, int count, int (*kind_at)(int), const char *(*name_at)(int)) {
    const char *preview = "Select";
    for (int i = 0; i < count; ++i)
        if (kind_at(i) == kind) preview = name_at(i);

    bool changed = false;
    if (ImGui::BeginCombo(label, preview)) {
        for (int i = 0; i < count; ++i) {
            ImGui::PushID(i);
            bool selected = kind_at(i) == kind;
            if (ImGui::Selectable(name_at(i), selected) && !selected) {
                kind = kind_at(i);
                changed = true;
            }
            if (selected) ImGui::SetItemDefaultFocus();
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    return changed;
}

void player_controls(netplay::Lobby &lobby, int player) {
    const auto &v = lobby.view();
    const auto &pick = v.picks[player];
    bool local = player == v.local_player;
    ImGui::PushID(player);
    ImGui::Text("P%d  %s%s", player + 1, v.tags[player].c_str(), local ? " (you)" : "");
    if (!local) ImGui::TextDisabled("%s", v.addresses[player].c_str());
    ImGui::BeginDisabled(!local || v.state != NP_LOBBY_CONNECTED);

    int fighter = pick.fkind, costume = pick.costume;
    bool ready = pick.ready != 0;
    ImGui::SetNextItemWidth(-FLT_MIN);
    bool changed = kind_combo("##Fighter", fighter, port_netplay_fighter_count(),
                              port_netplay_fighter_kind, port_netplay_fighter_name);
    if (changed) costume = 0;

    char label[32];
    std::snprintf(label, sizeof(label), "Costume %d", costume + 1);
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::BeginCombo("##Costume", label)) {
        int count = port_netplay_costume_count(fighter);
        for (int i = 0; i < count && i < 256; ++i) {
            std::snprintf(label, sizeof(label), "Costume %d", i + 1);
            if (ImGui::Selectable(label, costume == i)) {
                costume = i;
                changed = true;
            }
            if (costume == i) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::Text("Tap jump %s", pick.tap_jump_disabled ? "off" : "on");
    if (ImGui::Checkbox("Ready", &ready)) changed = true;
    ImGui::EndDisabled();
    if (local && changed) lobby.set_pick(fighter, costume, ready);
    ImGui::PopID();
}

void match_controls(netplay::Lobby &lobby) {
    const auto &v = lobby.view();
    if (ImGui::BeginTable("Players", 2, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_BordersInnerV)) {
        for (int i = 0; i < v.player_count; ++i) {
            ImGui::TableNextColumn();
            player_controls(lobby, i);
        }
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Match settings");
    int stage = v.stage_kind, delay = v.delay, rollback = v.rollback_frames;
    ImGui::BeginDisabled(v.local_player != 0 || v.state != NP_LOBBY_CONNECTED);
    bool changed = kind_combo("Stage", stage, port_netplay_stage_count(),
                              port_netplay_stage_kind, port_netplay_stage_name);
    if (ImGui::SliderInt("Input delay", &delay, 0, 4, "%d", ImGuiSliderFlags_AlwaysClamp)) changed = true;
    if (ImGui::SliderInt("Rollback frames", &rollback, 0, 8, "%d", ImGuiSliderFlags_AlwaysClamp)) changed = true;
    int stocks = v.stocks, minutes = v.minutes;
    bool rules = ImGui::SliderInt("Stocks", &stocks, 1, 9, "%d", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::SliderInt("Minutes", &minutes, 1, 8, "%d", ImGuiSliderFlags_AlwaysClamp)) rules = true;
    ImGui::EndDisabled();
    if (changed) lobby.set_settings(stage, delay, rollback);
    if (rules) lobby.set_rules(stocks, minutes);
    if (rollback == 0) ImGui::TextDisabled("Delay only");

    if (v.local_player == 0) {
        ImGui::BeginDisabled(!v.can_start());
        if (ImGui::Button("Start match")) lobby.start();
        ImGui::EndDisabled();
    } else if (v.state == NP_LOBBY_CONNECTED) {
        ImGui::TextDisabled("The host starts the match when everyone is ready.");
    }
}

} // namespace

extern "C" void port_netplay_lobby_draw(void) {
    auto &lobby = netplay::menu_lobby();
    const auto &v = lobby.view();
    ImGui::PushID("NetplayLobby");
    ImGui::SeparatorText(SLOPPI_BRAND_NAME " Lobby");
    ImGui::TextWrapped("%s", v.status);
    if (v.last_result) ImGui::Text("Last match - %s", v.last_result);
    if (v.state == NP_LOBBY_IDLE || v.state == NP_LOBBY_ERROR) {
        connection_form(lobby);
    } else {
        ImGui::Text("Local UDP port %u", unsigned(v.local_port));
        if (v.player_count) ImGui::Text("Players %d/%d", v.player_count, v.max_players);
        if (v.ping_ms >= 0) ImGui::Text("Ping %d ms", v.ping_ms);
        if (v.state == NP_LOBBY_CONNECTED || v.state == NP_LOBBY_STARTING || v.state == NP_LOBBY_POST_MATCH)
            match_controls(lobby);
        ImGui::Separator();
        if (ImGui::Button("Leave")) lobby.leave();
    }
    ImGui::PopID();
}
