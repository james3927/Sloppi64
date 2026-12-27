// When the game asks about a watch link, and when it must not (sloppi_watch.cpp). No window, no game, no network.
#include "sloppi_watch.h"

#include <cstdio>
#include <string>

using namespace sloppi::watch;
using sloppi::link::Inbox;

static int failures = 0;
static void Expect(bool ok, const std::string &what) {
    if (ok) return;
    std::printf("FAIL %s\n", what.c_str());
    ++failures;
}

static const std::string kId = "0b0f4c1e-1111-4222-8333-944445555666", kOther = "ffffffff-0000-4000-a000-000000000000";

static Now Idle() {
    Now now;
    now.signed_in = now.online = true;
    return now;
}

struct Game {
    uint64_t clock = 1000;
    Inbox inbox{[this] { return clock; }};
    Flow flow{inbox, [this] { return clock; }};
    Do Tick(const Now &now, unsigned pressed = 0) { return flow.Tick(now, pressed); }
    bool Asks() const { return flow.show() == Show::AskWatch; }
    bool Says(const char *note) const { return flow.show() == Show::Note && std::string(flow.note()) == note; }
};

static void AsksAndWatches() {
    Game game;
    Expect(game.Tick(Idle()) == Do::Nothing && game.flow.show() == Show::Nothing, "something shows without a link");
    game.inbox.Offer(kId);
    Expect(game.Tick(Idle(), kYes) == Do::Nothing && game.Asks() && game.flow.id() == kId, "it does not ask first");
    Expect(game.flow.takes_pads(), "the question takes no pads");
    Expect(game.Tick(Idle()) == Do::Nothing && game.Asks(), "it watches without an answer");
    Expect(game.Tick(Idle(), kYes) == Do::Request && game.flow.id() == kId, "A does not ask the server");
    Now now = Idle();
    now.spectate = Spectate::Joining;
    Expect(game.Tick(now) == Do::Nothing && game.flow.show() == Show::Joining, "joining is not shown");
    now.spectate = Spectate::Watching;
    game.Tick(now);
    Expect(game.flow.show() == Show::Nothing && !game.flow.takes_pads(), "a box stays over the match");
    game.inbox.Offer(kOther);
    game.Tick(Idle());
    Expect(game.Asks() && game.flow.id() == kOther, "the next link is not asked about");

    // The battle starts: the box goes even before the client says Watching.
    game.Tick(Idle(), kYes);
    now.spectate = Spectate::Joining;
    now.scene = Scene::Playing;
    game.Tick(now);
    Expect(game.flow.show() == Show::Nothing, "a box stays over the battle");
}

static void SaysNo() {
    for (const unsigned pressed : {kNo, kNo | kYes}) {
        Game game;
        game.inbox.Offer(kId);
        game.Tick(Idle());
        Expect(game.Tick(Idle(), pressed) == Do::Nothing && game.flow.show() == Show::Nothing, "B does not close the question");
        game.Tick(Idle());
        Expect(game.flow.show() == Show::Nothing, "it asks again after a no");
    }
    Game game;
    game.inbox.Offer(kId);
    game.Tick(Idle());
    game.Tick(Idle(), kYes);
    Now now = Idle();
    now.spectate = Spectate::Joining;
    Expect(game.Tick(now, kNo) == Do::Leave && game.flow.show() == Show::Nothing, "B does not stop a join");
}

static void Refused() {
    Game game;
    game.inbox.Offer(kId);
    game.Tick(Idle());
    game.Tick(Idle(), kYes);
    game.Tick(Idle()); // the client dropped the request
    Expect(game.flow.show() == Show::Refused && game.flow.takes_pads(), "a refusal is not said");
    game.Tick(Idle());
    Expect(game.flow.show() == Show::Refused, "the refusal goes by itself");
    game.Tick(Idle(), kYes);
    Expect(game.flow.show() == Show::Nothing, "A does not close the refusal");
    game.inbox.Offer(kOther);
    game.Tick(Idle());
    Expect(game.Asks(), "after a refusal no link is asked about");
}

// A link never leaves or interrupts anything.
static void Busy() {
    Now searching = Idle(), playing = Idle(), watching = Idle();
    searching.busy = true;
    searching.online = false;
    playing.scene = Scene::Playing;
    watching.spectate = Spectate::Watching;
    for (const Now &now : {searching, playing, watching}) {
        Game game;
        game.inbox.Offer(kId);
        Expect(game.Tick(now, kYes) == Do::Nothing && game.Says(kFinishFirst) && !game.flow.takes_pads(), "a busy game is asked or left");
        game.Tick(Idle());
        Expect(!game.Asks(), "a link from a busy time comes back");
        game.clock += Flow::kNoteMs;
        game.Tick(Idle());
        Expect(game.flow.show() == Show::Nothing, "the line stays for ever");
        game.inbox.Offer(kOther);
        game.Tick(Idle());
        Expect(game.Asks(), "after a busy time no link is asked about");
    }
    for (const Now &now : {searching, playing}) { // busy while the question is on the screen
        Game game;
        game.inbox.Offer(kId);
        game.Tick(Idle());
        Expect(game.Tick(now, kYes) == Do::Nothing && game.Says(kFinishFirst), "A counts although the game got busy");
    }
}

static void Waits() {
    Now signed_out = Idle(), menu = Idle(), connecting = Idle(), held = Idle();
    signed_out.signed_in = signed_out.online = false;
    menu.scene = Scene::Menu;
    connecting.online = false;
    held.held = true;
    const struct {
        Now now;
        const char *says;
    } cases[] = {{signed_out, kSignIn}, {menu, kMainMenu}, {connecting, nullptr}, {held, nullptr}};
    for (const auto &c : cases) {
        Game game;
        game.inbox.Offer(kId);
        game.Tick(c.now, kYes);
        Expect(c.says ? game.Says(c.says) : game.flow.show() == Show::Nothing, std::string("the wrong line: ") + (c.says ? c.says : "none"));
        Expect(!game.flow.takes_pads(), "a waiting link takes the pads");
        game.clock += 60000;
        game.Tick(Idle());
        Expect(game.Asks() && game.flow.id() == kId, "a waiting link is lost");
    }
    Game game; // after two minutes it is forgotten
    game.inbox.Offer(kId);
    game.Tick(signed_out);
    game.clock += Inbox::kKeptMs + 1;
    game.Tick(Idle());
    game.clock += Flow::kNoteMs;
    game.Tick(Idle());
    Expect(game.flow.show() == Show::Nothing, "an old link is asked about");
}

// The one-time question before the game writes its link into Windows.
static void Links() {
    Now release = Idle();
    release.may_register = true;
    {
        Game game;
        game.Tick(release);
        Expect(game.flow.show() == Show::AskLinks && game.flow.takes_pads(), "it does not ask about links");
        Expect(game.Tick(release) == Do::Nothing && game.flow.show() == Show::AskLinks, "it decides without an answer");
        Expect(game.Tick(release, kYes) == Do::LinksOn && game.flow.show() == Show::Nothing, "A does not turn links on");
    }
    for (const unsigned pressed : {kNo, kNo | kYes}) {
        Game game;
        game.Tick(release);
        Expect(game.Tick(release, pressed) == Do::LinksOff, "B does not leave links off");
    }
    Now never[] = {Idle(), release, release, release, release, release, release, release, release};
    never[1].links = 0;
    never[2].links = 1;
    never[3].online = false;
    never[4].busy = true;
    never[5].scene = Scene::Menu;
    never[6].scene = Scene::Playing;
    never[7].spectate = Spectate::Watching;
    never[8].held = true;
    for (size_t i = 0; i < sizeof(never) / sizeof(never[0]); ++i) {
        Game game;
        game.Tick(never[i], kYes);
        Expect(game.flow.show() == Show::Nothing, "asks about links when it must not, case " + std::to_string(i));
    }
    Game game; // a link from the website comes first
    game.inbox.Offer(kId);
    game.Tick(release);
    Expect(game.Asks(), "the question about links hides the match's");
    Game busy;
    busy.Tick(release);
    Now now = release;
    now.busy = true;
    Expect(busy.Tick(now, kYes) == Do::Nothing && busy.flow.show() == Show::Nothing, "answered for a busy player");
    busy.Tick(release);
    Expect(busy.flow.show() == Show::AskLinks, "an unanswered question is not asked again");
}

int main() {
    AsksAndWatches();
    SaysNo();
    Refused();
    Busy();
    Waits();
    Links();
    if (failures) return 1;
    std::printf("watch tests passed\n");
    return 0;
}
