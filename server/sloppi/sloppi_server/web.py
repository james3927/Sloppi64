"""Sloppi64's server-rendered pages. Only these routes accept cookie authentication."""
from __future__ import annotations

import asyncio
import hmac
import ipaddress
import re
import secrets
import time
from collections import Counter, deque
from html import escape
from pathlib import Path

from fastapi import APIRouter, Depends, FastAPI, HTTPException, Request
from fastapi.exception_handlers import http_exception_handler
from fastapi.responses import FileResponse, HTMLResponse, RedirectResponse

from . import live
from .config import WEB_COOKIE
from .db import PAIR_TTL_SECONDS, clean_pair_code, normalize_region, verify_password
from .bracket import pool_rounds, pools, set_detail
from .replays import event_replays, my_replay_file, my_replays, owner_replay_file, owner_replays, replay_file
from .startgg import StartGGError, event_slug
from .startgg_routes import ImportEvent, OAUTH_HEADERS
from .startgg_sets import BETA_MINUTES, BETA_STOCKS
from starlette.exceptions import HTTPException as StarletteHTTPException

STATIC = Path(__file__).with_name("static")
ASSETS = {"sloppi.css": "text/css", "versus.svg": "image/svg+xml", "wall.svg": "image/svg+xml", "logo-320.webp": "image/webp",
          "logo-1040.webp": "image/webp", "favicon-32.png": "image/png", "icon-256.png": "image/png",
          "jost-latin.woff2": "font/woff2", "jost-OFL.txt": "text/plain; charset=utf-8"}
CSS_VERSION = int((STATIC / "sloppi.css").stat().st_mtime)  # busts the hour-long cache when the stylesheet changes
HEADERS = {
    **OAUTH_HEADERS,
    "Content-Security-Policy": "default-src 'none'; style-src 'self'; img-src 'self'; font-src 'self'; "
                               "form-action 'self'; base-uri 'none'; frame-ancestors 'none'",
    "X-Content-Type-Options": "nosniff",
}


class InvalidForm(Exception):
    """The browser did not submit the token for its current session."""


class LoginAttempts:
    """One rolling minute, shared by the player and organizer forms on this app's loop."""

    def __init__(self):
        self.recent = deque()
        self.by_ip = Counter()
        self.by_account = Counter()

    def allow(self, ip: str, account: str) -> bool:
        now = time.monotonic()
        while self.recent and self.recent[0][0] <= now - 60:
            _, old_ip, old_account = self.recent.popleft()
            for counts, key in ((self.by_ip, old_ip), (self.by_account, old_account)):
                counts[key] -= 1
                if not counts[key]:
                    del counts[key]
        if self.by_ip[ip] >= 20 or self.by_account[account] >= 5:
            return False
        self.recent.append((now, ip, account))
        self.by_ip[ip] += 1
        self.by_account[account] += 1
        return True


CONTACT = "admin@analogueone.com"
RELEASES = "https://github.com/james3927/Sloppi64/releases"
FOOTER = (f'<footer><a href="/beta">Get the game</a><a href="/beta#faq">FAQ</a>'
          f'<a href="mailto:{CONTACT}">Contact</a><span>Sloppi64 is a public beta.</span></footer>')


def page(title, content, user=None, status=200):
    account = ('<a href="/live">Live</a><a href="/matches">My matches</a><a href="/account">My account</a>' if user
               else '<a href="/beta">Get the game</a><a href="/login">Sign in</a>')
    return HTMLResponse(f"""<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>{escape(title)} · Sloppi64</title><link rel="stylesheet" href="/static/sloppi.css?v={CSS_VERSION}">
<link rel="icon" type="image/png" sizes="32x32" href="/static/favicon-32.png">
<link rel="apple-touch-icon" href="/static/icon-256.png"><meta name="theme-color" content="#071124"></head>
<body><header><nav aria-label="Main">
<a class="logo" href="/"><img src="/static/logo-320.webp" width="160" height="77" alt="Sloppi64 home"></a>
<a href="/leaderboard">Leaderboard</a><a href="/to">Tournament desk</a>{account}
</nav></header><main>{content}</main>{FOOTER}</body></html>""", status_code=status, headers=HEADERS)


def not_found_page(user=None):
    return page("Page not found", """<section class="panel auth"><p class="kicker">404</p><h1>Page not found</h1>
        <p>That page doesn't exist, or you need to sign in with a different account to see it.</p>
        <p><a class="button" href="/">Go home</a></p></section>""", user, 404)


ROM_NOTE = ("You need your own ROM: the original Super Smash Bros. for the N64 (US version) or Smash Remix 2.0.1. The download "
            "includes no game files. The game asks for your ROM the first time it runs. With the original one it also needs the Smash "
            "Remix team's patch, and offers to download it from their page on GitHub (63 MB).")


def beta_page(user, contact=""):
    # The download is always our releases page on GitHub. contact: who answers questions on Discord.
    if contact.startswith("https://"):
        who = f'<a href="{escape(contact)}" rel="noopener">message us on Discord</a>'
    elif contact:
        who = f"message <strong>{escape(contact)}</strong> on Discord"
    else:
        who = "message the Sloppi64 team on Discord"
    get = (f'<p>Sloppi64 is a public beta: anyone can download it.</p><p><a class="button" href="{RELEASES}">Download from GitHub</a></p>'
           f"<p>{ROM_NOTE}</p><p>For questions, {who}.</p>")
    account = ('<a class="button secondary" href="/pair">Sign in your game</a>' if user else
               '<a class="button secondary" href="/register">Create account</a>')
    faq = (
        ("What do I need?", "A Windows 10 or 11 PC, a controller, and your own ROM: the original Super Smash Bros. for the N64 "
         "(US version) or Smash Remix 2.0.1. The download includes no game files. Plug the controller in before you start the game. "
         'There is also an <a href="https://github.com/james3927/Sloppi64/releases/tag/beta6.1-linux">experimental Linux version</a>.'),
        ("How do I get the game?", f'Download the newest zip from <a href="{RELEASES}">our releases page on GitHub</a> and '
         "unzip it anywhere."),
        ("Windows says it is an unknown app.", "Choose More info, then Run anyway. The beta build is not signed yet."),
        ("How do I sign in from the game?",
         'Pick Sloppi, then ONLINE. The game shows a short code. Open <a href="/pair">sloppi64.com/pair</a> on '
         "your phone or PC, sign in, and type the code. You never type a password on the controller."),
        ("How do I play a friend?", "Both pick ONLINE. One of you reads out your friend code (it looks like TAG#123) and "
         "the other types it in under Friend Code. Or both pick Quick Play to be matched with whoever is waiting."),
        ("Can I host or join a room?",
         "Yes, for 2 to 4 players. Pick ONLINE, then ROOMS: one player hosts and the others join."),
        ("How do I pick my region?", "In game: OPTIONS, then ONLINE &amp; PRIVACY, then QUICK PLAY REGION (Global, US or "
         "AU). US and AU have their own queue and ladder. If nobody is in your region yet, the game suggests Global."),
        ("How does the leaderboard work?",
         'Ranked Quick Play games count. Each region has its own rating, so the <a href="/leaderboard">leaderboard</a> '
         "has Global, US and AU tabs. The leaderboard may be reset during the beta."),
        ("Where are my replays?",
         'The game keeps your last 200 online matches on your PC: pick REPLAYS in the online menu to watch them in your browser. '
         'They are uploaded only if you turn on <strong>Replay uploads</strong> in <a href="/account">My account</a> '
         'or in the game\'s OPTIONS. Your Quick Play, Friend Code and tournament matches then show up under <a href="/matches">My matches</a>. '
         "Rematches on the character select and matches in ROOMS or by Direct IP are not uploaded. The server deletes uploads after 30 days. Copies that someone has downloaded stay."),
        ("Can I run a tournament?",
         'Yes. Link start.gg on <a href="/account">My account</a>, then import your event at the '
         '<a href="/to">Tournament desk</a>. You can follow the bracket and download replays of finished games. '
         "Players join their set in game under TOURNAMENT."),
        ("Can I watch matches live?", "In game, yes: press R on Quick Play to open WHO'S ONLINE, then A on someone who "
         "is playing. On Windows, from beta6 on, you can also press Watch on the Live page, which opens the game. Don't want to be watched? Turn off "
         'Let others watch my matches under <a href="/account">My account</a>: then nobody can watch a match that you play in, '
         "except a tournament match."),
        ("The game went out of sync or crashed.",
         f'To report it, {who} or email <a href="mailto:{CONTACT}">{CONTACT}</a> with roughly when it happened, the characters and stage. If '
         "you can, add the newest <code>replay_….slrp</code> from <code>%APPDATA%\\BattleShip-Remix\\replays</code> (up to beta5.1: from the folder above it). If the game crashes when you reopen it, delete reloc_sizes.cache next to "
         "Sloppi64.exe."),
        ("I lost my password.", 'Use your recovery code on <a href="/recover">Recover account</a>. No code? Email us.'),
        ("How do I delete my account?", 'At the bottom of <a href="/account">My account</a>. It removes your tag, '
         "ratings and start.gg link."),
    )
    items = "".join(f"<details><summary>{escape(q)}</summary><p>{a}</p></details>" for q, a in faq)
    return page("Get the game", f"""<p class="kicker">Public beta</p><h1>Get the game</h1>
        <div class="columns"><section class="panel"><h2>1. Download</h2>{get}</section>
        <section class="panel"><h2>2. Make an account</h2>
        <p>Pick a player tag and a password. We give you a friend code to share with other players.</p>
        <p>{account}</p></section></div>
        <section class="panel"><h2>3. Sign in and play</h2><ol>
        <li>Run <strong>Sloppi64.exe</strong> and pick Sloppi, then ONLINE.</li>
        <li>The game shows a code. Enter it at <a href="/pair">sloppi64.com/pair</a>.</li>
        <li>Play a friend by friend code, or join Quick Play.</li></ol></section>
        <h2 id="faq">FAQ</h2><section class="panel faq">{items}</section>""", user)


def notice(message, *, error=False):
    if not message:
        return ""
    role = "alert" if error else "status"
    return f'<p role="{role}">{escape(message)}</p>'


def network(ip):
    """What tells one home or venue from another: an IPv4 address, or the first half of an IPv6 one."""
    try:
        address = ipaddress.ip_address(ip)
    except ValueError:
        return ip
    address = getattr(address, "ipv4_mapped", None) or address
    return str(address) if address.version == 4 else str(ipaddress.ip_network((address, 64), strict=False))


def pair_url(code):
    return f"/pair?code={code}" if code else "/pair"


def auth_form(csrf, *, register=False, organizer=False, pair=False, error="", status=200, name="", next_url="", code=""):
    title = "Create account" if register else "Sign in"
    if organizer:
        intro = '<p class="kicker">Tournament desk</p><p>Sign in to manage events under My imports.</p>'
    elif pair:
        intro = ('<p class="kicker">Sign in your game</p><p>Sign in or create an account, then '
                 f'{"confirm" if code else "enter"} the code Sloppi64 shows.</p>')
    else:
        intro = '<p class="kicker">Player account</p>'
    next_url = "/to" if organizer else "/pair" if pair else next_url if next_url in RETURN_TO else ""
    code = clean_pair_code(code) if next_url == "/pair" else ""  # only a code goes along, nothing else from the address
    query = f"?next={next_url}" if next_url else ""
    query += f"&amp;code={code}" if code else ""
    if register:
        field = f"""<label>Player tag<input name="tag" value="{escape(name)}" autocomplete="username"
            minlength="2" maxlength="8" pattern="[A-Za-z0-9]{{2,8}}" required></label>
            <small>Use 2–8 letters or numbers. We’ll add a number to make your friend code.</small>"""
        alternate = f'Already play? <a href="/login{query}">Sign in</a>'
    else:
        field = f"""<label>Tag or friend code<input name="friend_code" value="{escape(name)}"
            autocomplete="username" placeholder="TAG#123" maxlength="12" required></label>
            <small>If someone shares your tag, enter the full friend code.</small>"""
        alternate = f'New player? <a href="/register{query}">Create account</a>'
    next_to = f'<input type="hidden" name="next" value="{next_url}">' if next_url else ""
    next_to += f'<input type="hidden" name="code" value="{code}">' if code else ""
    return page(title, f"""<section class="panel auth">{intro}<h1>{title}</h1>{notice(error, error=True)}
        <form method="post" action="/{'register' if register else 'login'}">{csrf}{next_to}{field}
        <label>Password<input type="password" name="password" required maxlength="128"
            autocomplete="{'new' if register else 'current'}-password" {'minlength="8"' if register else ''}></label>
        {CONFIRM_FIELD if register else ''}
        <button>{title}</button></form><p>{alternate}</p>
        {'' if register else '<p><a href="/recover">Forgot your password?</a></p>'}</section>""", status=status)


RETURN_TO = ("/to", "/pair", "/matches", "/live")  # the only places a sign-in sends you back to

CONFIRM_FIELD = """<small>Use at least 8 characters.</small>
        <label>Confirm password<input type="password" name="confirm" required maxlength="128" minlength="8"
            autocomplete="new-password"></label>"""


def recovery_page(user, code, next_url, *, recovered=False):
    """The one time a recovery code is shown: after sign-up, recovery, or asking for a new one on the account page."""
    lead = ("Your password is changed and every other session is signed out. Here is your next recovery code."
            if recovered else "If you ever lose your password, this code lets you set a new one. It is shown only once.")
    return page("Save your recovery code", f"""<section class="panel auth"><p class="kicker">Recovery code</p>
        <h1>Save this code</h1><p>{lead}</p>
        <p class="recovery"><strong>{escape(code)}</strong></p>
        <p>Write it down or keep it in a password manager, with your friend code
        <strong>{escape(user["friend_code"])}</strong>. Lost both? Ask an admin on the Sloppi Discord.</p>
        <a class="button" href="{escape(next_url)}">I saved it, continue</a></section>""", user)


def recover_form(csrf, *, error="", status=200, name=""):
    return page("Recover account", f"""<section class="panel auth"><p class="kicker">Lost password</p>
        <h1>Recover account</h1>{notice(error, error=True)}
        <form method="post" action="/recover">{csrf}
        <label>Friend code<input name="friend_code" value="{escape(name)}" placeholder="TAG#123" maxlength="12"
            autocomplete="username" required></label>
        <label>Recovery code<input name="recovery_code" placeholder="XXXX-XXXX-XXXX" maxlength="32"
            autocomplete="off" required></label>
        <label>New password<input type="password" name="password" required minlength="8" maxlength="128"
            autocomplete="new-password"></label>
        {CONFIRM_FIELD}
        <button>Set new password</button></form>
        <p>No recovery code? Ask an admin on the Sloppi Discord.</p></section>""", status=status)


# The front page's menu, like the game's Mode Select. The icons are our own drawings.
MODES = (
    ("/beta", "Get the game", '<path d="M50 24v32M37 45l13 13 13-13M28 64v10h44V64"/>'),
    ("/leaderboard", "Leaderboard", '<path d="M36 26h28v18q0 14-14 14t-14-14zM36 31H25q0 16 13 17M64 31h11q0 16-13 17M50 58v11M37 75h26v-6H37z"/>'),
    ("/to", "Tournaments", '<path d="M24 30h18v16H24M24 62h18v16H24M42 38h14v32H42M56 54h20"/>'),
    ("/live", "Live matches", '<circle cx="50" cy="50" r="8"/><path d="M36 36q-12 14 0 28M64 36q12 14 0 28M27 27q-20 23 0 46M73 27q20 23 0 46"/>'),
)
MENU = '<ul class="modes">' + "".join(
    f'<li><a href="{href}"><svg viewBox="0 0 100 100" aria-hidden="true"><circle cx="50" cy="50" r="47" stroke-width="5"/>{icon}</svg>{name}</a></li>'
    for href, name, icon in MODES) + "</ul>"

# What is planned, and how far Smash Remix in C is (counted for beta6.1; the numbers in README.md are the same).
COMING_SOON = """<section class="panel soon"><h2>Coming soon</h2><p>Plans, not promises: things move when testing says so.</p>
    <div class="columns"><div><h3>Next big release: beta7</h3><ul>
    <li><strong>More of Smash Remix in C</strong> inside Sloppi64, once its tests are passed.</li>
    <li><strong>Smoother match-ups.</strong> Clearer reasons when a match can't start or ends early, and better handling of slow connections.</li></ul>
    <p>Small repairs from your reports come in between, in small updates.</p>
    <h3>Other systems</h3><ul>
    <li><strong>Linux:</strong> a first experimental version is out.
    <a href="https://github.com/james3927/Sloppi64/releases/tag/beta6.1-linux">Try it</a> and tell us how it goes.</li>
    <li><strong>Android:</strong> we are looking into whether it can work. If it does, it is further away.</li></ul></div>
    <div><h3>Smash Remix, rewritten in C</h3>
    <p>We are rewriting the code that Smash Remix 2.0.1 adds or changes in C that people can read, and testing that it plays the same.</p>
    <label>Written: all 2,698 routines<progress value="2698" max="2698"></progress></label>
    <label>Compared with the original, no known difference that matters: 2,616 of 2,698<progress value="2616" max="2698"></progress></label>
    <label>Also built into Sloppi64: 1,155 of 2,698<progress value="1155" max="2698"></progress></label>
    <p>The rest of Smash Remix is in the game too, through BattleShip-Remix's own code. We are replacing it step by step.</p>
    <ul><li><strong>Now:</strong> more of it is being built into Sloppi64.</li>
    <li><strong>Then:</strong> a first run on a real N64. So far the comparisons ran only in an emulator.</li></ul></div></div></section>"""


def standings(rows, user):
    body = ""
    for rank, row in enumerate(rows, 1):
        code = row["friend_code"]
        mine = ' class="mine"' if user and code == user["friend_code"] else ""
        body += (f'<tr{mine}><td>{rank}</td><th scope="row">{escape(code)}</th>'
                 f'<td>{row["rating"]:.0f}</td><td>{row["wins"]}–{row["losses"]}</td></tr>')
    if not body:
        return '<p>No players on this board yet.</p>'
    return f"""<table class="standings"><thead><tr><th>#</th><th>Friend code</th><th>Rating</th><th>W–L</th>
        </tr></thead><tbody>{body}</tbody></table>"""


def ladder_label(mode):
    """ratings.mode as players read it: "ranked" is Global, "ranked:au" the AU ladder."""
    base, _, region = mode.partition(":")
    return f"{base.title()} · {region.upper() if region else 'Global'}"


UPLOADS = {  # by the name in the address of its question
    "replays": ("opt_in_replays", "Replay uploads", "After a Quick Play, Friend Code or tournament match that begins and ends while this is on, the game "
                "sends what is needed to play that match again. Rematches on the character select, ROOMS and Direct IP are not uploaded. The players in the "
                "match, and the organiser if it was a tournament set, can see and download it, with your friend code."),
    "debug": ("opt_in_debug", "Debug log uploads", "After a Quick Play, Friend Code or tournament match that went out of sync, if this was on from its "
              "beginning to its end, the game sends the last part of its log, with match and connection events in it. Rematches on the character "
              "select, ROOMS and Direct IP are not uploaded. Only the server owner can read it."),
}


# Added to the question about replays when the server has an owner page. Whoever turns replays on with this text on the page lets the owner
# watch them (db.py, update_privacy). A change of what the owner may do needs a new word in the button's value too, not only a new text here.
OWNER_TEXT = ("The owner of this server can watch and download it too, with your friend code: to find faults, and also just to see how people play. "
              "That is only about matches from now on. When you turn replay uploads off, the owner can't open them there any more, but copies "
              "already downloaded stay.")


def upload_switch(user, what):
    # "Off" acts at once, on any page, however old it is. "On" only opens a page that asks (upload_question). So whatever a second click, a page
    # that is loaded again or an old tab does here, it can't turn anything on. Both are always there, in the same place.
    kind, name, _ = UPLOADS[what]
    now = [f' aria-current="{str(on == bool(user[kind])).lower()}"' for on in (False, True)]
    return (f'<div class="row"><span>{name} are <strong>{"on" if user[kind] else "off"}</strong></span><div class="choice">'
            f'<button class="secondary" name="{kind}" value="off" aria-label="{name}: turn off"{now[0]}>Off</button>'
            f'<a class="button secondary" href="/account/uploads/{what}" aria-label="{name}: turn on"{now[1]}>On</a></div></div>')


def upload_question(user, csrf, what, has_owner=False, owner_may_watch=False):
    # The button is the only thing here that turns anything on, and only this one setting. It names the id of what the player sees on this page
    # (db.py, update_privacy): after any newer "off" it is worth nothing, however often and whenever it is sent.
    kind, name, text = UPLOADS[what]
    asks_owner = has_owner and what == "replays"
    if user[kind]:
        owner = ("" if not asks_owner else "<p>The owner of this server can browse the replays that you upload.</p>" if owner_may_watch else
                 "<p>The owner of this server can&#x27;t browse the replays that you upload, and opens one only to look into a problem. If another "
                 "player in a match agreed, the owner can watch that player&#x27;s upload of it, without your name. To let the owner browse yours too, "
                 "turn replay uploads off and on again here.</p>")
        return page(name, f"""<section class="panel auth"><h1>{name} are on</h1><p>They were on already.</p>{owner}
            <a class="button" href="/account">Back to My account</a></section>""", user)
    return page(name, f"""<section class="panel auth"><h1>Turn on {name.lower()}?</h1><p>{text}</p>{f"<p>{OWNER_TEXT}</p>" if asks_owner else ""}
        <p>You can turn them off again under My account or in the game's OPTIONS, at any time.</p>
        <p><a href="/account">No, leave them off</a></p>
        <form action="/account/privacy" method="post">{csrf}
        <button name="{kind}" value="on-{user[kind + '_id']}{'-owner' if asks_owner else ''}">Yes, turn on {name.lower()}</button></form></section>""", user)


def watching_switch(user, csrf):
    # Both ways act at once: watching is on unless a player says no. Each button has a form and an address of its own that say what will be so
    # after it, so a second click, a page loaded again or an old tab only does that again.
    on = user["allow_watching"]
    buttons = "".join(
        f'<form action="/account/watching/{word}" method="post">{csrf}<button class="secondary" aria-label="Watching: turn {word}"'
        f' aria-current="{str(value == on).lower()}">{word.title()}</button></form>' for word, value in (("off", False), ("on", True)))
    return f'<div class="row"><span>Watching is <strong>{"on" if on else "off"}</strong></span><div class="choice">{buttons}</div></div>'


def account_page(user, ratings, link, csrf, message="", status=200, *, deleting=False, has_recovery=False,
                 uploads="", watching="", owner=False):
    rows = "".join(
        f'<tr><th scope="row">{escape(ladder_label(row["mode"]))}</th><td>{row["rating"]:.0f}</td>'
        f'<td>{row["wins"]}–{row["losses"]}</td></tr>' for row in ratings
    )
    if link["linked"]:
        connection = f"""<p>Linked as <strong>{escape(link["gamer_tag"])}</strong></p>
            <form action="/account/startgg/unlink" method="post">{csrf}
            <button class="secondary">UNLINK</button></form>"""
    else:
        connection = """<p>Not linked. Connect your account to play tournament sets or import an event.</p>
            <a class="button" href="/account/startgg/link">LINK START.GG</a>"""
    opened = " open" if deleting else ""
    return page("My account", f"""
        <div class="row"><h1>My account</h1>
        <form action="/logout" method="post">{csrf}<button class="secondary">Sign out</button></form></div>
        {notice(message, error=status >= 400)}
        {'<p><a class="button secondary" href="/recordings">Recordings</a></p>' if owner else ''}
        <section class="panel record"><div><h2 class="kicker">Friend code</h2>
        <strong>{escape(user["friend_code"])}</strong></div>
        <table><thead><tr><th>Mode</th><th>Rating</th><th>W–L</th></tr></thead><tbody>{rows}</tbody></table></section>
        <div class="columns"><section class="panel"><h2>start.gg</h2>{connection}</section>
        <section class="panel"><h2>Upload privacy</h2>
        <form action="/account/privacy" method="post">{csrf}
        {upload_switch(user, "replays")}
        {upload_switch(user, "debug")}</form>
        {notice(uploads, error=status >= 400)}</section></div>
        <section class="panel"><h2>Let others watch my matches</h2>
        {watching_switch(user, csrf)}
        <p>With this off, nobody can watch a match that you play in. One player with it off is enough to hide a match.
        Tournament matches can always be watched.</p>
        {notice(watching)}</section>
        <section class="panel"><h2>Recovery code</h2>
        <p>{'You have a recovery code. A new one replaces it.' if has_recovery else
            'No recovery code yet. Get one so a lost password never locks you out.'}</p>
        <form action="/account/recovery" method="post">{csrf}
        <button class="secondary">{'New recovery code' if has_recovery else 'Get a recovery code'}</button></form>
        </section>
        <details{opened}><summary>Delete account</summary>
        <p>This permanently removes your friend code, ratings, start.gg link and imported events.</p>
        <form action="/account/delete" method="post">{csrf}
        <label>Confirm your password<input type="password" name="password" autocomplete="current-password"
            maxlength="128" required></label><button class="danger">Delete account</button></form>
        </details>""", user, status)


def organizer_page(api, user, csrf, message="", status=200, values=None):
    uid = user["id"]
    imports = ""
    for event in api.events(uid):
        items = ""
        for row in api.attention(event["id"], uid):
            detail = (f'{row["set_id"]} · {row["round_text"]} · {row["tag1"]} vs {row["tag2"]} · '
                      f'{row["score1"]}–{row["score2"]} · {row["last_error"] or ""}')
            items += f"<li>{escape(detail)}</li>"
        attention = f"<h3>Needs attention</h3><ul>{items}</ul>" if items else "<p>No sets need attention.</p>"
        unit = "set" if event["sets"] == 1 else "sets"
        imports += f"""<article><h3>{escape(event["name"])} · {event["sets"]} {unit}</h3>
            {notice(event["last_error"], error=True)}{attention}
            <form method="post" action="/to/events/{escape(event["id"])}/sync">{csrf}
            <button class="secondary">Sync now</button></form>
            <p><a href="/to/events/{escape(event["id"])}">Open bracket</a> &nbsp;·&nbsp;
            <a href="/to/events/{escape(event["id"])}/replays">Browse replays</a></p></article>"""
    fields = {"event": "", "best_of": "3",
              "stage_kinds": "6,49,16", "region": "default"}
    if values:
        fields.update({key: escape(values[key]) for key in fields if key in values})
    importer = '<p><a href="/account">Link start.gg</a> on your account to import events.</p>'
    if api.status(uid)["linked"]:
        importer = f"""<form method="post" action="/to/events">{csrf}
            <label>Event URL or slug<input name="event" maxlength="1024" value="{fields["event"]}" required></label>
            <div class="rules">
            <label>Best of<input type="number" name="best_of" min="1" max="99" step="2"
                value="{fields["best_of"]}" required></label></div>
            <p>Matches are {BETA_STOCKS} stocks and {BETA_MINUTES} minutes during the beta.</p>
            <label>Stage IDs, opening stage first<input name="stage_kinds" maxlength="1024"
                value="{fields["stage_kinds"]}" required></label>
            <label>Region<input name="region" maxlength="64" value="{fields["region"]}" required></label>
            <button>Import event</button></form>"""
    return page("Tournament desk", f"""<h1>Tournament desk</h1>{notice(message, error=status >= 400)}
        <div class="columns"><section class="panel"><h2>Import from start.gg</h2>{importer}</section>
        <section class="panel"><div class="row"><h2>My imports</h2><a href="/to">Refresh</a></div>
        {imports or '<p>No imports yet.</p>'}</section></div>""", user, status)


def replays_page(event, rows, user, player="", round_text=""):
    body = ""
    for r in rows:
        game = f'{escape(r["round_text"])} · {escape(r["tag1"])} vs {escape(r["tag2"])} · game {r["game_number"] or "?"}'
        when = time.strftime("%Y-%m-%d %H:%M", time.gmtime(r["created_at"]))
        body += (f'<tr><td class="game">{game}</td><td class="winner"><span class="label">by </span>{escape(r["uploader"])}</td>'
                 f'<td class="stage">{when} UTC</td><td class="state">{r["size_bytes"] // 1024} KB</td>'
                 f'<td class="files"><a href="/to/replays/{escape(r["upload_id"])}" download>Download</a></td></tr>')
    table = (f"""<table class="games"><thead><tr><th>Game</th><th>Uploaded by</th><th>When</th><th>Size</th><th></th></tr></thead>
        <tbody>{body}</tbody></table>""" if rows else "<p>No replays match. Players upload replays only if they opt in.</p>")
    return page("Replays", f"""<h1>Replays · {escape(event["name"])}</h1>
        <p><a href="/to">Back to the tournament desk</a></p>
        <form method="get" class="rules">
        <label>Player<input name="player" maxlength="64" value="{escape(player)}"></label>
        <label>Round<input name="round" maxlength="64" value="{escape(round_text)}"></label>
        <button class="secondary">Filter</button></form>
        <section class="panel">{table}</section>
        <p>Only replays from players who opted in to replay uploads are shown.</p>""", user)


STAGES = {6: "Dream Land"}
RESULT = {1: "Win", 0: "Loss", None: "—"}


def matches_page(rows, user, opponent=""):
    body = ""
    for r in rows:
        when = time.strftime("%Y-%m-%d %H:%M", time.gmtime(r["played_at"]))
        if r["event_name"]:
            what = f'{escape(r["event_name"])} · {escape(r["round_text"] or "")} · game {r["game_number"] or "?"}'
        else:
            what = escape(r["mode"].title())
        stage = STAGES.get(r["stage_kind"], f'Stage {r["stage_kind"]}')
        uploader = "You" if r["uploaded_by_me"] else escape(r["uploader"])
        body += (f'<tr><td class="when">{when} UTC</td><td class="what">{what}</td>'
                 f'<td class="opp"><span class="label">vs </span>{escape(r["opponents"] or "—")}</td><td class="stage">{escape(stage)}</td>'
                 f'<td class="result">{RESULT.get(r["won"], "—")}</td><td class="by"><span class="label">by </span>{uploader}</td>'
                 f'<td class="dl"><a href="/matches/{escape(r["upload_id"])}" download>Download</a></td></tr>')
    if rows:
        table = f"""<table class="matches"><thead><tr><th>When</th><th>Match</th><th>Opponent</th><th>Stage</th>
            <th>Result</th><th>Uploader</th><th></th></tr></thead><tbody>{body}</tbody></table>"""
    elif opponent:
        table = "<p>No replays against that opponent.</p>"
    else:
        table = ("<p>No replays yet. Turn on <strong>Replay uploads</strong> in "
                 '<a href="/account">My account</a> and your next matches will show up here.</p>')
    opted = "" if user["opt_in_replays"] else notice(
        "Replay uploads are off for your account, so your own uploads are hidden. Turn them on in My account.")
    return page("My matches", f"""<h1>My matches</h1>{opted}
        <form method="get" class="rules">
        <label>Opponent<input name="opponent" maxlength="64" value="{escape(opponent)}"></label>
        <button class="secondary">Filter</button></form>
        <section class="panel">{table}</section>
        <p>Replays from your matches, uploaded by you or your opponent. Only players who opted in to replay uploads
        share them.</p>""", user)


def recordings_page(rows, user, player=""):
    body = ""
    for r in rows:
        when = time.strftime("%Y-%m-%d %H:%M", time.gmtime(r["played_at"]))
        what = escape(r["mode"].title())
        if r["event_name"]:
            what = f'{escape(r["event_name"])} · {escape(r["round_text"] or "")} · game {r["game_number"] or "?"}'
        body += (f'<tr><td class="when">{when} UTC</td><td class="what">{what}</td><td class="opp">{escape(r["players"] or "—")}</td>'
                 f'<td class="stage">{escape(STAGES.get(r["stage_kind"], f"Stage {r['stage_kind']}"))}</td>'
                 f'<td class="result">{escape(r["match_status"])}</td><td class="by"><span class="label">by </span>{escape(r["uploader"])}</td>'
                 f'<td class="dl"><a href="/recordings/{escape(r["upload_id"])}" download>Download</a></td></tr>')
    table = (f"""<table class="matches"><thead><tr><th>When</th><th>Match</th><th>Players</th><th>Stage</th><th>State</th><th>Uploader</th>
        <th></th></tr></thead><tbody>{body}</tbody></table>""" if rows else "<p>No recordings.</p>")
    return page("Recordings", f"""<h1>Recordings</h1>
        <form method="get" class="rules">
        <label>Player<input name="player" maxlength="64" value="{escape(player)}"></label>
        <button class="secondary">Filter</button></form>
        <section class="panel">{table}</section>
        <p>To watch one, download it, open REPLAYS in the game's online menu and choose the file there. It needs the version of the game that
        the match was played on.</p>
        <p>These were uploaded by players who agreed that you can watch, from then on. The others in a match may not have agreed: they are
        "another player" here. A match is left out if anyone in it has "Let others watch my matches" off or has deleted their account. When the uploader turns replay uploads off, the match is gone from here at once. Uploads are deleted after 30
        days. Delete your own copies when you no longer need them.</p>""", user)


def set_card(event_id, s):
    rows = ""
    for i in (1, 2):
        win = ' class="won"' if s["winner_slot"] == i - 1 else ""
        score = "" if s[f"score{i}"] is None else s[f"score{i}"]
        rows += f'<span{win}><b>{escape(s[f"tag{i}"] or "TBD")}</b><i>{score}</i></span>'
    status = s["status"]
    return (f'<a class="set {status.split()[0].lower()}" href="/to/events/{escape(event_id)}/sets/{escape(s["set_id"])}">'
            f'{rows}<small>{escape(s["identifier"])} · {escape(status)}</small></a>')


def bracket_page(event, pool_list, current, rounds, user):
    eid = event["id"]
    tabs = ""
    if len(pool_list) > 1:
        per_phase = Counter(p["phase_name"] for p in pool_list)
        for p in pool_list:
            here = ' aria-current="page"' if p["pool_id"] == current else ""
            live = f' · {p["live"]} live' if p["live"] else ""
            label = p["phase_name"] if per_phase[p["phase_name"]] == 1 else f'{p["phase_name"]} {p["pool"]}'.strip()
            tabs += f'<a href="?pool={escape(p["pool_id"])}"{here}>{escape(label)}{live}</a>'
        tabs = f'<div class="tabs" role="navigation" aria-label="Pools">{tabs}</div>'
    body = ""
    for side, title in (("winners", "Winners"), ("losers", "Losers")):
        if not rounds.get(side):
            continue
        columns = "".join(
            f'<div class="round"><h3>{escape(name)}</h3><div>{"".join(set_card(eid, x) for x in sets)}</div></div>'
            for name, sets in rounds[side])
        heading = f"<h2>{title}</h2>" if rounds.get("losers") else ""
        body += f'{heading}<div class="bracket">{columns}</div>'
    if not pool_list:
        body = "<p>No bracket yet. Press Sync now on the tournament desk to load it from start.gg.</p>"
    link = f'https://www.start.gg/{escape(event["slug"])}'
    return page(event["name"], f"""<p class="kicker">Tournament desk</p><h1>{escape(event["name"])}</h1>
        <p><a href="/to">Back to the desk</a> &nbsp;·&nbsp; <a href="/to/events/{escape(eid)}/replays">Replays</a>
        &nbsp;·&nbsp; <a href="{link}" rel="noopener">Open on start.gg</a></p>
        {tabs}<section class="panel">{body}</section>
        <p>Pick a set to see its games and replays. Scores update as games finish. A game being played is on <a href="/live">Live</a>.</p>""",
        user)


def set_page(event, detail, games, replays, user):
    s = detail
    tags = (s["tag1"] or "TBD", s["tag2"] or "TBD")
    score = "" if s["score1"] is None else f' · {s["score1"]}–{s["score2"]}'
    by_match = {}
    for r in replays:
        by_match.setdefault(r["match_id"], []).append(r)
    rows = ""
    for g in games:
        state = {"active": "Live", "verified": "Finished", "disputed": "Needs TO"}.get(g["status"], g["status"].title())
        winner = "—" if g["winner_slot"] is None else escape(tags[g["winner_slot"]])
        files = " ".join(f'<a href="/to/replays/{escape(r["upload_id"])}" download>Replay ({escape(r["uploader"])})</a>'
                         for r in by_match.get(g["id"], []))
        if g["status"] == "active":
            files = '<a href="/live">Watch live</a>'
        stage = STAGES.get(g["stage_kind"], "Stage " + str(g["stage_kind"]))
        rows += (f'<tr><td class="game">Game {g["game_number"] or "?"}</td><td class="state">{escape(state)}</td>'
                 f'<td class="winner"><span class="label">Winner </span>{winner}</td><td class="stage">{escape(stage)}</td>'
                 f'<td class="files">{files or "—"}</td></tr>')
    table = (f"""<table class="games"><thead><tr><th>Game</th><th>Status</th><th>Winner</th><th>Stage</th><th>Replays</th></tr></thead>
        <tbody>{rows}</tbody></table>""" if rows else "<p>No games played on Sloppi64 yet for this set.</p>")
    return page("Set", f"""<p class="kicker">{escape(event["name"])} · {escape(s["round_text"])}</p>
        <h1>{escape(tags[0])} vs {escape(tags[1])}</h1>
        <p><strong>{escape(s["status"])}</strong>{score} &nbsp;·&nbsp; set {escape(s["identifier"])}</p>
        <p><a href="/to/events/{escape(event["id"])}?pool={escape(s["pool_id"])}">Back to the bracket</a></p>
        <section class="panel">{table}</section>
        <p>Replays appear for players who opted in to replay uploads.</p>""", user)


def install_web(app: FastAPI):
    db, api, hub = app.state.db, app.state.startgg, app.state.hub
    cfg = app.state.settings
    router = APIRouter(include_in_schema=False)
    attempts = app.state.login_attempts  # shared with /v1/auth/login, so the two doors count together
    csrf_key = secrets.token_bytes(32)
    cookie_flags = dict(httponly=True, secure=cfg.public_base_url.lower().startswith("https://"), samesite="lax")

    def session(request):
        return request.cookies.get(WEB_COOKIE, "")

    def viewer(request):
        return db.resolve_token(session(request)) if session(request) else None

    async def signed_in(request: Request):
        user = viewer(request)
        if not user:
            back = request.url.path if request.url.path in RETURN_TO else ""
            query = "?ended=1" if request.method == "POST" else f"?next={back}" if back else ""
            raise HTTPException(303, headers={"Location": "/login" + query})
        return user

    def csrf_token(raw):
        return hmac.digest(csrf_key, raw.encode(), "sha256").hex()

    def csrf_field(raw):
        return f'<input type="hidden" name="csrf_token" value="{csrf_token(raw)}">'

    @app.exception_handler(InvalidForm)
    async def invalid_form(request: Request, exc: InvalidForm):
        return page("Form expired", """<section class="panel auth"><h1>Form expired</h1>
            <p>Nothing was changed. Reload the page you came from and try again.</p>
            <a href="/">Return home</a></section>""", viewer(request), 403)

    @app.exception_handler(StarletteHTTPException)
    async def friendly_404(request: Request, exc: StarletteHTTPException):
        # A browser that follows a dead link gets a page, not JSON; the API (and scripts) keep the JSON error.
        wants_page = "text/html" in request.headers.get("accept", "")
        if exc.status_code == 404 and wants_page and not request.url.path.startswith("/v1/"):
            return not_found_page(viewer(request))
        return await http_exception_handler(request, exc)

    async def checked_form(request: Request):
        async with request.form(max_files=0) as data:
            sent = data.multi_items()
        fields = {k: v for k, v in sent if isinstance(v, str)}
        if len(fields) != len(sent):  # with a field twice nobody can say which one was meant
            raise HTTPException(400, "A field came twice in this form. Nothing was changed.")
        supplied = fields.pop("csrf_token", "")
        if not session(request) or not hmac.compare_digest(supplied.encode(), csrf_token(session(request)).encode()):
            raise InvalidForm
        return fields

    def guest_form(request, **kwargs):
        # An anonymous nonce binds the first form to this browser without creating a DB session.
        raw = session(request) or secrets.token_urlsafe(32)
        response = auth_form(csrf_field(raw), **kwargs)
        if not session(request):
            response.set_cookie(WEB_COOKIE, raw, **cookie_flags)
        return response

    def sign_in(request, uid, destination):
        if viewer(request):
            db.revoke_token(session(request))
        raw = db.issue_token(uid, cfg.token_ttl_seconds)
        response = RedirectResponse(destination, status_code=303, headers=HEADERS)
        response.set_cookie(WEB_COOKIE, raw, max_age=cfg.token_ttl_seconds, **cookie_flags)
        return response

    def signed_in_page(request, uid, response):
        """Sign in and show a page (a recovery code) instead of redirecting."""
        if viewer(request):
            db.revoke_token(session(request))
        raw = db.issue_token(uid, cfg.token_ttl_seconds)
        response.set_cookie(WEB_COOKIE, raw, max_age=cfg.token_ttl_seconds, **cookie_flags)
        response.headers["Cache-Control"] = "no-store"
        return response

    def sign_out(destination):
        response = RedirectResponse(destination, status_code=303, headers=HEADERS)
        response.delete_cookie(WEB_COOKIE, **cookie_flags)
        return response

    async def check_password(request, code, password):
        # Tags and full codes for the same user share the same allowance.
        row = db.get_user_by_code(code) if len(code) <= 12 else None
        key = row["id"] if row else code.strip().upper()[:12]
        if not attempts.allow(request.client.host if request.client else "", key):
            return None, 429
        if not row or len(password) > 128 or not await asyncio.to_thread(verify_password, password, row["password_hash"]):
            return None, 401
        return row["id"], 200

    @router.get("/static/{name}")
    async def asset(name: str):
        if name not in ASSETS:
            raise HTTPException(status_code=404)
        return FileResponse(STATIC / name, media_type=ASSETS[name], headers={"Cache-Control": "public, max-age=3600"})

    @router.get("/favicon.ico")
    async def favicon():
        return FileResponse(STATIC / "favicon-32.png", media_type="image/png")

    @router.get("/")
    async def home(request: Request):
        user = viewer(request)
        action = ('<a class="button" href="/account">My account</a>' if user else
                  '<a class="button" href="/beta">Get the game</a>'
                  '<a class="button secondary" href="/register">Create account</a>')
        message = "Account deleted." if request.query_params.get("deleted") == "1" else ""
        return page("Home", f"""{notice(message)}
            <section class="hero"><div>
            <p class="kicker live">{len(hub.online)} online &nbsp; / &nbsp; {hub.queued_players} in queue</p>
            <h1>Find your<br><em>next rival</em></h1>
            <p>Play Sloppi64 online with a friend code, jump into Quick Play or compete in a start.gg bracket.</p>
            <div class="actions">{action}</div></div>
            {MENU}</section>
            <section class="panel"><div class="row"><h2>Top players</h2><a href="/leaderboard">Full leaderboard →</a></div>
            {standings(db.get_leaderboard(limit=5), user)}</section>
            {COMING_SOON}""", user)

    @app.get("/leaderboard", response_class=HTMLResponse)
    async def leaderboard_html(request: Request, mode: str = "ranked", region: str = "global"):
        user = viewer(request)
        region = normalize_region(region)
        mode = mode if mode in ("ranked", "unranked", "direct") else "ranked"
        tabs = ""
        for name, label in (("global", "Global"), ("us", "US"), ("au", "AU")):
            current = ' aria-current="page"' if name == region else ""
            keep = "" if mode == "ranked" else f"&mode={mode}"
            tabs += f'<a href="/leaderboard?region={name}{keep}"{current}>{label}</a>'
        where = "Global" if region == "global" else region.upper()
        return page("Sloppi Leaderboard", f"""<p class="kicker">Top 50 · {where} · {mode.title()}</p>
            <h1>Leaderboard</h1><div class="tabs">{tabs}</div>
            <p>Each region has its own rating: only ranked games in that region's Quick Play count.</p>
            <section class="panel">{standings(db.get_leaderboard(mode, 50, region=region), user)}</section>""", user)

    @router.get("/live")
    async def live_matches(user=Depends(signed_in)):
        return page("Live matches", live.content(live.matches(hub, db, user["id"])), user)

    @router.get("/beta")
    async def beta(request: Request):
        return beta_page(viewer(request), cfg.beta_invite)

    @router.get("/faq")
    async def faq():
        return RedirectResponse("/beta#faq", status_code=303)

    @router.get("/register")
    @router.get("/login")
    async def auth(request: Request):
        if viewer(request):
            return RedirectResponse("/account", status_code=303)
        back = request.query_params.get("next", "")
        game = request.query_params.get("code", "")
        ended = "You were signed out, so nothing was changed. Sign in and do it again." if request.query_params.get("ended") == "1" else ""
        return guest_form(request, register=request.url.path == "/register", pair=back == "/pair", next_url=back, error=ended,
                          code=game)

    @router.post("/register")
    async def register(request: Request, form=Depends(checked_form)):
        tag, password = form.get("tag", "").strip(), form.get("password", "")
        back = form.get("next", "")
        back = back if back in RETURN_TO else ""
        pair = back == "/pair"
        game = clean_pair_code(form.get("code", "")) if pair else ""
        signups = app.state.signups
        if signups is not None and not signups.allow(request.client.host if request.client else ""):
            return guest_form(request, register=True, pair=pair, name=tag[:8], next_url=back, code=game,
                              error="Too many sign-ups. Try again in a minute.", status=429)
        try:
            if len(tag) > 8 or len(password) > 128:
                raise ValueError("Use up to 8 characters for your tag and 128 for your password.")
            if password != form.get("confirm", ""):
                raise ValueError("The two passwords don't match.")
            user = await asyncio.to_thread(db.create_user, tag, password)
        except ValueError as exc:
            return guest_form(request, register=True, pair=pair, name=tag[:8], next_url=back, error=str(exc),
                              status=400, code=game)
        code = await asyncio.to_thread(db.new_recovery_code, user["id"])
        return signed_in_page(request, user["id"], recovery_page(user, code, pair_url(game) if pair else back or "/account"))

    @router.get("/recover")
    async def recover_get(request: Request):
        raw = session(request) or secrets.token_urlsafe(32)
        response = recover_form(csrf_field(raw))
        if not session(request):
            response.set_cookie(WEB_COOKIE, raw, **cookie_flags)
        return response

    @router.post("/recover")
    async def recover_post(request: Request, form=Depends(checked_form)):
        code = form.get("friend_code", "").strip()[:12]
        csrf = csrf_field(session(request))
        if not attempts.allow(request.client.host if request.client else "", "recover:" + code.upper()):
            return recover_form(csrf, error="Too many attempts. Try again in a minute.", status=429, name=code)
        if form.get("password", "") != form.get("confirm", ""):
            return recover_form(csrf, error="The two passwords don't match.", status=400, name=code)
        try:
            done = await asyncio.to_thread(db.recover_account, code, form.get("recovery_code", "")[:32],
                                           form.get("password", "")[:128])
        except ValueError as exc:
            return recover_form(csrf, error=str(exc), status=400, name=code)
        if done is None:
            return recover_form(csrf, error="That friend code and recovery code don't match. Use the full code, like "
                                            "TAG#123.", status=401, name=code)
        uid, next_code = done
        return signed_in_page(request, uid, recovery_page(db.get_user_by_id(uid), next_code, "/account",
                                                          recovered=True))

    @router.post("/account/recovery")
    async def recovery_new(request: Request, form=Depends(checked_form), user=Depends(signed_in)):
        code = await asyncio.to_thread(db.new_recovery_code, user["id"])
        return recovery_page(user, code, "/account")

    @router.post("/login")
    async def login(request: Request, form=Depends(checked_form)):
        code, password = form.get("friend_code", "").strip(), form.get("password", "")
        back = form.get("next", "")
        back = back if back in RETURN_TO else ""
        organizer, pair = back == "/to", back == "/pair"
        game = clean_pair_code(form.get("code", "")) if pair else ""
        uid, status = await check_password(request, code, password)
        if status == 429:
            return guest_form(request, organizer=organizer, pair=pair, next_url=back, code=game,
                              error="Too many attempts. Try again in a minute.", status=429)
        if not uid:
            return guest_form(request, organizer=organizer, pair=pair, name=code[:12], next_url=back, code=game,
                              error="Invalid friend code or password.", status=401)
        return sign_in(request, uid, pair_url(game) if pair else back or "/account")

    wrong = {}  # user id -> (wrong game codes in a row, when the first was)

    def pair_page(request, user, message="", status=200, *, done=False, code="", linked=False, hint=False):
        if done:
            body = f"""<p class="kicker">Sign in your game</p><h1>Game signed in</h1>
                <p>Sloppi64 is now signed in as <strong>{escape(user["friend_code"])}</strong>. You can close this page.</p>"""
        else:
            # A link can put a code in the box; only the person who sees it on their own screen should press the button.
            title = "Check your game code" if linked else "Enter your game code"
            check = ("<p>This code came with the link. Press the button only if your own game is showing exactly this "
                     "code now. If somebody sent you the link, close this page: the button would let their game use your "
                     "account.</p>") if linked else ""
            if hint:
                check += ("<p>Compare it with your game's screen one character at a time. These codes never have 0, O, Q, "
                          "1, I, L, 2, Z, 5, S, 6, G, 8, B, U or V in them. If your game says the code expired, press A "
                          "there for a new one.</p>")
            body = f"""<p class="kicker">Sign in your game</p><h1>{title}</h1>{notice(message, error=status >= 400)}{check}
                <form method="post" action="/pair">{csrf_field(session(request))}
                <label>Code shown in Sloppi64<input name="code" value="{escape(code[:9])}" placeholder="ABC-DEF"
                    maxlength="9" autocomplete="off" autocapitalize="characters" required></label>
                <button>Sign in my game as {escape(user["friend_code"])}</button></form>
                <form method="post" action="/logout">{csrf_field(session(request))}
                <button class="secondary">Not you? Sign out</button></form>"""
        return page("Sign in your game", f'<section class="panel auth">{body}</section>', user, status)

    @router.get("/pair")
    @router.get("/PAIR")
    async def pair(request: Request):
        user = viewer(request)
        code = clean_pair_code(request.query_params.get("code", ""))
        if not user:
            return RedirectResponse("/login?next=/pair" + (f"&code={code}" if code else ""), status_code=303, headers=HEADERS)
        # A code from the address is filled in only for somebody on the same network as the game that asked for it, as
        # when the game opens this page itself. A link from a stranger elsewhere fills in nothing.
        asked = app.state.pair_from.get(code.replace("-", ""))
        here = bool(asked and asked[0] == network(request.client.host if request.client else ""))
        return pair_page(request, user, code=code if here else "", linked=here)

    @router.post("/pair")
    async def pair_submit(request: Request, user=Depends(signed_in), form=Depends(checked_form)):
        code = form.get("code", "")
        if not attempts.allow(request.client.host if request.client else "", "pair:" + user["id"]):
            return pair_page(request, user, "Too many attempts. Try again in a minute.", 429, code=code)
        if not await asyncio.to_thread(db.approve_pairing, code, user["id"]):
            now = time.monotonic()
            for uid in [u for u, (_, since) in wrong.items() if now - since > PAIR_TTL_SECONDS]:
                del wrong[uid]
            count, since = wrong.get(user["id"], (0, now))
            wrong[user["id"]] = (count + 1, since)
            return pair_page(request, user, "That code is wrong or has expired. Check the game for a new one.", 400,
                             code=code, hint=count >= 1)
        wrong.pop(user["id"], None)
        return pair_page(request, user, done=True)

    @router.post("/logout")
    async def logout(request: Request, form=Depends(checked_form)):
        db.revoke_token(session(request))
        return sign_out("/")

    def account_view(request, user, message="", status=200, *, deleting=False, uploads="", watching=""):
        link = api.status(user["id"])
        if link["linked"] and request.query_params.get("linked") == "1" and status == 200:
            message = "Your start.gg account is linked."
        return account_page(user, db.player_ratings(user["id"]), link, csrf_field(session(request)),
                            message, status, deleting=deleting, has_recovery=db.has_recovery_code(user["id"]), uploads=uploads,
                            watching=watching, owner=bool(cfg.owner_id) and user["id"] == cfg.owner_id)

    @router.get("/account")
    async def account(request: Request, user=Depends(signed_in)):
        # Below the buttons, which stay where they are.
        return account_view(request, user, uploads="Saved." if request.query_params.get("saved") == "1" else "",
                            watching="Saved." if request.query_params.get("watching") == "saved" else "")

    @router.get("/account/uploads/{what}")
    async def ask_uploads(what: str, request: Request, user=Depends(signed_in)):
        if what not in UPLOADS:
            raise HTTPException(404)
        return upload_question(user, csrf_field(session(request)), what, bool(cfg.owner_id), db.owner_may_watch(user["id"]))

    @router.post("/account/privacy")
    async def privacy(request: Request, form=Depends(checked_form), user=Depends(signed_in)):
        kinds = ("opt_in_replays", "opt_in_debug")
        pressed = [re.fullmatch(r"off|on-([0-9a-f]{32})(-owner)?", form.get(kind, "")) for kind in kinds]
        choices = [m and m[0] != "off" for m in pressed]
        ids = [m and m[1] for m in pressed]
        # One button, one setting: a browser never sends anything else.
        if len(form) != 1 or not any(pressed) or not db.update_privacy(
                user["id"], *choices, *ids, owner_may_watch=bool(cfg.owner_id and pressed[0] and pressed[0][2])):
            return account_view(request, db.get_user_by_id(user["id"]), status=409, uploads="Nothing was turned on: "
                                "these settings had changed since you opened the page. This is how they are now.")
        return RedirectResponse("/account?saved=1", status_code=303)

    @router.post("/account/watching/{word}")
    async def watching(word: str, form=Depends(checked_form), user=Depends(signed_in)):
        if word not in ("off", "on"):
            raise HTTPException(404)
        await hub.set_allow_watching(user["id"], word == "on")
        return RedirectResponse("/account?watching=saved", status_code=303)

    @router.get("/account/startgg/link")
    async def link(request: Request, user=Depends(signed_in)):
        try:
            url = api.authorize_web(user["id"], session(request))
        except StartGGError as exc:
            return account_view(request, user, str(exc), exc.status)
        return RedirectResponse(url, status_code=302, headers=OAUTH_HEADERS)

    @router.post("/account/startgg/unlink")
    async def unlink(form=Depends(checked_form), user=Depends(signed_in)):
        await hub.sets.unlink(user["id"])
        return RedirectResponse("/account", status_code=303)

    @router.post("/account/delete")
    async def delete(request: Request, form=Depends(checked_form), user=Depends(signed_in)):
        uid, status = await check_password(request, user["friend_code"], form.get("password", ""))
        if status == 429:
            return account_view(request, user, "Too many attempts. Try again in a minute.", 429, deleting=True)
        if uid != user["id"]:
            return account_view(request, user, "Incorrect password. Your account is unchanged.", 401, deleting=True)
        await hub.delete_account(user["id"])
        return sign_out("/?deleted=1")

    def desk(request, user, **kwargs):
        return organizer_page(api, user, csrf_field(session(request)), **kwargs)

    @app.get("/to", response_class=HTMLResponse)
    async def organizer(request: Request):
        user = viewer(request)
        if not user:
            return guest_form(request, organizer=True)
        return desk(request, user)

    @router.post("/to/events")
    async def import_event(request: Request, form=Depends(checked_form), user=Depends(signed_in)):
        try:
            req = ImportEvent(event=form.get("event", ""), best_of=int(form.get("best_of", "3")),
                              stage_kinds=[int(n) for n in form.get("stage_kinds", "6,49,16").split(",")],
                              region=form.get("region", "default"))
            await api.sync(user["id"], slug=event_slug(req.event), rules=req.model_dump(exclude={"event"}))
        except ValueError:
            return desk(request, user, message="Check the rules. Best of must be odd and stage IDs must be 0–255.",
                        status=400, values=form)
        except StartGGError as exc:
            return desk(request, user, message=str(exc), status=exc.status, values=form)
        return RedirectResponse("/to", status_code=303)

    @router.post("/to/events/{event_id}/sync")
    async def sync(request: Request, event_id: str, form=Depends(checked_form), user=Depends(signed_in)):
        try:
            await hub.sets.sync(user["id"], event_id)
        except StartGGError as exc:
            return desk(request, user, message=str(exc), status=exc.status)
        return RedirectResponse("/to", status_code=303)

    @app.get("/to/events/{event_id}", response_class=HTMLResponse)
    async def event_bracket_page(request: Request, event_id: str, pool: str = ""):
        user = viewer(request)
        if not user:
            return RedirectResponse("/to", status_code=303)
        try:
            event = api.owned(event_id, user["id"])
        except StartGGError as exc:
            return desk(request, user, message=str(exc), status=exc.status)
        pool_list = pools(db.conn, event_id)
        ids = [p["pool_id"] for p in pool_list]
        current = pool if pool in ids else (ids[0] if ids else "")
        rounds = pool_rounds(db.conn, event_id, current) if current else {}
        return bracket_page(event, pool_list, current, rounds, user)

    @app.get("/to/events/{event_id}/sets/{set_id}", response_class=HTMLResponse)
    async def event_set_page(request: Request, event_id: str, set_id: str):
        user = viewer(request)
        if not user:
            return RedirectResponse("/to", status_code=303)
        try:
            event = api.owned(event_id, user["id"])
        except StartGGError as exc:
            return desk(request, user, message=str(exc), status=exc.status)
        found = set_detail(db.conn, event_id, set_id[:64])
        if not found:
            return desk(request, user, message="Set not found.", status=404)
        detail, games = found
        replays = event_replays(db.conn, user["id"], event_id, set_id=set_id[:64])
        return set_page(event, detail, games, replays, user)

    @app.get("/to/events/{event_id}/replays", response_class=HTMLResponse)
    async def event_replays_page(request: Request, event_id: str, player: str = "", round: str = ""):
        user = viewer(request)
        if not user:
            return RedirectResponse("/to", status_code=303)
        try:
            event = api.owned(event_id, user["id"])
        except StartGGError as exc:
            return desk(request, user, message=str(exc), status=exc.status)
        rows = event_replays(db.conn, user["id"], event_id, player[:64], round[:64])
        return replays_page(event, rows, user, player[:64], round[:64])

    @router.get("/matches", response_class=HTMLResponse)
    async def my_matches(request: Request, opponent: str = "", user=Depends(signed_in)):
        return matches_page(my_replays(db.conn, user["id"], opponent[:64]), user, opponent[:64])

    @router.get("/matches/{upload_id}")
    async def download_my_replay(request: Request, upload_id: str, user=Depends(signed_in)):
        path, name = my_replay_file(db.conn, cfg.upload_dir, user["id"], upload_id)
        return FileResponse(path, media_type="application/octet-stream", filename=name, headers=HEADERS)

    def owner(user=Depends(signed_in)):
        if not cfg.owner_id or user["id"] != cfg.owner_id:
            raise HTTPException(404)
        return user

    @router.get("/recordings", response_class=HTMLResponse)
    async def recordings(player: str = "", user=Depends(owner)):
        return recordings_page(owner_replays(db.conn, player[:64]), user, player[:64])

    @router.get("/recordings/{upload_id}")
    async def download_recording(upload_id: str, user=Depends(owner)):
        path, name = owner_replay_file(db.conn, cfg.upload_dir, upload_id)
        return FileResponse(path, media_type="application/octet-stream", filename=name, headers=HEADERS)

    @app.get("/to/replays/{upload_id}")
    async def download_event_replay(request: Request, upload_id: str):
        user = viewer(request)
        if not user:
            raise HTTPException(status_code=404, detail="Replay not found.")
        path, name = replay_file(db.conn, cfg.upload_dir, user["id"], upload_id)
        return FileResponse(path, media_type="application/octet-stream", filename=name, headers=HEADERS)

    app.include_router(router)
