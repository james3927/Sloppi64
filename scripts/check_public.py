#!/usr/bin/env python3
"""Fail if this repository, its history or a release file holds personal data, secrets or ROM-derived content.

  python scripts/check_public.py                                  # working tree + every commit, author and message
  python scripts/check_public.py --private-list FILE              # also search for your own private strings
  python scripts/check_public.py --no-repo --path Sloppi64.zip    # a release zip, exe or folder

It opens zips (nested too) and reads ASCII and UTF-16 strings in binaries, and metadata in images. Findings are
printed as "where: type" and never show the matched text. Known public values and files are in public_allowlist.json.
The private list is one string per line, matched without case ("re:" starts a regular expression). Keep it out of
this repository. A pass means these rules found nothing; it does not replace a human review.
"""
from __future__ import annotations

import argparse
import hashlib
import html
import io
import ipaddress
import json
import re
import subprocess
import sys
import zipfile
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
ALLOW = json.loads((HERE / "public_allowlist.json").read_text(encoding="utf-8"))
ALLOWED_VALUES = {v.lower() for v in ALLOW["values"]}
MAX_DEPTH = 5

BAD_EXT = re.compile(r"\.(z64|n64|v64|rom|krec|slrp|s64rec|st\d?|state|sav|sra|eep|fla|db|sqlite3?|pem|key|p12|pfx|ppk|"
                     r"kdbx|env|mio0|aiff?|wav|ctl|tbl|pdb|dmp|log)$|(^|/)(\.env(?!\.example)[^/]*|id_(rsa|ed25519)[^/]*)$", re.I)
SECRETS = [
    ("private-key", r"-----BEGIN [A-Z ]*PRIVATE KEY-----"),
    ("github-token", r"\b(?:gh[pousr]_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{40,})"),
    ("aws-key", r"\b(?:AKIA|ASIA)[0-9A-Z]{16}\b"),
    ("slack-token", r"\bxox[abprs]-[A-Za-z0-9-]{10,}"),
    ("google-key", r"\bAIza[0-9A-Za-z_-]{35}"),
    ("ai-api-key", r"\bsk-(?:ant-|proj-)?[A-Za-z0-9_-]{24,}"),
    ("discord-webhook", r"discord(?:app)?\.com/api/webhooks/\d+/[\w-]{20,}"),
    ("jwt", r"\beyJ[A-Za-z0-9_-]{10,}\.eyJ[A-Za-z0-9_-]{10,}\."),
    ("url-password", r"\b[a-z][a-z0-9+.-]{1,12}://[^/\s:@\"'<>]{1,64}:[^/\s:@\"'<>{}$]{3,}@"),
]
PERSONAL = [
    ("private-ip", r"(?<![\d.])(?:10\.\d{1,3}|192\.168|172\.(?:1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}(?![\d.]*\d)"),
    ("home-folder", r"(?i)(?:[a-z]:[\\/]{1,2}users|(?<![\w.])/(?:home|users))[\\/]{1,2}[a-z0-9_.-]{2,}"),
    ("session-link", r"(?i)\b(?:claude\.ai/(?:code|chat|share)|chatgpt\.com/(?:c|share)|gemini\.google\.com/(?:app|share))/?[\w-]*"),
]
TEXT_ONLY = [
    ("email", r"(?<![\w.+-])[A-Za-z0-9][\w.+-]*@[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}\b"),
    ("ip-address", r"(?<![\d.])(?:\d{1,3}\.){3}\d{1,3}(?![\d.]*\d)"),
    # Any run of hex groups with two colons in it, also after "peer:". allowed_ipv6 decides.
    ("ipv6-address", r"(?:(?<![\w:.])|(?<=[G-Zg-z_]:)(?!:))(?=[0-9A-Fa-f:]*:[0-9A-Fa-f]*:)[0-9A-Fa-f:.]+(?!\w)"),
    ("drive-path", r"(?<![A-Za-z0-9])[A-Za-z]:[\\/]{1,2}(?!Program Files)[\w.-]{2,}"),
    ("network-share", r"(?<![\\\w])\\\\[A-Za-z0-9][\w.-]{2,}\\[A-Za-z][\w$-]{2,}"),
    ("long-number-id", r"(?<![\w.])\d{17,20}(?![\w.])"),
    ("assigned-secret", r"(?i)(?<![A-Za-z])(?:secret|token|password|passwd|api_?key|webhook)\w*[\"']?\s*[:=]\s*[\"'][A-Za-z0-9+/_=-]{24,}[\"']"),
    # A password written straight into a sign-in call: client_login(tag, "...").
    ("login-literal", r"(?i)\w*(?:login|register|sign_?in)\w*\([^()\n]*,\s*\"[^\"\s]{8,}\"\s*\)"),
    ("base64-blob", r"[A-Za-z0-9+/]{400,}={0,2}"),
]
BINARY_ONLY = [
    ("email", r"(?i)\b[a-z0-9][\w.+-]{2,}@[a-z0-9-]{2,}\.(?:com|net|org|edu|gov|io|me|co|au|uk|de|local|localhost)\b"),
    ("build-path", r"(?<![A-Za-z0-9])[A-Za-z]:[\\/]{1,2}(?!Program Files)[A-Za-z][\w. -]{2,}[\\/][\w. -]{2,}"),
]
COMPILED = {k: [(n, re.compile(p)) for n, p in v] for k, v in
            dict(both=SECRETS + PERSONAL, text=TEXT_ONLY, binary=BINARY_ONLY).items()}
OK_IP = re.compile(r"^(?:127\.|0\.0\.0\.0$|255\.255\.255\.|192\.0\.2\.|198\.51\.100\.|203\.0\.113\.)")
OK_IPV6 = ipaddress.IPv6Network("2001:db8::/32")
NUMBER_BLOCK = re.compile(r"\{((?:\s*-?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\s*,){255,}[^{};]*)\}")
HEX_DUMP = re.compile(r"(?:\b[0-9a-fA-F]{2}\b[ \t]?){16}|\b[0-9a-fA-F]{256,}\b")
ROM_MAGIC = {bytes.fromhex(h) for h in ("80371240", "37804012", "40123780")}
PACKED = re.compile(rb"MIO0|Yay0|Yaz0|KRC[01]")
WIDE = re.compile(rb"(?:[\x20-\x7e]\x00){5,}")
ASCII = re.compile(rb"[\x20-\x7e]{5,}")

# --- Disguised emails, phone numbers, short secrets, server folders, SVG ---
_EMAIL_TLD = (
    r"(?:com|net|org|edu|gov|mil|int|info|biz|name|pro|dev|app|xyz|tech|online|site|club|live|"
    r"me|io|co|ai|gg|tv|cc|us|uk|de|fr|au|ca|jp|nl|eu|ch|se|no|fi|dk|be|pl|cz|nz|br|ru|cn|kr|"
    r"tw|hk|sg|mx|es|pt|za|local|localhost)"
)
_EMAIL_AT = r"(?:\s+at\s+|\s*[\[\(\{<]\s*at\s*[\]\)\}>]\s*)"
_EMAIL_DOT = r"(?:\s+dot\s+|\s*[\[\(\{<]\s*dot\s*[\]\)\}>]\s*)"
PEOPLE_TEXT = [
    (
        "disguised-email",
        r"(?i)(?<![\w.+-])[A-Za-z0-9][\w.+-]*(?:"
        r"%40[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}\b"
        r"|" + _EMAIL_AT + r"[A-Za-z0-9-]+(?:(?:\s*\.\s*|" + _EMAIL_DOT + r")[A-Za-z0-9-]+)*" + _EMAIL_DOT + _EMAIL_TLD + r"\b)",
    ),
    (
        "phone-number",
        r"(?<![A-Za-z0-9_./+-])\+[1-9]\d{0,2}(?:[ \t.-]?\(?\d{1,5}\)?){1,6}(?![A-Za-z0-9_-])(?!\.\d)"
        r"|(?<![A-Za-z0-9_.-])\(\d{2,5}\)[ \t.-]?\d{3,4}[ \t.-]\d{3,4}(?![A-Za-z0-9_-])(?!\.\d)"
        r"|(?<![A-Za-z0-9_.-])(?<!\d\.)\d{2,4}([-.])\d{3,4}\1\d{3,4}(?![A-Za-z0-9_-])(?!\.\d)"
        r"|(?<![A-Za-z0-9_.-])0\d{1,4}(?: \d{2,4}){1,4}(?![A-Za-z0-9_-])(?!\.\d)",
    ),
    (
        "short-secret",
        r"(?i)(?<![A-Za-z])(?:secret|token|password|passwd|pwd)(?!_?(?:url|uri|endpoint)\b)\w*[\"']?\s*[:=]\s*([\"'])([^\s\"']{4,})\1",
    ),
    (
        "server-folder",
        r"(?<![\w./+\]-])/data/(?:[A-Za-z0-9_.-]{2,}|[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+)",
    ),
]
COMPILED["text"].extend((n, re.compile(p)) for n, p in PEOPLE_TEXT)

_SHORT_SECRET_PLACEHOLDER = re.compile(
    r"(?i)^(?:([*x._-])\1+$"
    r"|\$(?:[A-Z_][A-Z0-9_]*|\{[^}]+\}|\([^)]+\))|<[^>]+>|\{[^}]+\}|\[[^\]]+\]|%[a-z0-9_()-]*[sdfrx]"
    r"|(?:your|enter|insert|replace|change|dummy|fake|sample|placeholder|example)[_-]\S*"
    r"|\S*[_-]here"
    r"|your_?password|your_?secret|your_?token|change_?me|replace_?me|placeholder|redacted|hidden|"
    r"unknown|unspecified|undefined|none|null|empty|todo|tbd|fixme|example|dummy|fake|secret|password|passwd|pwd|token)$"
)


# Already public when these rules came, each looked at: made-up test sign-ins, and a line in a licence that we must ship. Whole values only.
# New tests use one of these, or make a password when they run. Add nothing that was ever used for real.
_ALREADY_PUBLIC = frozenset((
    "another1234", "brandnew123", "hunter2", "made-up-word-1", "mock", "mock-player", "mock-refresh", "mock-renewed", "password123", "short",
    "sign_in", "stub", "supersecret1", "test-only", "wrong", "wrongpass", "wrongpass1", "1234567890123456789", "chris at kohlhoff dot com"))


def _valid_phone(value):
    digits = re.sub(r"\D", "", value)
    if value.count("(") != value.count(")") or value.count("(") > 1:
        return False
    if value.startswith("+"):
        has_sep = any(c in value for c in " \t.-()")
        return (8 if has_sep else 10) <= len(digits) <= 15
    if value.startswith("("):
        return 8 <= len(digits) <= 13
    if "." in value:
        return 10 <= len(digits) <= 12
    return 9 <= len(digits) <= 12


def _skip_people(kind, value):
    if kind == "phone-number":
        return not _valid_phone(value)
    if kind == "disguised-email":  # .invalid is reserved, so nobody can have such an address
        return value.lower().endswith(".invalid") or value.lower() in _ALREADY_PUBLIC
    if kind == "short-secret":
        m = re.search(r"[:=]\s*([\"'])(.+)\1$", value)
        if not m:
            return True
        val = m.group(2)
        return val.lower() in _ALREADY_PUBLIC or bool(_SHORT_SECRET_PLACEHOLDER.match(val))
    return False


_SVG_ELEM = re.compile(r"(?is)<(?:[a-z_][\w-]*:)?(author|creator|description|desc)\b[^>]*>(.*?)</(?:[a-z_][\w-]*:)?\1>")
_SVG_ATTR = re.compile(
    r"(?is)(?:(?:[a-z_][\w-]*:)?(?:author|creator|description)\s*=\s*(?:\"([^\"]*)\"|'([^']*)')"
    r"|<meta\b[^>]*\bname\s*=\s*[\"'](?:author|creator|description)[\"'][^>]*\bcontent\s*=\s*(?:\"([^\"]*)\"|'([^']*)')"
    r"|<meta\b[^>]*\bcontent\s*=\s*(?:\"([^\"]*)\"|'([^']*)')[^>]*\bname\s*=\s*[\"'](?:author|creator|description)[\"'])"
)


def _clean_svg_text(raw):
    raw = re.sub(r"<!\[CDATA\[(.*?)\]\]>", r"\1", raw, flags=re.DOTALL)
    raw = re.sub(r"<[^>]+>", "", raw)
    return re.sub(r"\s+", " ", html.unescape(raw)).strip()


def scan_svg(rep, where, text):
    for m in _SVG_ELEM.finditer(text):
        cleaned = _clean_svg_text(m.group(2))
        if cleaned:
            scan_line(rep, f"{where}:{text.count(chr(10), 0, m.start()) + 1}", cleaned, ("both", "text"))
    for m in _SVG_ATTR.finditer(text):
        val = next((g for g in m.groups() if g is not None), "")
        cleaned = re.sub(r"\s+", " ", html.unescape(val)).strip()
        if cleaned:
            scan_line(rep, f"{where}:{text.count(chr(10), 0, m.start()) + 1}", cleaned, ("both", "text"))
# ---


class Report:
    def __init__(self, private=()):
        self.found, self.scanned, self.private = [], 0, list(private)

    def add(self, where, kind):
        if (where, kind) not in self.found:
            self.found.append((where, kind))


def load_private(path):
    out = []
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            out.append(re.compile(line[3:] if line.startswith("re:") else re.escape(line), re.I))
    return out


def allowed_ipv6(value):
    """True if this run of hex groups is no address, or one that says nothing about anybody."""
    value = value.rstrip(".")
    for text in (value, value[:-1] if value.endswith(":") else value, value.rpartition(":")[0]):  # as in "ADDRESS: refused" and "ADDRESS:7777"
        try:
            addr = ipaddress.IPv6Address(text)
            break
        except ValueError:
            continue
    else:
        return True
    if addr.is_loopback or addr.is_unspecified or addr in OK_IPV6:
        return True
    if addr.ipv4_mapped is not None:
        return allowed("ip-address", str(addr.ipv4_mapped))
    groups = [g for g in text.split(":") if g]
    if "::" in text and len(groups) < 3 and (len(groups[0]) < 4 or groups[0].lower() == "fe80"):
        return True  # a::b in code, or a made-up example: a computer's own fe80:: address has four more groups
    return "::" not in text and all(len(g) == 2 for g in groups)  # eight bytes with colons between them


def allowed(kind, value):
    return value.lower().rstrip(".,") in ALLOWED_VALUES or (kind == "ip-address" and
           (bool(OK_IP.match(value)) or any(int(p) > 255 for p in value.split(".")))) or (
           kind == "ipv6-address" and allowed_ipv6(value)) or _skip_people(kind, value)


def scan_line(rep, where, text, kinds):
    for group in kinds:
        for kind, pattern in COMPILED[group]:
            if any(not allowed(kind, m.group()) for m in pattern.finditer(text)):
                rep.add(where, kind)
    if any(p.search(text) for p in rep.private):
        rep.add(where, "private-list")


def png_metadata(data):
    pos = 8
    while pos + 8 <= len(data):
        size, kind = int.from_bytes(data[pos:pos + 4], "big"), data[pos + 4:pos + 8]
        if kind in (b"tEXt", b"zTXt", b"iTXt", b"eXIf", b"tIME"):
            return True
        pos += 12 + size
        if kind == b"IEND":
            return pos < len(data)  # data hidden after the image
    return False


def webp_metadata(data):
    pos = 12
    while pos + 8 <= len(data):
        if data[pos:pos + 4] in (b"EXIF", b"XMP "):
            return True
        size = int.from_bytes(data[pos + 4:pos + 8], "little")
        pos += 8 + size + (size & 1)
    return False


def scan_binary(rep, where, data):
    for m in ASCII.finditer(data):
        scan_line(rep, where, m.group().decode("ascii"), ("both", "binary"))
    for m in WIDE.finditer(data):
        scan_line(rep, where, m.group()[::2].decode("ascii"), ("both", "binary"))
    is_exe = data[:2] == b"MZ" or data[:4] == b"\x7fELF"
    if PACKED.search(data) and not is_exe:
        rep.add(where, "n64-packed-data")
    if data[:8] == b"\x89PNG\r\n\x1a\n" and png_metadata(data):
        rep.add(where, "image-metadata")
    if data[:3] == b"\xff\xd8\xff" and (b"Exif\0" in data or b"http://ns.adobe.com/xap" in data):
        rep.add(where, "image-metadata")
    if data[:4] == b"RIFF" and data[8:12] == b"WEBP" and webp_metadata(data):
        rep.add(where, "image-metadata")
    if data[4:8] == b"ftyp" or data[:4] == b"\x1aE\xdf\xa3":
        rep.add(where, "video-file")


def scan(rep, where, data, depth=0, tree=False):
    """tree: a file in the repository, where any binary or number table must be on the allowlist by hash."""
    rep.scanned += 1
    inner = re.sub(r"@[0-9a-f]{10}$", "", where.split("!")[-1].replace("\\", "/"))  # an old version is called NAME@OBJECT
    endings = (inner, inner.split("@")[0])  # game.z64@x is refused too
    pinned = ALLOW["files"].get(hashlib.sha256(data).hexdigest())
    scan_line(rep, where, inner, ("both", "text"))
    if any(BAD_EXT.search(n) for n in endings):
        rep.add(where, "forbidden-file-type")
    if data[:4] in ROM_MAGIC:
        rep.add(where, "n64-rom")
        return
    if data[:4] == b"PK\x03\x04":
        if tree and not pinned:
            rep.add(where, "archive-in-repo")
        if depth >= MAX_DEPTH:
            rep.add(where, "archive-too-deep")
            return
        try:
            with zipfile.ZipFile(io.BytesIO(data)) as z:
                scan_line(rep, where, z.comment.decode("latin-1"), ("both", "text"))
                for info in z.infolist():
                    name = info.filename.replace("\\", "/")
                    if info.is_dir() or name.endswith("/"):
                        continue
                    if any(n.lower().endswith(".o2r") for n in endings) and not name.startswith("shaders/"):
                        rep.add(f"{where}!{name}", "game-asset-archive")
                    scan(rep, f"{where}!{name}", z.read(info), depth + 1)
        except (zipfile.BadZipFile, RuntimeError, NotImplementedError, zlib.error):
            rep.add(where, "unreadable-archive")
        return
    if data[:2] == b"\x1f\x8b" or data[:6] in (b"7z\xbc\xaf\x27\x1c", b"\xfd7zXZ\0") or data[:4] == b"Rar!":
        rep.add(where, "unscanned-archive")
        return
    try:
        text = None if b"\0" in data else data.decode("utf-8")
    except UnicodeDecodeError:
        text = None
    if any(n.lower().endswith(".svg") for n in endings):
        svg_text = text if text is not None else (
            data.decode("utf-16", "replace") if data[:2] in (b"\xff\xfe", b"\xfe\xff") else None
        )
        if svg_text is not None:
            scan_svg(rep, where, svg_text)
    if text is None:
        if tree and not pinned:
            rep.add(where, "unlisted-binary")
        scan_binary(rep, where, data)
        return
    for n, line in enumerate(text.splitlines(), 1):
        scan_line(rep, f"{where}:{n}", line, ("both", "text"))
        if HEX_DUMP.search(line) and not pinned:
            rep.add(f"{where}:{n}", "hex-dump")
    if not pinned:
        for m in NUMBER_BLOCK.finditer(text):
            if not re.search(r"[1-9]", m[1].replace("0x", "")):
                continue  # an all-zero table carries no data
            rep.add(f"{where}:{text.count(chr(10), 0, m.start()) + 1}", "number-table")


def git(root, *args, data=None):
    return subprocess.run(["git", "-C", str(root), *args], input=data, capture_output=True, check=True).stdout


def scan_repo(rep, root):
    names = [n for n in git(root, "ls-files", "-z", "-co", "--exclude-standard").decode("utf-8").split("\0") if n]
    seen = set()
    for name in names:
        path = root / name
        if path.is_symlink():
            rep.add(name, "symlink")
        elif path.is_file():
            data = path.read_bytes()
            seen.add((name, hashlib.sha256(data).hexdigest()))
            scan(rep, name, data, tree=True)
    commits = git(root, "rev-list", "--all").decode().split()
    if not commits:
        return len(names), 0
    # Every version of every file that any commit or tag can reach.
    objects = [line.partition(" ")[::2] for line in git(root, "rev-list", "--all", "--objects").decode("utf-8").splitlines()]
    blob = io.BytesIO(git(root, "cat-file", "--batch", data="".join(o + "\n" for o, _ in objects).encode()))
    for sha, name in objects:
        _, kind, size = blob.readline().decode().split()
        data = blob.read(int(size))
        blob.read(1)
        if kind == "blob" and (name, hashlib.sha256(data).hexdigest()) not in seen:
            scan(rep, f"{name}@{sha[:10]}", data, tree=True)
        elif kind in ("commit", "tag"):
            where = f"{kind} {sha[:10]}"
            head, _, message = data.decode("utf-8", "replace").partition("\n\n")
            for line in head.splitlines():
                who = re.match(r"(?:author|committer|tagger) (.*>) \d+ [+-]\d{4}$", line)
                if who and who.group(1) not in ALLOW["authors"]:
                    rep.add(where, "unlisted-author")
                if who and any(p.search(line) for p in rep.private):
                    rep.add(where, "private-list")
            for line in message.splitlines():
                scan_line(rep, where, line, ("both", "text"))
    for ref in git(root, "for-each-ref", "--format=%(refname)").decode("utf-8").splitlines():
        scan_line(rep, f"ref {ref}", ref, ("both", "text"))
    return len(names), len(commits)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", type=Path, default=HERE.parent)
    ap.add_argument("--no-repo", action="store_true", help="scan only --path")
    ap.add_argument("--path", type=Path, action="append", default=[], help="also scan this file or folder")
    ap.add_argument("--private-list", type=Path)
    args = ap.parse_args(argv)
    rep = Report(load_private(args.private_list) if args.private_list else ())
    if not args.no_repo:
        files, commits = scan_repo(rep, args.root)
        print(f"repository: {files} files, {commits} commits")
    for path in args.path:
        if not path.exists():
            sys.exit(f"no such path: {path}")
        for p in sorted(path.rglob("*")) if path.is_dir() else [path]:
            if p.is_file():
                scan(rep, p.relative_to(path).as_posix() if path.is_dir() else p.name, p.read_bytes())
    for where, kind in rep.found:
        print(f"  {where}: {kind}")
    note = f"private list: {len(rep.private)} entries" if rep.private else "no private list given"
    print(f"{'FAIL' if rep.found else 'PASS'}: {len(rep.found)} findings in {rep.scanned} items ({note})")
    return 1 if rep.found else 0


if __name__ == "__main__":
    sys.exit(main())
