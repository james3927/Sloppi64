#include "sloppi_watch.h"

#include <chrono>

namespace sloppi::watch {

Flow::Flow(link::Inbox &inbox, std::function<uint64_t()> now_ms) : inbox_(inbox), now_(std::move(now_ms)) {
    if (!now_)
        now_ = [] {
            return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        };
}

void Flow::Note(const char *text) {
    show_ = Show::Note;
    note_ = text;
    until_ = now_() + kNoteMs;
}

// The question about a match is over: the next link may ask.
void Flow::Close() {
    inbox_.Answered();
    show_ = Show::Nothing;
    id_.clear();
}

Do Flow::Tick(const Now &now, unsigned pressed) {
    const bool cannot = now.busy || now.scene == Scene::Playing;
    switch (show_) {
    case Show::Nothing:
    case Show::Note:
        if (show_ == Show::Note && now_() >= until_) show_ = Show::Nothing;
        if (now.held) break;
        if (inbox_.Waiting()) {
            if (cannot || now.spectate != Spectate::None) { // never leaves or interrupts anything: the link is forgotten
                inbox_.Take();
                Close();
                Note(kFinishFirst);
            } else if (!now.signed_in) {
                Note(kSignIn);
            } else if (now.scene == Scene::Menu) {
                Note(kMainMenu);
            } else if (now.online) { // else still connecting: the link waits
                id_ = inbox_.Take();
                if (!id_.empty()) show_ = Show::AskWatch;
            }
        } else if (now.may_register && now.links < 0 && now.online && !cannot && now.scene == Scene::Free &&
                   now.spectate == Spectate::None) {
            show_ = Show::AskLinks;
        }
        break;

    case Show::AskLinks:
        if (cannot || now.scene != Scene::Free) {
            show_ = Show::Nothing; // not answered: asked again later
        } else if (pressed & (kYes | kNo)) {
            show_ = Show::Nothing;
            return (pressed & kNo) ? Do::LinksOff : Do::LinksOn; // both at once count as no
        }
        break;

    case Show::AskWatch:
        if (cannot) {
            Close();
            Note(kFinishFirst);
        } else if (pressed & kNo) {
            Close();
        } else if (pressed & kYes) {
            show_ = Show::Joining;
            return Do::Request;
        }
        break;

    case Show::Joining:
        if (now.spectate == Spectate::Watching || now.scene == Scene::Playing) {
            Close(); // the match is on the screen
        } else if (pressed & kNo) {
            Close();
            return Do::Leave;
        } else if (now.spectate == Spectate::None) {
            show_ = Show::Refused; // over, full or hidden: the client's own line says which
        }
        break;

    case Show::Refused:
        if (pressed & (kYes | kNo)) Close();
        break;
    }
    return Do::Nothing;
}

} // namespace sloppi::watch
