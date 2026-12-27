"""The website's list of matches that are being played now.

A match is listed while its game is sending inputs, so it can be watched: a pairing that never started, or a game that was closed, is not there.
Who may see one: it is hidden if a player has "Let others watch my matches" off, and a tournament match only for the admin
of its event (the player who imported it). Only friend codes, the pick of fighter and stage, and numbers are shown.
"""
from __future__ import annotations

import time
from html import escape
from typing import Any

from .spectate import MAX_VIEWERS

QUIET_SECONDS = 15  # a game sends its inputs about every second

# What a player can pick online, by the game's fighter number.
FIGHTERS = {
    0: "Mario", 1: "Fox", 2: "Donkey Kong", 3: "Samus", 4: "Luigi", 5: "Link", 6: "Yoshi", 7: "Captain Falcon", 8: "Kirby",
    9: "Pikachu", 10: "Jigglypuff", 11: "Ness", 0x1D: "Falco", 0x1E: "Ganondorf", 0x1F: "Young Link", 0x20: "Dr. Mario",
    0x21: "Wario", 0x22: "Dark Samus", 0x26: "Lucas", 0x34: "Bowser", 0x36: "Piano", 0x37: "Wolf", 0x38: "Conker", 0x39: "Mewtwo",
    0x3A: "Marth", 0x3B: "Sonic", 0x3E: "Sheik", 0x3F: "Marina", 0x40: "Dedede", 0x41: "Goemon", 0x42: "Peppy", 0x43: "Slippy",
    0x44: "Banjo", 0x46: "Ebisumaru", 0x47: "Dragon King", 0x48: "Crash", 0x49: "Peach", 0x4A: "Roy", 0x4B: "Dr. Luigi",
    0x4C: "Lanky Kong",
}
STAGES = {6: "Dream Land", 16: "Final Destination", 49: "Battlefield"}
MODES = {"ranked": "Ranked", "unranked": "Unranked", "direct": "Friend Code", "friendly": "Friendly"}


def _runs_the_event(db, match_id: str, uid: str) -> bool:
    return db.conn.execute(
        "SELECT 1 FROM matches m JOIN startgg_sets s ON s.set_id = m.set_id JOIN startgg_events e ON e.id = s.event_id "
        "WHERE m.id = ? AND e.importer_id = ?", (match_id.split(".g")[0], uid)).fetchone() is not None


def matches(hub, db, viewer_uid: str) -> list[dict[str, Any]]:
    """The live matches that this player may see on the website, the longest running first."""
    now, rows = time.monotonic(), []
    for match_id, m in list(hub.spectate.live.items()):
        if not m.chunks or now - m.last_data > QUIET_SECONDS:
            continue
        if not _runs_the_event(db, match_id, viewer_uid) if m.always else hub.spectate.is_hidden(match_id):
            continue
        players = [db.get_user_by_id(uid) for uid in m.players]
        rematch = "game" in m.setup  # picked in the game again, which the server isn't told
        mode = "" if m.always else m.setup.get("mode")
        # Quick Play and Friend Code pick on the shared character select, after the pairing: the server isn't told that either.
        # Ranked is always on Dream Land. Friend Code rooms ("friendly") and tournament sets start with the picks it has.
        unknown = rematch or mode in ("ranked", "unranked", "direct")
        picks = [p["fkind"] for p in m.setup.get("picks", [])] or [m.setup.get("p1_fkind"), m.setup.get("p2_fkind")]
        rows.append({
            "players": [p["friend_code"] if p else "Deleted account" for p in players],
            "fighters": [] if unknown else [FIGHTERS.get(k, "Another fighter") for k in picks],
            "stage": "" if rematch or (unknown and mode != "ranked") else STAGES.get(m.setup.get("stage_kind"), "Another stage"),
            "rematch": rematch,
            "mode": "Tournament" if m.always else MODES.get(m.setup.get("mode"), ""),
            "seconds": int(now - m.first_data),  # our clock: the tick numbers are whatever a player's program sends
            "watchers": len(m.viewers),
            # What the Watch button needs, unless this is the player's own match.
            "watch": "" if viewer_uid in m.players else match_id,
            "full": len(m.viewers) >= MAX_VIEWERS,
        })
    rows.sort(key=lambda r: (-r["seconds"], r["players"]))
    return rows


def _row(row: dict[str, Any]) -> str:
    who = " <span>vs</span> ".join(
        f'<strong>{escape(code)}</strong>' + (f' ({escape(row["fighters"][i])})' if i < len(row["fighters"]) else "")
        for i, code in enumerate(row["players"]))
    what = " · ".join(escape(w) for w in (row["mode"], row["stage"] or ("Rematch" if row["rematch"] else "")) if w)
    watchers = f'{row["watchers"]} watching' if row["watchers"] else "nobody watching yet"
    button = ""
    if row["watch"]:  # the game takes only a match's own id in this link (sloppi_link.cpp) and asks before it watches
        button = ('<p>No room to watch: it is full.</p>' if row["full"] else
                  f'<p><a class="button" href="sloppi64://watch/{escape(row["watch"])}">Watch</a></p>')
    return (f'<article class="panel"><p>{who}</p>'
            f'<p>{what} · {row["seconds"] // 60}:{row["seconds"] % 60:02d} played · {watchers}</p>{button}</article>')


def content(rows: list[dict[str, Any]]) -> str:
    body = "".join(map(_row, rows)) or '<p>No match is being played right now.</p>'
    return f"""<div class="row"><h1>Live matches</h1><a href="/live">Refresh</a></div>
        <p>Watch opens Sloppi64 on Windows (beta6 or newer), and the game asks you before it starts. Nothing opens? Get beta6
        or newer, start it and sign in, turn on OPTIONS &gt; ONLINE &amp; PRIVACY &gt; WEBSITE LINKS, then click Watch again.</p>
        <p>You can also watch from inside the game: ONLINE, then Quick Play, press R for WHO'S ONLINE, and A on a player.</p>{body}"""
