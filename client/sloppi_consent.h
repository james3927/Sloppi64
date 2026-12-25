#pragma once
// Which uploads the player allows, now. Replays and debug logs are separate in everything here.
//
// - Off counts at once. On counts only when the server has confirmed it.
// - Every decision has a number. An answer from the server changes a setting only if the player decided nothing after the question
//   was sent, so an old answer can never undo a newer "off".
// - The server has an id for each setting, random and never used twice: every change and every "off" gives it a new one. An "on" names the one
//   that belongs to what the player saw. So an "on" that reaches the server late can never undo a newer "off" either, wherever that was made.
// - A match is played under the permission that counts when its battle begins: the id that the server has for "on", and this session's permit.
//   Its uploads carry that permission, and may be sent only while it is valid here; the server compares the id once more. Turning a setting
//   off, signing in and signing out, and another id from the server end it for good. A later "on" is a new permission, for new matches.
// - Without an id nothing is ever on: an older server can't tell an old match from a new one.
// - An "off" the server has not confirmed is remembered for that account, also in the saved settings, until it has. A failed "on"
//   counts as an "off", because the setting shows OFF and nobody knows what the server stored.
// - A refusal is one account's. Only the server's answer to that account ends it, whoever else signs in on this PC. One that is made while
//   no account is known belongs to the account that signs in next.
// - If the saved refusals can't be read, nobody knows whose were in them. Every account then counts as having refused both kinds, until
//   it has signed in once more here.
//
// Not thread-safe: SloppiClient uses it under its mutex.

#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace sloppi {

enum Upload { kReplays, kDebug, kUploadKinds };

class Consent {
public:
    using Stamp = std::array<uint64_t, kUploadKinds>;
    struct Refusal {
        Upload kind;
        uint64_t decision;
    };
    struct Permission {
        uint64_t permit = 0; // this session's; 0: none
        std::string id;      // the server's
    };

    bool On(Upload kind) const { return settings_[kind].permit != 0; }
    bool Waiting(Upload kind) const { return settings_[kind].waiting; } // turned on, and not confirmed yet
    const std::string &Id(Upload kind) const { return settings_[kind].id; } // the server's, as last heard; "": unknown
    Permission Allows(Upload kind) const { return On(kind) ? Permission{settings_[kind].permit, settings_[kind].id} : Permission{}; }
    bool StillAllows(Upload kind, const Permission &p) const { return p.permit && settings_[kind].permit == p.permit && settings_[kind].id == p.id; }
    const std::string &Account() const { return account_; }

    // The player turns a setting on or off. The result names the decision for Confirmed and Failed; 0 means there is nothing to ask.
    uint64_t Decide(Upload kind, bool on) {
        Setting &s = settings_[kind];
        if (on && s.permit) return 0;
        s.decision = ++last_;
        s.permit = 0;
        s.waiting = on && !account_.empty();
        if (!on) refused_[account_][kind] = s.decision;
        else if (account_.empty()) refused_[account_][kind] = 0; // nobody to ask; the next account keeps its own setting
        return account_.empty() ? 0 : s.decision;
    }

    // The server stored this decision of this account. `id` is the setting's since then, or "" if the answer is about another session.
    void Confirmed(const std::string &account, Upload kind, uint64_t decision, bool on, const std::string &id) {
        uint64_t &refused = refused_[account][kind];
        Setting &s = settings_[kind];
        if (account == account_ && !id.empty()) s.id = id;
        if (!on) {
            if (refused == decision) refused = 0;
        } else if (account == account_ && s.decision == decision && s.waiting && !id.empty()) {
            refused = 0;
            s.waiting = false;
            s.permit = ++last_;
        }
    }

    // The server refused to turn it on, because something has changed since the player saw the setting. Nobody decided anything then.
    void Refused(const std::string &account, Upload kind, uint64_t decision) {
        Setting &s = settings_[kind];
        if (account != account_ || s.decision != decision || !s.waiting) return;
        s = Setting{};
        s.decision = ++last_;
    }

    // The server did not store it, or did not say so.
    void Failed(const std::string &account, Upload kind, uint64_t decision, bool on) {
        if (!on) return; // still refused; it is sent again
        if (account != account_) {
            refused_[account][kind] = ++last_;
        } else if (settings_[kind].decision == decision) {
            Decide(kind, false);
        }
    }

    // What to compare with once the server has answered a question asked now.
    Stamp Now() const { return {settings_[kReplays].decision, settings_[kDebug].decision}; }

    // The account's settings as the server had them, in the answer to a question asked at `asked`.
    void ServerSays(bool replays, bool debug, const Stamp &asked, const std::array<std::string, kUploadKinds> &ids) {
        const bool says[kUploadKinds] = {replays, debug};
        for (Upload kind : {kReplays, kDebug}) {
            Setting &s = settings_[kind];
            const bool other = std::exchange(s.id, ids[kind]) != ids[kind];
            if (s.decision != asked[kind] || s.waiting) continue;
            if (other) s.permit = 0;
            // "Off" here does not confirm a refusal: an older "on" may still be on its way to the server, in front of it.
            if (!says[kind] || s.id.empty()) s.permit = 0;
            else if (!refused_[account_][kind] && !s.permit) s.permit = ++last_;
        }
    }

    // Another session starts, for this or another account, or none ("" after signing out). Everything is off until the server says otherwise.
    void SignedIn(const std::string &account) {
        const auto before = account_.empty() ? refused_[account_] : Stamp{}; // refused while nobody was signed in
        if (account_.empty()) refused_.erase(account_);
        account_ = account;
        for (Upload kind : {kReplays, kDebug}) {
            settings_[kind] = Setting{};
            settings_[kind].decision = ++last_;
            if (before[kind]) refused_[account][kind] = before[kind];
        }
        if (lost_ && !account.empty() && known_.insert(account).second) Restore(account, true, true);
    }

    // Whether the server still has to hear that this account refuses this.
    bool Owes(const std::string &account, Upload kind) const {
        const auto found = refused_.find(account);
        return found != refused_.end() && found->second[kind];
    }

    // This account's refusals that the server has not confirmed.
    std::vector<Refusal> Refusals() const {
        std::vector<Refusal> out;
        const auto found = refused_.find(account_);
        if (account_.empty() || found == refused_.end()) return out;
        for (Upload kind : {kReplays, kDebug})
            if (found->second[kind]) out.push_back({kind, found->second[kind]});
        return out;
    }

    bool Refuses(Upload kind) const { // this account, and the server has not confirmed it
        const auto found = refused_.find(account_);
        return found != refused_.end() && found->second[kind];
    }

    // For the saved settings: account -> refused replays, refused debug.
    std::map<std::string, std::array<bool, kUploadKinds>> Saved() const {
        std::map<std::string, std::array<bool, kUploadKinds>> out;
        for (const auto &r : refused_)
            if (r.second[kReplays] || r.second[kDebug]) out[r.first] = {r.second[kReplays] != 0, r.second[kDebug] != 0};
        return out;
    }
    void Restore(const std::string &account, bool replays, bool debug) {
        if (replays) refused_[account][kReplays] = ++last_;
        if (debug) refused_[account][kDebug] = ++last_;
    }

    // Saved refusals can't be read. The accounts in `known` have signed in since; what they refuse is in Saved.
    void Lost(const std::set<std::string> &known = {}) {
        std::set<std::string> both;
        for (const auto &account : known)
            if (!lost_ || known_.count(account)) both.insert(account);
        known_ = std::move(both);
        lost_ = true;
    }
    const std::set<std::string> *KnownSinceLost() const { return lost_ ? &known_ : nullptr; }

private:
    struct Setting {
        uint64_t decision = 0; // the player's latest
        uint64_t permit = 0;   // not 0: on
        bool waiting = false;
        std::string id;        // the server's
    };
    std::array<Setting, kUploadKinds> settings_{};
    std::map<std::string, Stamp> refused_; // the decision that refused; 0 is none
    std::string account_;
    bool lost_ = false;           // some refusals can't be read
    std::set<std::string> known_; // then: the accounts that have signed in since
    uint64_t last_ = 0; // numbers decisions and permits; never reused
};

} // namespace sloppi
