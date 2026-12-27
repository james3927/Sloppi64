#include "netplay_lobby.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); std::abort(); \
} } while (0)

namespace {

uint64_t now = 100;
uint64_t test_clock() { return now; }

struct FakePort {
    uint32_t build = 1234;
    bool tap_disabled = false, reject = false;
    NetplayPick picks[NETPLAY_MAX_PLAYERS]{};
    std::string addresses[NETPLAY_MAX_PLAYERS];
    int count = 0, stocks = 0, minutes = 0;
    int stage = -1, delay = -1, rollback = -1;
    int applies = 0, begins = 0, player = -1;
    std::vector<uint8_t> built, applied;
    uint16_t port = 0;
    uint64_t began_at = 0;
};

FakePort *active;

struct Player {
    FakePort port;
    netplay::Lobby lobby{test_clock};

    // Each call through this player sees that player's fake port API.
    netplay::Lobby *operator->() {
        active = &port;
        return &lobby;
    }
};

constexpr int fighters[] = {7, 21, 33};
constexpr int stages[] = {5, 19};

} // namespace

extern "C" {
void sloppi_client_poll(void) {}
void port_log(const char *, ...) {}
int sloppi_client_state(void) { return 0; }
uint32_t port_netplay_build_id(void) { return active->build; }
int port_netplay_fighter_count(void) { return 3; }
const char *port_netplay_fighter_name(int i) {
    static const char *names[] = {"Red", "Green", "Blue"};
    return names[i];
}
int port_netplay_fighter_kind(int i) { return fighters[i]; }
int port_netplay_costume_count(int kind) { return kind == 33 ? 2 : 4; }
int port_netplay_stage_count(void) { return 2; }
const char *port_netplay_stage_name(int i) { return i == 0 ? "Island" : "Bridge"; }
int port_netplay_stage_kind(int i) { return stages[i]; }
int port_netplay_tap_jump_disabled_local(void) { return active->tap_disabled; }

uint32_t port_netplay_build_config(const NetplayPick *picks, int count, int stage, int delay,
                                   int rollback, int stocks, int minutes, uint32_t seed, uint8_t *out, uint32_t cap) {
    CHECK(cap >= 1800);
    uint8_t costumes[NETPLAY_MAX_PLAYERS];
    if (!netplay::match_costumes(picks, count, costumes)) return 0;
    for (int i = 0; i < count; ++i) {
        active->picks[i] = picks[i];
        active->picks[i].costume = costumes[i];
    }
    active->stocks = stocks;
    active->minutes = minutes;
    active->stage = stage;
    active->delay = delay;
    active->rollback = rollback;
    for (int i = 0; i < 1800; ++i) out[i] = uint8_t(i * 17 + 3);
    std::memcpy(out, "TEST", 4);
    std::memcpy(out + 4, &seed, sizeof(seed));
    active->built.assign(out, out + 1800);
    return 1800;
}

int port_netplay_apply_config(const uint8_t *cfg, uint32_t len, int count) {
    ++active->applies;
    active->count = count;
    active->applied.assign(cfg, cfg + len);
    return !active->reject;
}

void port_netplay_cancel_config(void) {}

void port_netplay_set_online_opponent(const char *) {}

int port_netplay_begin_online(int player, const char *const *addresses, int count, uint16_t port, int) {
    port_netplay_begin_match(player, addresses, count, port); /* the tests count it as a begin */
    return 0;
}

void port_netplay_begin_match(int player, const char *const *addresses, int count, uint16_t port) {
    ++active->begins;
    active->player = player;
    CHECK(count == active->count && player >= 0 && player < count);
    for (int i = 0; i < count; ++i) active->addresses[i] = addresses[i];
    active->port = port;
    active->began_at = now;
    // Stand in for GekkoNet binding the same port immediately, inside the callback.
    netplay::Lobby probe(test_clock);
    probe.host(port);
    CHECK(probe.view().state == NP_LOBBY_HOSTING);
}
} // extern "C"

namespace {

struct Pair {
    Player host, guest;

    void pump() {
        for (int i = 0; i < 16; ++i) {
            host->poll();
            guest->poll();
        }
    }

    void advance(int ms) {
        now += ms;
        pump();
    }

    void connect() {
        host->host(7300, 2);
        CHECK(host->view().state == NP_LOBBY_HOSTING);
        guest->join("127.0.0.1:7300", 7301);
        CHECK(guest->view().state == NP_LOBBY_JOINING);
        pump();
        CHECK(host->view().state == NP_LOBBY_CONNECTED);
        CHECK(guest->view().state == NP_LOBBY_CONNECTED);
        CHECK(host->view().ping_ms >= 0 && guest->view().ping_ms >= 0);
        CHECK(guest->view().delay == 1 && guest->view().rollback_frames == 7);
    }

    void ready() {
        host->set_pick(33, 1, true);
        guest->set_pick(33, 1, true);
        pump();
        CHECK(host->view().can_start());
        CHECK(!guest->view().can_start());
    }

    void start() {
        int matches = host.port.begins;
        int applies = guest.port.applies;
        uint64_t start_time = now;
        host->start();
        CHECK(host->view().state == NP_LOBBY_STARTING);
        CHECK(host.port.built.size() == 1800 && host.port.applied == host.port.built);
        pump();
        CHECK(guest->view().state == NP_LOBBY_STARTING);
        CHECK(guest.port.applied == host.port.built && guest.port.applies == applies + 1);
        advance(19);
        advance(1);
        advance(19);
        CHECK(guest.port.begins == matches);
        advance(1);
        CHECK(guest->view().state == NP_LOBBY_IN_MATCH);
        CHECK(guest.port.begins == matches + 1 && guest.port.began_at == start_time + 40);
        advance(109);
        CHECK(host.port.begins == matches);
        advance(1);
        CHECK(host->view().state == NP_LOBBY_IN_MATCH);
        CHECK(host.port.begins == matches + 1 && host.port.began_at == start_time + 150);
        CHECK(host.port.player == 0 && host.port.port == 7300 && host.port.addresses[1] == "127.0.0.1:7301");
        CHECK(guest.port.player == 1 && guest.port.port == 7301 && guest.port.addresses[0] == "127.0.0.1:7300");
    }
};

void match_and_rematch() {
    Pair p;
    p.connect();
    auto &h = p.host;
    auto &g = p.guest;
    h->start();
    CHECK(h.port.applies == 0);
    g->set_settings(19, 4, 0);
    CHECK(g->view().stage_kind == 5);
    h->set_settings(19, 4, 0);
    h->set_settings(5, 5, 9);
    g.port.tap_disabled = true;
    g->set_pick(21, 2, false);
    p.pump();
    CHECK(h->view().picks[1].fkind == 21 && h->view().picks[1].costume == 2);
    CHECK(g->view().stage_kind == 19 && g->view().delay == 4 && g->view().rollback_frames == 0);
    p.ready();
    g->start();
    CHECK(g.port.applies == 0);
    p.start();
    CHECK(h.port.stage == 19 && h.port.delay == 4 && h.port.rollback == 0);
    CHECK(h.port.picks[0].fkind == 33 && h.port.picks[1].fkind == 33);
    CHECK(h.port.picks[0].costume == 1 && h.port.picks[1].costume == 0);
    CHECK(!h.port.picks[0].tap_jump_disabled && h.port.picks[1].tap_jump_disabled);

    p.advance(10000);
    h->on_match_end(0);
    CHECK(h->view().state == NP_LOBBY_POST_MATCH);
    p.advance(500);
    g->on_match_end(0);
    p.advance(250);
    for (auto *player : {&h, &g}) {
        const auto &v = player->lobby.view();
        CHECK(v.state == NP_LOBBY_CONNECTED && std::strstr(v.last_result, "normally"));
        CHECK(v.player_count == 2);
        for (int i = 0; i < v.player_count; ++i)
            CHECK(v.picks[i].fkind == 33 && v.picks[i].costume == 1 && !v.picks[i].ready);
    }

    p.ready();
    p.start();
    h->on_match_end(2);
    g->on_match_end(1);
    p.advance(250);
    CHECK(std::strstr(h->view().last_result, "Desync"));
    CHECK(std::strstr(g->view().last_result, "disconnected"));
    g->leave();
    p.pump();
    CHECK(h->view().state == NP_LOBBY_IDLE && std::strstr(h->view().status, "left"));
    std::puts("PASS two 1800-byte matches, handoff timing, port reuse, post-match resync and BYE");
}

void rejected_starts() {
    Pair p;
    p.connect();
    p.ready();
    auto &h = p.host;
    auto &g = p.guest;
    g->set_pick(7, 0, false); // Host has not yet seen the change.
    h->start();
    p.pump();
    CHECK(g.port.applies == 0 && std::strstr(h->view().status, "pick changed"));

    p.ready();
    g.port.reject = true;
    h->start();
    p.advance(100); // Also exercise duplicate chunks before the host sees any chunk ACK.
    CHECK(g.port.applies == 1);
    CHECK(std::strstr(h->view().status, "could not apply"));
    CHECK(h->view().state == NP_LOBBY_CONNECTED && g->view().state == NP_LOBBY_CONNECTED);
    CHECK(!h->view().can_start() && !h.port.begins && !g.port.begins);
    g.port.reject = false;
    h.port.reject = true;
    p.ready();
    h->start();
    p.pump();
    CHECK(std::strstr(h->view().status, "locally") && g.port.applies == 1);
    h.port.reject = false;
    p.ready();
    p.start();
    h->leave();
    CHECK(h->view().state == NP_LOBBY_IN_MATCH);
    g->on_match_end(0);
    h->on_match_end(0);
    p.pump();
    CHECK(h->view().state == NP_LOBBY_IDLE && g->view().state == NP_LOBBY_IDLE);
    std::puts("PASS changed pick and config rejection, duplicate chunks and retry");
}

// Forward actual UDP packets through a loopback socket, losing chunk 0 and the
// first two final ACKs. Chunk 1 has to survive reordering and be ACKed separately.
void packet_loss() {
    Pair p;
    p.host->host(7300);
    auto relay = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
#ifdef _WIN32
    u_long nonblocking = 1;
    CHECK(relay != INVALID_SOCKET && ioctlsocket(relay, FIONBIO, &nonblocking) == 0);
    int len = sizeof(sockaddr_in);
#else
    CHECK(relay >= 0 && fcntl(relay, F_SETFL, O_NONBLOCK) == 0);
    socklen_t len = sizeof(sockaddr_in);
#endif
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    CHECK(bind(relay, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == 0);
    CHECK(getsockname(relay, reinterpret_cast<sockaddr *>(&addr), &len) == 0);
    std::string endpoint = "127.0.0.1:" + std::to_string(ntohs(addr.sin_port));
    p.guest->join(endpoint.c_str(), 7301);

    int chunks[2]{};
    std::vector<uint64_t> acks;
    auto step = [&](int ms) {
        now += ms;
        for (int i = 0; i < 32; ++i) {
            p.host->poll();
            p.guest->poll();
            char buf[1100];
            int n = int(recvfrom(relay, buf, sizeof(buf), 0, reinterpret_cast<sockaddr *>(&addr), &len));
            if (n < 0) continue;
            CHECK(n >= 14 && !std::memcmp(buf, "SRNL", 4) && buf[5] == 2);
            if (buf[4] == 6) { // START
                CHECK(n >= 28 && buf[27] == 2);
                int index = uint8_t(buf[26]);
                CHECK(index <= 1 && n == 28 + (index ? 800 : 1000));
                if (++chunks[index] == 1 && index == 0) continue;
            } else if (buf[4] == 8) { // START_ACK
                acks.push_back(now);
                if (acks.size() <= 2) continue;
            }
            addr.sin_port = htons(ntohs(addr.sin_port) == 7300 ? 7301 : 7300);
            CHECK(sendto(relay, buf, n, 0, reinterpret_cast<sockaddr *>(&addr), len) == n);
        }
    };
    step(0);
    p.host->set_pick(7, 0, true);
    p.guest->set_pick(21, 1, true);
    step(0);
    p.host->start();
    step(0);
    step(99);
    CHECK(chunks[0] == 1 && chunks[1] == 1 && !p.guest.port.applies);
    step(1);
    CHECK(chunks[0] == 2 && chunks[1] == 1);
    CHECK(p.guest.port.applies == 1 && p.guest.port.applied == p.host.port.built);
    step(20);
    step(20);
    CHECK(acks.size() == 3 && acks[0] == now - 40 && acks[1] == now - 20 && acks[2] == now);
    CHECK(!p.guest.port.begins && !p.host.port.begins);
    step(40); // Wait for the host's COMMIT before handing off.
    CHECK(p.guest.port.begins == 1 && !p.host.port.begins);
    step(110);
    CHECK(p.host.port.begins == 1 && chunks[0] == 2 && chunks[1] == 1);
#ifdef _WIN32
    closesocket(relay);
#else
    close(relay);
#endif
    std::puts("PASS selective 100 ms retry, out-of-order chunks and two lost START_ACKs");
}

void connection_errors() {
    Pair p;
    auto &h = p.host;
    auto &g = p.guest;
    h->host(7300);
    g->join("127.0.0.1:65536", 7301);
    CHECK(g->view().state == NP_LOBBY_ERROR);
    g.port.build++;
    g->join("127.0.0.1:7300", 7301);
    p.pump();
    CHECK(g->view().state == NP_LOBBY_ERROR && h->view().state == NP_LOBBY_HOSTING);
    CHECK(std::strstr(g->view().status, "different build") && std::strstr(h->view().status, "different build"));
    CHECK(g->view().failure && std::strstr(g->view().failure, "different build"));
    CHECK(h->view().failure && std::strstr(h->view().failure, "different build"));
    h->leave();
    CHECK(!h->view().failure); // the player's own leave is no failure
    g.port.build--;
    p.connect();
    CHECK(!h->view().failure && !g->view().failure);
    now += 4999;
    h->poll();
    CHECK(h->view().state == NP_LOBBY_CONNECTED);
    ++now;
    h->poll();
    CHECK(h->view().state == NP_LOBBY_IDLE && std::strcmp(h->view().status, "connection lost") == 0);
    g->leave();
    g->join("127.0.0.1", 7301);
    CHECK(g->view().addresses[0] == "127.0.0.1:7000");
    p.advance(29999);
    CHECK(g->view().state == NP_LOBBY_JOINING);  // a busy host may take this long (netplay_lobby.cpp)
    p.advance(1);
    CHECK(g->view().state == NP_LOBBY_IDLE && std::strstr(g->view().status, "firewall"));
    std::puts("PASS address validation, build mismatch, timeouts and firewall hint");
}

void mesh(int count) {
    Player players[NETPLAY_MAX_PLAYERS + 1];
    auto &h = players[0];
    auto pump = [&](int ms = 0) {
        now += ms;
        for (int repeat = 0; repeat < 16; ++repeat)
            for (auto &p : players) p->poll();
    };
    h->host(7300, count);
    for (int i = 1; i <= count; ++i) {
        players[i]->join("127.0.0.1:7300", 7300 + i);
        pump();
    }
    CHECK(players[count]->view().state == NP_LOBBY_ERROR);
    CHECK(h->view().player_count == count);
    players[2]->set_pick(21, 2, true);
    pump();
    players[1]->leave();
    pump();
    CHECK(h->view().player_count == count - 1);
    CHECK(players[2]->view().local_player == 1 && h->view().picks[1].costume == 2);
    players[1]->join("127.0.0.1:7300", 7301);
    pump();
    CHECK(players[1]->view().local_player == count - 1);
    h->set_rules(3, 5);
    players[2].port.tap_disabled = true;
    for (int i = 0; i < count; ++i) players[i]->set_pick(33, 0, true);
    pump();
    CHECK(h->view().can_start());
    h->start(); // Only two costumes available.
    pump();
    CHECK(!h->view().can_start() && h.port.applies == 0);

    for (int round = 0; round < 3; ++round) {
        for (int i = 0; i < count - 1; ++i) players[i]->set_pick(7, 3, true);
        players[count - 1]->set_pick(7, 3, false);
        pump();
        CHECK(!h->view().can_start());
        players[count - 1]->set_pick(7, 3, true);
        pump();
        CHECK(h->view().can_start());
        players[count - 1].port.reject = (round == 0);
        h->start();
        pump();
        pump(150);
        for (int i = 0; i < count; ++i) {
            const auto &v = players[i]->view();
            CHECK(v.player_count == count && v.max_players == count);
            CHECK(v.stocks == 3 && v.minutes == 5 && v.picks[1].tap_jump_disabled);
            if (round == 0) {
                CHECK(v.state == NP_LOBBY_CONNECTED && !players[i].port.begins);
                continue;
            }
            const auto &port = players[i].port;
            CHECK(v.state == NP_LOBBY_IN_MATCH && port.begins == round && port.count == count);
            CHECK(port.applied == h.port.built && port.player == v.local_player);
            for (int j = 0; j < count; ++j) {
                CHECK(h.port.picks[j].costume == (3 + j) % 4 && v.picks[j].costume == 3);
                CHECK(!v.tags[j].empty() && v.tags[j] == h.lobby.view().tags[j]);
                int remote = j == 0 ? 0 : j == count - 1 ? 1 : j + 1;
                if (remote != i) CHECK(port.addresses[j] == "127.0.0.1:" + std::to_string(7300 + remote));
            }
        }
        if (round == 0) continue;
        for (int i = 0; i < count; ++i) players[i]->on_match_end(0);
        pump(250);
        for (int i = 0; i < count; ++i) {
            const auto &v = players[i]->view();
            CHECK(v.state == NP_LOBBY_CONNECTED && v.player_count == count);
            for (int j = 0; j < count; ++j) CHECK(!v.picks[j].ready && v.picks[j].costume == 3);
        }
    }
    std::printf("PASS %d-player capacity, compaction, rejection, mesh and rematch\n", count);
}

} // namespace

int main() {
    CHECK(port_netplay_lobby_state() == NP_LOBBY_IDLE && !port_netplay_lobby_in_match());
    port_netplay_lobby_poll();
    match_and_rematch();
    rejected_starts();
    packet_loss();
    connection_errors();
    mesh(3);
    mesh(4);
    std::puts("ALL LOBBY TESTS PASSED");
    return 0;
}
