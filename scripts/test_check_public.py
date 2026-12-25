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
