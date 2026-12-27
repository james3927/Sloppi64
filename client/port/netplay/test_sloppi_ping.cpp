// The slow connection check (sloppi_ping.h) between made-up players, on a made-up clock and link.
#include "sloppi_ping.h"

#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>

using namespace sloppi::ping;

static int failures = 0;

static void Expect(bool ok, const char *what, int line) {
    if (ok) return;
    std::printf("FAIL line %d: %s\n", line, what);
    ++failures;
}
#define EXPECT(x) Expect((x), #x, __LINE__)

struct Net {
    struct Sent {
        int from, to;
        std::vector<uint8_t> data;
    };
    std::unique_ptr<Check> check[kPlayers];
    std::multimap<uint64_t, Sent> wire;
    int players, one_way[kPlayers] = {}; // milliseconds to and from each player (slot 0's is not used)
    int lose_percent = 0;
    bool cut[kPlayers][kPlayers] = {}; // [from][to]
    uint64_t now = 1000;

    Net(int n, int delay, bool ask) : players(n) {
        for (int i = 0; i < n; ++i) {
            check[i] = std::make_unique<Check>(i, n, ask, now);
            one_way[i] = delay;
        }
    }

    void Run(uint64_t milliseconds) {
        for (const uint64_t end = now + milliseconds; now < end; ++now) {
            while (!wire.empty() && wire.begin()->first <= now) {
                const Sent s = wire.begin()->second;
                wire.erase(wire.begin());
                if (check[s.to]) check[s.to]->Receive(s.from, s.data.data(), s.data.size(), now);
            }
            for (int i = 0; i < players; ++i) {
                if (!check[i]) continue;
                for (const Packet &p : check[i]->Tick(now)) {
                    if (cut[i][p.slot] || std::rand() % 100 < lose_percent) continue;
                    wire.insert({now + one_way[i ? i : p.slot], {i, p.slot, p.data}});
                }
            }
        }
    }

    State state(int i) const { return check[i]->state(); }
    int ms(int i) const { return check[i]->ms(); }
};

int main() {
    std::srand(20261226);
    { // a near pair: nobody is asked
        Net n(2, 20, true);
        n.Run(3000);
        EXPECT(n.state(0) == State::Go && n.state(1) == State::Go);
        EXPECT(n.ms(0) == 40 && n.ms(1) == 40);
    }
    { // a far pair: both are asked, and play when both say yes
        Net n(2, 85, true);
        n.Run(3000);
        EXPECT(n.state(0) == State::Asking && n.state(1) == State::Asking);
        EXPECT(n.ms(0) == 170 && n.ms(1) == 170);
        EXPECT(n.check[0]->seconds_left(n.now) > 10);
        n.check[0]->Answer(true);
        n.Run(1000);
        EXPECT(n.state(0) == State::Waiting && n.state(1) == State::Asking);
        n.check[1]->Answer(true);
        n.Run(1000);
        EXPECT(n.state(0) == State::Go && n.state(1) == State::Go);
    }
    { // exactly the limit is not slow
        Net n(2, 75, true);
        n.Run(3000);
        EXPECT(n.ms(0) == 150 && n.state(0) == State::Go && n.state(1) == State::Go);
    }
    for (int who = 0; who < 2; ++who) { // one says no, whichever it is
        Net n(2, 90, true);
        n.Run(3000);
        n.check[who]->Answer(false);
        n.Run(500);
        EXPECT(n.state(who) == State::Declined && n.state(1 - who) == State::TheyDeclined);
    }
    { // yes, then no while the other still thinks
        Net n(2, 90, true);
        n.Run(3000);
        n.check[0]->Answer(true);
        n.check[0]->Answer(false);
        n.Run(500);
        EXPECT(n.state(0) == State::Declined && n.state(1) == State::TheyDeclined);
    }
    { // no answer counts as no
        Net n(2, 90, true);
        n.Run(3000);
        n.check[0]->Answer(true);
        n.Run(kAnswerMs + 1000);
        EXPECT(n.state(1) == State::NoAnswer && n.state(0) == State::TheyDeclined);
        EXPECT(n.check[1]->seconds_left(n.now) == 0);
    }
    { // the other player vanishes while asked
        Net n(2, 90, true);
        n.Run(3000);
        n.check[1].reset();
        n.check[0]->Answer(true);
        n.Run(kTheirsMs);
        EXPECT(n.state(0) == State::TheyDeclined);
    }
    { // friend codes, rooms and sets: the number only
        Net n(2, 200, false);
        n.Run(4000);
        EXPECT(n.state(0) == State::Go && n.state(1) == State::Go && n.ms(0) == 400 && n.ms(1) == 400);
    }
    for (int round = 0; round < 200; ++round) { // packets get lost: both still end the same way
        Net n(2, 40 + round % 120, true);
        n.lose_percent = 30;
        n.Run(9000);
        for (int i = 0; i < 2; ++i)
            if (n.state(i) == State::Asking) n.check[i]->Answer(true);
        n.Run(2000);
        // In the client a player who has started sends the game, which is heard as their yes.
        for (int i = 0; i < 2; ++i)
            if (n.state(i) == State::Go) n.check[1 - i]->GameData(i);
        n.Run(200);
        EXPECT(n.state(0) == State::Go && n.state(1) == State::Go);
    }
    for (int old = 0; old < 2; ++old) { // the other program is older: it just starts the game
        Net n(2, 50, true);
        n.check[old].reset();
        n.Run(1500);
        n.check[1 - old]->GameData(old);
        n.Run(10);
        EXPECT(n.state(1 - old) == State::Go);
    }
    { // nothing at all from the other player: the game starts and finds out, nobody is asked
        Net n(2, 50, true);
        n.check[1].reset();
        n.Run(kSilenceMs + kWordMs + 500);
        EXPECT(n.state(0) == State::Go && n.ms(0) == -1);
    }
    { // the far player's probes arrive late, because they connected late
        Net n(2, 100, true);
        std::unique_ptr<Check> late = std::move(n.check[1]);
        n.Run(2500);
        n.check[1] = std::move(late);
        n.Run(2500);
        EXPECT(n.state(0) == State::Asking && n.state(1) == State::Asking && n.ms(0) == 200);
    }
    { // a game packet while asked is not this player's yes
        Net n(2, 90, true);
        n.Run(3000);
        n.check[0]->GameData(1);
        EXPECT(n.state(0) == State::Asking);
    }
    { // four in a room, one far away: everyone sees the worst number, nobody is asked
        Net n(4, 30, false);
        n.one_way[2] = 120;
        n.Run(5000);
        for (int i = 0; i < 4; ++i) EXPECT(n.state(i) == State::Go && n.ms(i) == 240);
    }
    { // noise is ignored
        Net n(2, 20, true);
        const uint8_t junk[7] = {9, 9, 9, 9, 9, 9, 9};
        for (size_t size = 0; size <= sizeof(junk); ++size) n.check[0]->Receive(1, junk, size, n.now);
        n.check[0]->Receive(5, junk, 5, n.now);
        n.check[0]->Receive(-1, junk, 5, n.now);
        n.check[0]->GameData(7);
        n.Run(3000);
        EXPECT(n.state(0) == State::Go);
    }
    std::printf("%d failures\n", failures);
    return failures ? 1 : 0;
}
