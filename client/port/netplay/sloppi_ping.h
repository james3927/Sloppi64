/*
 * sloppi_ping.h - the ping between paired players, measured after they are connected and before the match starts, and
 * the question about a slow connection. No sockets and no screen: the adapter passes packets in and out on its own
 * thread (sloppi_adapter.cpp), so that every order of loss and delay can be tested (test_sloppi_ping.cpp).
 *
 * Slot 0 measures and decides: it sends probes, the others echo them, and it then tells everyone the number and whether
 * the players are asked. Each player's answer travels the same way. The match starts when everyone has said yes; a
 * player who is not asked says yes by themselves. A packet of the game itself from a player means that they have
 * started, or that their program is older than this check.
 */
#ifndef PORT_NETPLAY_SLOPPI_PING_H
#define PORT_NETPLAY_SLOPPI_PING_H

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace sloppi::ping {

constexpr int kPlayers = 4;
constexpr int kSlowMs = 150; // above this, Quick Play asks before the match
constexpr int kSamples = 10;
constexpr uint64_t kEveryMs = 100; // between probes, and between repeats of what was decided
constexpr uint64_t kMeasureMs = 2000;
constexpr uint64_t kSilenceMs = 6000; // no number by then: the match starts without one
constexpr uint64_t kWordMs = 3000;    // nobody is asked: the others' word is not waited for longer
constexpr uint64_t kAnswerMs = 15000; // no answer by then counts as no
constexpr uint64_t kTheirsMs = 20000; // and the other player's answer must be here by then

enum class State {
    Measuring,
    Asking,      // the question is on the screen
    Waiting,     // this player is ready; somebody else has not answered
    Go,          // start the match
    Declined,    // this player said no
    NoAnswer,    // this player did not answer in time
    TheyDeclined // another player said no, or never answered
};

struct Packet {
    int slot;
    std::vector<uint8_t> data;
};

class Check {
public:
    // ask: slot 0 may put the question (Quick Play only). Every player passes their own; slot 0's counts.
    Check(int local_slot, int players, bool ask, uint64_t now, int slow_ms = kSlowMs)
        : slot_(local_slot), players_(std::clamp(players, 2, kPlayers)), slow_ms_(slow_ms), may_ask_(ask), began_(now) {}

    void Receive(int slot, const void *data, size_t size, uint64_t now) {
        const auto *p = static_cast<const uint8_t *>(data);
        if (slot < 0 || slot >= players_ || slot == slot_ || !p || size != 5) return;
        if (p[0] == kProbe) {
            heard_[slot] = true;
            if (echoes_.size() < 64) echoes_.push_back({slot, {kEcho, p[1], p[2], p[3], p[4]}});
        } else if (p[0] == kEcho) {
            heard_[slot] = true;
            const uint32_t n = uint32_t(p[1]) << 24 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 8 | p[4];
            if (slot_ == 0 && state_ == State::Measuring && n < seq_ && seq_ - n <= kKept &&
                int(samples_[slot].size()) < kSamples)
                samples_[slot].push_back(int(now - probes_[n % kKept]));
        } else if (p[0] == kTold) {
            heard_[slot] = true;
            const uint16_t ms = uint16_t(p[1] << 8 | p[2]);
            if (slot == 0) Decide(ms == kUnknown ? -1 : ms, p[3] != 0, now);
            if (p[4] == 1 || p[4] == 2) theirs_[slot] = p[4];
            Settle();
        }
    }

    void GameData(int slot) {
        if (slot < 0 || slot >= players_ || slot == slot_ || done()) return;
        // A player of this version starts only when everyone has said yes: what they said was lost on the way.
        if (heard_[slot] && mine_ != 1) return;
        theirs_[slot] = 1;
        if (state_ == State::Measuring) {
            mine_ = 1;
            state_ = State::Waiting;
        }
        Settle();
    }

    void Answer(bool yes) {
        const bool changed_mind = state_ == State::Waiting && !yes && asked_;
        if (state_ != State::Asking && !changed_mind) return;
        mine_ = yes ? 1 : 2;
        sent_ = 0;
        state_ = yes ? State::Waiting : State::Declined;
        Settle();
    }

    // What to send now.
    std::vector<Packet> Tick(uint64_t now) {
        std::vector<Packet> out = std::move(echoes_);
        echoes_.clear();
        if (state_ == State::Measuring) Measure(now);
        if (state_ == State::Asking && now - decided_ >= kAnswerMs) {
            mine_ = 2;
            sent_ = 0;
            state_ = State::NoAnswer;
        }
        if (state_ == State::Waiting && asked_ && now - decided_ >= kTheirsMs) state_ = State::TheyDeclined;
        if (state_ == State::Waiting && !asked_ && now - decided_ >= kWordMs) state_ = State::Go; // the game will tell

        if (sent_ && now - sent_ < kEveryMs) return out;
        sent_ = now;
        if (state_ == State::Measuring) {
            if (slot_ != 0) return out;
            probes_[seq_ % kKept] = now;
            const std::vector<uint8_t> probe = {kProbe, uint8_t(seq_ >> 24), uint8_t(seq_ >> 16), uint8_t(seq_ >> 8),
                                                uint8_t(seq_)};
            ++seq_;
            for (int i = 1; i < players_; ++i) out.push_back({i, probe});
        } else {
            for (Packet &packet : Farewell()) out.push_back(std::move(packet));
        }
        return out;
    }

    // What was decided and answered, for the last time before the check stops.
    std::vector<Packet> Farewell() const {
        std::vector<Packet> out;
        if (state_ == State::Measuring) return out;
        const uint16_t ms = ms_ < 0 ? kUnknown : uint16_t((std::min)(ms_, int(kUnknown) - 1));
        for (int i = 0; i < players_; ++i)
            if (i != slot_) out.push_back({i, {kTold, uint8_t(ms >> 8), uint8_t(ms), uint8_t(asked_), uint8_t(mine_)}});
        return out;
    }

    State state() const { return state_; }
    bool done() const { return state_ >= State::Go; }
    int ms() const { return ms_; } // -1 while unknown
    int seconds_left(uint64_t now) const {
        if (state_ != State::Asking || now >= decided_ + kAnswerMs) return 0;
        return int((decided_ + kAnswerMs - now + 999) / 1000);
    }

private:
    // Each message is 5 bytes. Probe and echo: type, number. Told: type, ms (2 bytes, 0xFFFF unknown), asked, answer.
    static constexpr uint8_t kProbe = 1, kEcho = 2, kTold = 3;
    static constexpr uint16_t kUnknown = 0xFFFF;
    static constexpr uint32_t kKept = 128; // probes remembered: 12 s of them

    void Measure(uint64_t now) {
        if (slot_ != 0) {
            if (now - began_ >= kSilenceMs + 1000) Decide(-1, false, now);
            return;
        }
        int worst = -1, fewest = kSamples;
        bool everyone = true;
        for (int i = 1; i < players_; ++i) {
            fewest = (std::min)(fewest, int(samples_[i].size()));
            everyone = everyone && !samples_[i].empty();
            if (samples_[i].empty()) continue;
            std::vector<int> sorted = samples_[i];
            std::sort(sorted.begin(), sorted.end());
            worst = (std::max)(worst, sorted[sorted.size() / 2]); // the worst player's middle value
        }
        if (fewest >= kSamples || (everyone && now - began_ >= kMeasureMs) || now - began_ >= kSilenceMs)
            Decide(worst, may_ask_ && everyone && worst > slow_ms_, now);
    }

    // The number is in: ask, or be ready at once.
    void Decide(int ms, bool ask, uint64_t now) {
        if (state_ != State::Measuring) return;
        ms_ = ms;
        asked_ = ask;
        decided_ = now;
        sent_ = 0; // say so at once
        if (ask) state_ = State::Asking;
        else {
            mine_ = 1;
            state_ = State::Waiting;
        }
        Settle();
    }

    void Settle() {
        if (done() || state_ == State::Measuring) return;
        bool all = true;
        for (int i = 0; i < players_; ++i) {
            if (i == slot_) continue;
            if (theirs_[i] == 2) {
                state_ = State::TheyDeclined;
                return;
            }
            all = all && theirs_[i] == 1;
        }
        if (state_ == State::Waiting && all) state_ = State::Go;
    }

    int slot_, players_, slow_ms_;
    bool may_ask_, asked_ = false;
    uint64_t began_, decided_ = 0, sent_ = 0;
    uint32_t seq_ = 0;
    int ms_ = -1;
    int mine_ = 0;              // 0 no answer yet, 1 yes, 2 no
    int theirs_[kPlayers] = {}; // the same for the others
    bool heard_[kPlayers] = {}; // they have sent a message of this check
    uint64_t probes_[kKept] = {};
    std::vector<int> samples_[kPlayers];
    std::vector<Packet> echoes_;
    State state_ = State::Measuring;
};

} // namespace sloppi::ping

#endif
