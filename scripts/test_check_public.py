"""Tests for check_public.py, plus a check that the vendored RMG-K files still match upstream. Run: pytest scripts"""
import hashlib
import io
import re
import struct
import subprocess
import zipfile
from pathlib import Path

import check_public as cp
import pytest

ROOT = Path(__file__).resolve().parent.parent
AT, DOT = "@", "."  # samples are assembled here so this file itself stays clean


def kinds(name, data, tree=False, private=()):
    rep = cp.Report([re.compile(p, re.I) for p in private])
    cp.scan(rep, name, data if isinstance(data, bytes) else data.encode(), tree=tree)
    return {k for _, k in rep.found}


def make_zip(**files):
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w") as z:
        for name, data in files.items():
            z.writestr(name.replace("__", "/").replace("_dot_", "."), data)
    return out.getvalue()


@pytest.mark.parametrize("kind,text", [
    ("private-ip", "host = 192.168" + DOT + "77.5"),
    ("private-ip", "10" + DOT + "1.2.3"),
    ("ip-address", "server 8.8" + DOT + "4.4"),
    ("email", "mail someone" + AT + "example.org"),
    ("home-folder", "C:" + "\\Users\\someone\\x"),
    ("home-folder", "/home" + "/someone/x"),
    ("drive-path", "E:" + "/build-box/out"),
    ("network-share", "copy " + "\\\\" + "nasbox" + "\\" + "share\\x"),
    ("private-key", "-----BEGIN OPENSSH " + "PRIVATE KEY-----"),
    ("github-token", "ghp" + "_" + "a1" * 18),
    ("discord-webhook", "https://discord.com/api/web" + "hooks/123/" + "a" * 30),
    ("assigned-secret", "admin_token = " + '"' + "Zx9" * 10 + '"'),
    ("login-literal", "client_register(tag, " + '"' + "some-pass-99" + '");'),
    ("url-password", "postgres" + "://bob:hunter22" + AT + "db/x"),
    ("long-number-id", "user " + "12345678" + "9012345678"),
    ("session-link", "https://claude" + ".ai/code/session_1"),
    ("base64-blob", "A" * 500),
    ("hex-dump", "0a " * 16),
    ("number-table", "x = {" + "0x12, " * 300 + "0};"),
])
def test_text_rules(kind, text):
    assert kind in kinds("a.txt", text)


def test_all_zero_table_is_not_data():
    assert not kinds("a.c", "x = {" + "0," * 300 + "0};")


def test_clean_text_passes():
    assert kinds("a.py", "bind 127.0.0.1 and 203.0.113.9, see https://example.org/a:b v1.2.3\n") == set()


@pytest.mark.parametrize("magic", ["80371240", "37804012", "40123780"])
def test_rom_is_found_whatever_it_is_called(magic):
    rom = bytes.fromhex(magic) + bytes(64)
    assert "n64-rom" in kinds("notes.txt", rom)
    assert "n64-rom" in kinds("a.zip", make_zip(readme_dot_txt=rom))
    assert "n64-rom" in kinds("a.zip", make_zip(inner_dot_dat=make_zip(x=rom)))


def test_asset_archive():
    assert "game-asset-archive" in kinds("game.o2r", make_zip(textures__a=b"x"))
    assert kinds("f3d.o2r", make_zip(shaders__a=b"x")) == set()
    assert "archive-in-repo" in kinds("a.zip", make_zip(a=b"x"), tree=True)


def test_strings_in_binaries():
    path = "E:" + "\\build-box\\tree\\main.c"
    assert "build-path" in kinds("a.exe", b"MZ\0\1" + path.encode() + b"\0")
    assert "build-path" in kinds("a.exe", b"MZ\0\1" + path.encode("utf-16-le") + b"\0\0")
    assert "private-list" in kinds("a.exe", b"MZ\0\1" + "SecretName".encode("utf-16-le") + b"\0", private=["secretname"])
    assert "unlisted-binary" in kinds("a.bin", b"\0\1\2", tree=True)


def test_image_metadata():
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + bytes(4)
    head = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", bytes(13))
    assert "image-metadata" in kinds("a.png", head + chunk(b"tEXt", b"Author\0x") + chunk(b"IEND", b""))
    assert "image-metadata" in kinds("a.png", head + chunk(b"IEND", b"") + b"extra")
    assert kinds("a.png", head + chunk(b"IEND", b"")) == set()
    assert "image-metadata" in kinds("a.jpg", b"\xff\xd8\xff\xe1\0\0Exif\0\0")


def test_history_authors_messages_and_deleted_files(tmp_path):
    def git(*args):
        subprocess.run(["git", "-C", str(tmp_path), *args], check=True, capture_output=True)
    git("init", "-q")
    git("config", "user.name", "Some Body")
    git("config", "user.email", "some" + AT + "example.org")
    (tmp_path / "gone.txt").write_text("ip 192.168" + DOT + "77.5\n")
    git("add", ".")
    git("commit", "-qm", "mention 10" + DOT + "9.8.7")
    git("rm", "-q", "gone.txt")
    git("commit", "-qm", "remove it")
    rep = cp.Report()
    cp.scan_repo(rep, tmp_path)
    assert {k for w, k in rep.found if w.startswith("gone.txt@")} == {"private-ip", "ip-address"}
    assert {k for w, k in rep.found if w.startswith("commit")} >= {"unlisted-author", "private-ip"}


def test_output_never_shows_the_match(tmp_path, capsys):
    secret = "ghp" + "_" + "b2" * 18
    (tmp_path / "a.txt").write_text(secret)
    assert cp.main(["--no-repo", "--path", str(tmp_path)]) == 1
    out = capsys.readouterr().out
    assert "a.txt:1: github-token" in out and secret not in out


@pytest.mark.skipif((ROOT.parent / "stage.py").is_file(), reason="only a staged copy has the vendored files")
def test_vendored_rmgk_matches_upstream_hashes():
    base = ROOT / "client/rmgk"
    rows = re.findall(r"^  (\S+)  ([0-9a-f]{64})  #", (base / "UPSTREAM").read_text(encoding="utf-8"), re.M)
    assert len(rows) > 25
    for name, want in rows:
        assert hashlib.sha256((base / name).read_bytes()).hexdigest() == want, name


# --- File, branch and tag names, and IPv6 ---


def test_names_use_full_text_rules(tmp_path):
    assert "email" in kinds("notes-someone" + AT + "example.org.txt", "ok\n")
    assert "ip-address" in kinds("server-8.8" + DOT + "4.4.txt", "ok\n")
    z = make_zip(**{"user-12345678" + "9012345678__notes_dot_txt": b"ok\n"})
    assert "long-number-id" in kinds("a.zip", z)

    def git(*args):
        subprocess.run(["git", "-C", str(tmp_path), *args], check=True, capture_output=True)

    git("init", "-q")
    git("config", "user.name", "Some Body")
    git("config", "user.email", "some" + AT + "example.org")
    (tmp_path / "a.txt").write_text("ok\n")
    git("add", ".")
    git("commit", "-qm", "init")
    git("branch", "feat/8.8" + DOT + "4.4")
    git("tag", "v-someone" + AT + "example.org")
    rep = cp.Report()
    cp.scan_repo(rep, tmp_path)
    assert ("ref refs/heads/feat/8.8" + DOT + "4.4", "ip-address") in rep.found
    assert ("ref refs/tags/v-someone" + AT + "example.org", "email") in rep.found


@pytest.mark.parametrize("name", [
    "assets/sprite" + AT + "2x_hd.png",
    "docs/203.0" + DOT + "113.9-notes.md",
    "notes/127.0" + DOT + "0.1-local.txt",
    "build/v1.2" + DOT + "3/out.txt",
    "tickets/pr-123456.md",
])
def test_file_name_lookalikes_are_not_found(name):
    assert kinds(name, "ok\n") == set()


@pytest.mark.parametrize("name", ["game.z64" + AT + "x.txt", "game.z64@2", "x/id_rsa@home", "game.z64@0123456789", "x@y/game.z64",
                                  "x@y/game.z64@0123456789"])
def test_an_at_sign_does_not_hide_a_forbidden_file(name):
    assert "forbidden-file-type" in kinds(name, "ok\n")


@pytest.mark.parametrize("old", ["", "@0123456789", "@2"])
def test_old_versions_get_the_same_rules_as_the_present_file(old):
    assert "game-asset-archive" in kinds("BattleShip.o2r" + old, make_zip(textures__a=b"x"))
    svg = "<svg><metadata><dc:creator>alice&#" + "64;example" + DOT + "com</dc:creator></metadata></svg>"
    assert "email" in kinds("icon.svg" + old, svg)


def test_ref_name_lookalikes_are_not_found(tmp_path):
    def git(*args):
        subprocess.run(["git", "-C", str(tmp_path), *args], check=True, capture_output=True)

    git("init", "-q")
    git("config", "user.name", "Some Body")
    git("config", "user.email", "some" + AT + "example.org")
    (tmp_path / "a.txt").write_text("ok\n")
    git("add", ".")
    git("commit", "-qm", "init")
    git("branch", "feature/v1.2" + DOT + "3")
    git("branch", "fix/0.0" + DOT + "0.0-bind")
    git("tag", "beta5")
    git("tag", "release-123456")
    rep = cp.Report()
    cp.scan_repo(rep, tmp_path)
    assert [x for x in rep.found if x[0].startswith("ref ")] == []


COL = ":"
# These start like the addresses that are set aside for examples (RFC 9637), as do the phone numbers below. The checker finds both all the same.
FULL = COL.join("3fff 111 222 1 22 33 44 55".split())
SHORT = FULL[:12] + COL * 2 + "2"


@pytest.mark.parametrize("text", [
    f"host {FULL}", f"from {FULL}: timeout", f"{FULL}:7777", f"it was {FULL}.", f"trail {FULL[:17]}{COL * 2}", f"{FULL}/64",
    f"peer {SHORT}: refused", f"{SHORT}:7777", f"addr:{SHORT}", f"udp://[{SHORT}]:7", f"peer={SHORT},", f"[{SHORT}%eth0]:80", f"({SHORT.upper()})",
    f"link fe80{COL * 2}{FULL[15:]}", f"local fd12{COL * 2}1", f"local fdab{COL * 2}cafe",
    "mapped " + COL * 2 + "ffff:10" + DOT + "0.0.1", "mapped " + COL * 2 + "ffff:8.8" + DOT + "4.4",
])
def test_ipv6_addresses_are_found(text):
    assert "ipv6-address" in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "std::string s = a::b;",
    "time 12:34:56 and 01:23:45:67 and 12:34:56.789",
    "mac 0a:1b:2c:3d:4e:5f and bytes 00:11:22:33:44:55:66:77",
    "loopback ::1 and docs 2001:db8::/32 and 2001:db8::1",
    "mapped doc ::ffff:203.0.113.9 and ::add()",
    "c array {0x1234, 0x5678, 0x9abc} frame 120:240 v1.2.3 slice[::2]",
    "ns::add::b1 case 1::2 T1::add2::c3 0:1:2 {a:1,b:2,c:3} 1::",
    "fe80::1%eth0 and [FE80::10]:80",
    "1:2:3:4:5:6:7:8:9:10 at 2026-12-25T10:11:12: ok",
])
def test_ipv6_lookalikes_are_not_found(text):
    assert "ipv6-address" not in kinds("a.txt", text)


# --- Disguised emails, phone numbers, short secrets, server folders, SVG ---
PCT40 = "%" + "40"


@pytest.mark.parametrize("text", [
    "mailto:alice" + PCT40 + "example" + DOT + "com",
    "bob.smith+1" + PCT40 + "sub.example" + DOT + "org",
    "contact alice" + " at " + "example" + " dot " + "com",
    "contact bob.jones" + " [at] " + "mail.example" + " [dot] " + "co" + " [dot] " + "uk",
    "reach carol" + " (at) " + "example" + " (dot) " + "net",
])
def test_disguised_email_detected(text):
    assert "disguised-email" in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "look at a dot in the middle of the screen",
    "aim at the dot on the target",
    "hosted at github" + DOT + "com and docs" + DOT + "python" + DOT + "org",
    "width=100" + PCT40 + "0&height=200",
    "std::vector<int> v; // point at x dot product",
    "progress 100" + PCT40 + "example",
    "email=demo" + PCT40 + "example" + DOT + "invalid",
])
def test_disguised_email_lookalikes_ignored(text):
    assert "disguised-email" not in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "call +" + "1-555" + "-555-0199",
    "tel +" + "1 (555) " + "555-0199",
    "uk +" + "44 20 " + "7946 0958",
    "au +" + "61491" + "570156",
    "local (" + "555) " + "555-0199.",
    "dash 555" + "-555-" + "0199",
    "dots 555" + DOT + "555" + DOT + "0199",
    "mobile 0491" + " 570 " + "156",
])
def test_phone_number_detected(text):
    assert "phone-number" in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "date 2026-12-25 and 12-25-2026",
    "ip 203.0.113.9 and 192.168.1.1",
    "version 10.123.456 and range 8000-8080",
    "uuid 12345678-1234-5678-1234-123456789012",
    "offset = base + 12345678; viewBox='0 100 200 300'",
    "small +10000000 and semver 1.2.3+2026122501",
])
def test_phone_number_lookalikes_ignored(text):
    assert "phone-number" not in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "pass" + 'word = "abc123"',
    "pass" + "wd = 'hunter3'",
    "pw" + 'd: "letmein1"',
    '"sec' + 'ret": "s3cr3t!"',
    "auth_tok" + 'en = "tok_9876"',
    "db_pass" + 'word="a=b:c1"',
    "pw" + 'd = "' + "abcd1234" * 4 + '"',
    "pass" + 'word = "my-dog-rex"',
    "pass" + 'word = "hunter22"',
    "tok" + 'en2 = "xmock"',
])
def test_short_secret_detected(text):
    assert "short-secret" in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "pass" + "word = user_password",
    "pass" + "word = get_password()",
    "pass" + 'word = ""',
    "tok" + "en = ''",
    "pass" + 'word = "YOUR_PASSWORD"',
    "tok" + 'en = "CHANGE_ME"',
    "sec" + 'ret = "<your-secret>"',
    "pass" + 'wd = "${PASSWD}"',
    "pw" + 'd = "****"',
    "tok" + 'en_url = "https://example.com/token"',
    "pass" + 'word = "supersecret1"',
])
def test_short_secret_lookalikes_ignored(text):
    assert "short-secret" not in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "cd /da" + "ta/sloppi",
    'DB="/da' + 'ta/backups/daily"',
    "DIR=/da" + "ta/logs",
    "mount /da" + "ta/uploads/",
    "open('/da" + "ta/a/b')",
])
def test_server_folder_detected(text):
    assert "server-folder" in kinds("a.txt", text)


@pytest.mark.parametrize("text", [
    "https://example.com/da" + "ta/users",
    "http://localhost:8080/da" + "ta/items",
    "http://[::1]/da" + "ta/items",
    "assets/da" + "ta/levels and ./da" + "ta/cache and ../da" + "ta/tmp",
    "/var/da" + "ta/cache and //nas/da" + "ta/share",
    "mkdir /da" + "ta/",
])
def test_server_folder_lookalikes_ignored(text):
    assert "server-folder" not in kinds("a.txt", text)


@pytest.mark.parametrize("kind,svg", [
    ("email", "<svg><metadata><dc:creator><cc:Agent><dc:title>alice&#" + "64;example" + DOT + "com</dc:title></cc:Agent></dc:creator></metadata></svg>"),
    ("email", "<svg><desc>reach bob&#" + "x40;example" + DOT + "org</desc></svg>"),
    ("phone-number", "<svg><metadata><dc:description>call &#" + "43;1-555" + "-555-0199</dc:description></metadata></svg>"),
    ("disguised-email", "<svg><desc>alice\n at example\n dot com</desc></svg>"),
    ("home-folder", '<svg><meta name="author" content="C:&#' + '92;Users&#' + '92;alice&#' + '92;art.svg"/></svg>'),
    ("email", '<svg><metadata><rdf:Description dc:creator="carol&#' + '64;example' + DOT + 'net"/></metadata></svg>'),
    ("phone-number", ("<svg><desc>tel +" + "1-555-" + "555-0199</desc></svg>").encode("utf-16")),
])
def test_svg_metadata_detected(kind, svg):
    assert kind in kinds("icon.svg", svg)


@pytest.mark.parametrize("svg", [
    '<svg xmlns="http://www.w3.org/2000/svg"><title>Play</title><desc>Clean play triangle icon</desc></svg>',
    '<svg viewBox="0 0 800 600"><path d="M 100 200 300 400"/></svg>',
    "<svg><metadata><dc:creator>Project Icon Set</dc:creator><dc:description>Version 1.2.3 button</dc:description></metadata></svg>",
    '<svg><meta name="author" content="Open Source Icons"/><rect id="r-100-200" width="100" height="200"/></svg>',
    "<svg><desc>See https://example.org/assets/data/icon.svg for source</desc></svg>",
    '<svg><metadata><rdf:Description dc:description="pass' + 'word = &quot;YOUR_PASSWORD&quot; at 127.0.0.1"/></metadata></svg>',
])
def test_svg_lookalikes_ignored(svg):
    assert kinds("icon.svg", svg) == set()
