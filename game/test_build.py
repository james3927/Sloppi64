"""What game/build.py refuses, tried on made-up repositories. Nothing here is downloaded, built or run."""
import io
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import romdata  # noqa: E402


def git(repo, *args):
    return subprocess.run(["git", "-C", str(repo), "-c", "user.name=Test", "-c", "user.email=nobody", "-c", "core.autocrlf=false",
                           "-c", "commit.gpgsign=false", *args], check=True, capture_output=True, text=True).stdout.strip()


@pytest.fixture
def upstream(tmp_path):
    repo = tmp_path / "upstream"
    repo.mkdir()
    git(repo, "init", "-q", "-b", "main")
    git(repo, "config", "uploadpack.allowAnySHA1InWant", "true")
    (repo / "a.c").write_bytes(b"abcd\n")
    (repo / ".gitignore").write_bytes(b"*.o\n")
    git(repo, "add", "-A")
    git(repo, "commit", "-qm", "one")
    first = git(repo, "rev-parse", "HEAD")
    (repo / "a.c").write_bytes(b"abce\n")
    git(repo, "commit", "-qam", "two")
    return SimpleNamespace(url=str(repo), first=first, second=git(repo, "rev-parse", "HEAD"))


def same_size_and_time(repo):
    old = (repo / "a.c").stat()
    (repo / "a.c").write_bytes(b"abcX\n")
    os.utime(repo / "a.c", ns=(old.st_atime_ns, old.st_mtime_ns))


CHANGES = {
    "edited": lambda repo: (repo / "a.c").write_bytes(b"something else\n"),
    "edited, same size and time": same_size_and_time,
    "edited and staged": lambda repo: ((repo / "a.c").write_bytes(b"x\n"), git(repo, "add", "a.c")),
    "deleted": lambda repo: (repo / "a.c").unlink(),
    "new file": lambda repo: (repo / "b.c").write_bytes(b"x\n"),
    "new file that git ignores": lambda repo: (repo / "b.o").write_bytes(b"x\n"),
}


@pytest.mark.parametrize("change", CHANGES.values(), ids=CHANGES)
def test_a_changed_checkout_is_not_used(tmp_path, upstream, change):
    """Also when it is still on the right commit, and never by resetting it."""
    dest = tmp_path / "checkout"
    build.fetch(upstream.url, upstream.first, dest)
    build.fetch(upstream.url, upstream.first, dest)  # as it is: fine
    assert build.check_dependency(dest, upstream.first) == ""
    change(dest)
    before = {p.name: p.read_bytes() for p in dest.iterdir() if p.is_file()}
    for commit in (upstream.first, upstream.second):
        with pytest.raises(SystemExit, match="was changed"):
            build.fetch(upstream.url, commit, dest)
    assert before == {p.name: p.read_bytes() for p in dest.iterdir() if p.is_file()}
    assert build.check_dependency(dest, upstream.first).startswith("changed")


def test_another_commit_and_a_foreign_folder(tmp_path, upstream):
    dest = tmp_path / "checkout"
    build.fetch(upstream.url, upstream.first, dest)
    assert build.check_dependency(dest, upstream.second).startswith("on ")
    build.fetch(upstream.url, upstream.second, dest)
    assert build.check_dependency(dest, upstream.second) == ""
    foreign = tmp_path / "foreign"
    foreign.mkdir()
    (foreign / "mine.txt").write_text("keep")
    with pytest.raises(SystemExit, match="not a git checkout"):
        build.fetch(upstream.url, upstream.first, foreign)
    assert [p.name for p in foreign.iterdir()] == ["mine.txt"]


def test_a_patched_library(tmp_path, upstream):
    dest = tmp_path / "library"
    build.fetch(upstream.url, upstream.first, dest)
    (dest / "a.c").write_bytes(b"patched\n")
    patched = {"a.c": build.sha256(dest / "a.c")}
    assert build.check_dependency(dest, upstream.first, patched) == ""
    (dest / "a.c").write_bytes(b"patched differently\n")
    assert "a.c" in build.check_dependency(dest, upstream.first, patched)
    (dest / "a.c").unlink()
    assert "a.c" in build.check_dependency(dest, upstream.first, patched)


@pytest.fixture
def checkout(tmp_path, upstream, monkeypatch):
    """A clean checkout that takes the place of this repository, and an environment that can be changed."""
    repo = tmp_path / "sloppi64"
    build.fetch(upstream.url, upstream.first, repo)
    monkeypatch.setattr(build, "ROOT", repo)
    monkeypatch.setattr(os, "environ", dict(os.environ))
    return repo


@pytest.mark.parametrize("change", CHANGES.values(), ids=CHANGES)
def test_a_release_needs_a_clean_checkout(tmp_path, checkout, change):
    args = SimpleNamespace(vcpkg=None)
    build.check_release(tmp_path / "work", args)
    change(checkout)
    with pytest.raises(SystemExit, match="clean checkout"):
        build.check_release(tmp_path / "work", args)


def test_a_release_reuses_nothing(tmp_path, checkout):
    work = tmp_path / "work"
    work.mkdir()
    build.check_release(work, SimpleNamespace(vcpkg=None))
    with pytest.raises(SystemExit, match="own vcpkg"):
        build.check_release(work, SimpleNamespace(vcpkg=Path("vcpkg")))
    (work / "out").mkdir()
    with pytest.raises(SystemExit, match="new folder"):
        build.check_release(work, SimpleNamespace(vcpkg=None))


def test_the_build_folder_does_not_count_as_a_change(tmp_path, checkout):
    """It is inside the checkout unless --work says otherwise."""
    work = checkout / "build/game"
    build.check_release(work, SimpleNamespace(vcpkg=None))
    (work / "out").mkdir(parents=True)
    (work / "out/a.obj").write_bytes(b"x")
    assert build.checkout_changes(work) == []
    assert build.checkout_changes(tmp_path / "elsewhere") == ["build/game/out/a.obj"]
    (checkout / "build/other.txt").write_bytes(b"x")
    (checkout / "a.c").write_bytes(b"x")
    assert sorted(build.checkout_changes(work)) == ["a.c", "build/other.txt"]


def test_running_the_script_adds_nothing_to_the_checkout(tmp_path):
    for name in ("build.py", "romdata.py"):
        shutil.copyfile(build.GAME / name, tmp_path / name)
    env = {k: v for k, v in os.environ.items() if k != "PYTHONDONTWRITEBYTECODE"}
    subprocess.run([sys.executable, str(tmp_path / "build.py"), "--help"], check=True, capture_output=True, env=env)
    assert sorted(p.name for p in tmp_path.iterdir()) == ["build.py", "romdata.py"]


def test_a_release_takes_no_settings_from_this_pc(tmp_path, checkout):
    names = ["CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "CFLAGS", "CXXFLAGS", "LDFLAGS", "CC", "CXX", "CPATH", "CMAKE_PREFIX_PATH", "CMAKE_TOOLCHAIN_FILE",
             "cmake_generator", "VCPKG_ROOT", "VCPKG_BINARY_SOURCES", "X_VCPKG_ASSET_SOURCES", "VCPKG_OVERLAY_PORTS", "SDL2_DIR", "fmt_ROOT", "PKG_CONFIG_PATH",
             "CCC_OVERRIDE_OPTIONS", "VSCMD_ARG_TGT_ARCH", "GIT_DIR", "GIT_CONFIG_COUNT", "NINJA_STATUS", "PYTHONPATH", "FETCHCONTENT_SOURCE_DIR_IMGUI"]
    for name in names:
        os.environ[name] = "x"
    path = next(n for n in os.environ if n.upper() == "PATH")
    del os.environ["GIT_DIR"], os.environ["GIT_CONFIG_COUNT"]  # git reads these before the build has dropped them
    build.check_release(tmp_path / "work", SimpleNamespace(vcpkg=None))
    assert not {n.upper() for n in os.environ} & {n.upper() for n in names} - {"VCPKG_BINARY_SOURCES"}
    assert os.environ["VCPKG_BINARY_SOURCES"] == "clear" and os.environ[path]


# Not keys of ours: the points G and 2G that the standard for P-256 prints, whose private halves are the numbers 1 and 2.
KEYS = ["6b17d1f2e12c4247f8bce6e563a440f277037d812deb33a0f4a13945d898c296" "4fe342e2fe1a7f9b8ee7eb4a7c0f9e162bce33576b315ececbb6406837bf51f5",
        "7cf27b188d034f7e8a52380304b51ac3c08969e277f21b35a60b48fc47669978" "07775510db8ed040293d9ac69f7430dbba7dade63ce982299e04b79d227873d1"]
VERSION = {"release": 7, "version": "beta7", "update_keys": KEYS}


def test_a_release_knows_its_number_and_keys(tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(build, "GAME", tmp_path)
    (tmp_path / "version.json").write_text(json.dumps(VERSION))
    assert build.version_options(True) == ["-DSLOPPI_RELEASE=7", "-DSLOPPI_VERSION=beta7", f"-DSLOPPI_UPDATE_KEYS={KEYS[0]},{KEYS[1]}",
                                           "-DSLOPPI_UPDATE_TEST=OFF"]
    assert capsys.readouterr().out.split()[-2:] == KEYS  # in full, for the owner to compare
    # Any other build says so, whatever the file says: it must never look for updates.
    assert build.version_options(False) == ["-DSLOPPI_RELEASE=0", "-DSLOPPI_VERSION=dev", "-DSLOPPI_UPDATE_KEYS=", "-DSLOPPI_UPDATE_TEST=OFF"]


@pytest.mark.parametrize("change, words", [
    ({"release": 0}, "whole number"), ({"release": -1}, "whole number"), ({"release": "7"}, "whole number"), ({"release": True}, "whole number"),
    ({"version": ""}, "letters"), ({"version": "beta 7"}, "letters"), ({"version": "7;-DX=1"}, "letters"),
    *(({"update_keys": keys}, "two different P-256 keys") for keys in (
        [], KEYS[:1], KEYS[:1] * 2, KEYS + KEYS[:1], [KEYS[0], "2b"], [KEYS[0], KEYS[1].upper()], [KEYS[0], None],
        [KEYS[0], "1a" * 64], [KEYS[0], KEYS[1][:-1] + "0"], [KEYS[0], KEYS[1][64:] + KEYS[1][:64]], [KEYS[0], "0" * 128]))])
def test_a_release_that_could_never_update_is_not_built(tmp_path, monkeypatch, change, words):
    monkeypatch.setattr(build, "GAME", tmp_path)
    (tmp_path / "version.json").write_text(json.dumps(VERSION | change))
    monkeypatch.setattr(sys, "argv", ["build.py", "--release", "--work", str(tmp_path / "work")])
    monkeypatch.setattr(build, "fetch_host", lambda *_: pytest.fail("it went on"))
    monkeypatch.setattr(build, "check_release", lambda *_: pytest.fail("it went on"))
    with pytest.raises(SystemExit, match=words):
        build.main()


def test_the_compiler_is_told(tmp_path, monkeypatch):
    monkeypatch.setattr(build, "GAME", tmp_path)
    (tmp_path / "twins.csv").write_text("twin,replaces\n")
    ran = []
    monkeypatch.setattr(build, "run", lambda *cmd, **_: ran.append(cmd))
    build.configure(tmp_path / "tree", tmp_path / "out", tmp_path / "vcpkg", {}, build.version_options(False))
    assert [a for a in ran[0] if str(a).startswith("-DSLOPPI")] == build.version_options(False)


@pytest.fixture
def vcpkg(tmp_path, monkeypatch):
    """A vcpkg folder and a download of made-up bytes. `ran` lists what the build starts."""
    root = tmp_path / "vcpkg"
    (root / "scripts").mkdir(parents=True)
    tag = build.VCPKG_PROGRAM.split("/")[-2]
    (root / "scripts/vcpkg-tool-metadata.txt").write_text(f"VCPKG_TOOL_RELEASE_TAG={tag}\n")
    state = SimpleNamespace(root=root, exe=root / "vcpkg.exe", download=b"a program", signer="Valid|CN=Microsoft Corporation, O=Microsoft Corporation, C=US",
                            version=f"vcpkg package management program version {tag}-0123", ran=[])

    def run(cmd, **_):
        state.ran.append(Path(cmd[0]).name)
        return SimpleNamespace(stdout=state.signer if cmd[0] == "powershell" else state.version)

    monkeypatch.setattr(build.subprocess, "run", run)
    monkeypatch.setattr(build.urllib.request, "urlopen", lambda *_, **__: io.BytesIO(state.download))
    monkeypatch.setattr(build, "VCPKG_PROGRAM_SHA256", build.hashlib.sha256(b"a program").hexdigest())
    return state


def test_vcpkg_runs_when_everything_is_right(vcpkg):
    build.vcpkg_program(vcpkg.root)
    assert vcpkg.ran == ["powershell", "vcpkg.exe"] and vcpkg.exe.read_bytes() == b"a program"
    assert (vcpkg.root / "vcpkg.disable-metrics").exists()


def test_vcpkg_is_checked_before_it_runs(vcpkg):
    vcpkg.download = b"another program"
    with pytest.raises(SystemExit, match="not the expected one"):
        build.vcpkg_program(vcpkg.root)
    assert not vcpkg.ran and not list(vcpkg.root.glob("vcpkg.exe*"))

    vcpkg.exe.write_bytes(b"a program that someone changed")
    with pytest.raises(SystemExit, match="was changed"):
        build.vcpkg_program(vcpkg.root)
    assert not vcpkg.ran

    vcpkg.exe.write_bytes(b"a program")
    for signer in ("NotSigned|", "HashMismatch|CN=Microsoft Corporation, O=Microsoft Corporation, C=US", "Valid|CN=Example, O=Example, C=US"):
        vcpkg.signer = signer
        with pytest.raises(SystemExit, match="not signed by Microsoft"):
            build.vcpkg_program(vcpkg.root)
    assert set(vcpkg.ran) == {"powershell"}


def test_vcpkg_version(vcpkg):
    vcpkg.version = "version 2001-01-01-0123"
    with pytest.raises(SystemExit, match="not the version"):
        build.vcpkg_program(vcpkg.root)
    (vcpkg.root / "scripts/vcpkg-tool-metadata.txt").write_text("VCPKG_TOOL_RELEASE_TAG=2001-01-01\n")
    vcpkg.ran.clear()
    with pytest.raises(SystemExit, match="not the version this vcpkg commit names"):
        build.vcpkg_program(vcpkg.root)
    assert not vcpkg.ran


def test_pins():
    assert re.fullmatch(r"[0-9a-f]{64}", build.VCPKG_PROGRAM_SHA256) and re.fullmatch(r"[0-9a-f]{40}", build.VCPKG_COMMIT)
    for name, commit in (build.DEPENDENCIES | build.TORCH_DEPENDENCIES).items():
        assert name == "stb" or re.fullmatch(r"[0-9a-f]{40}", commit), name
    if not (build.GAME / "patches/decomp").is_dir():
        pytest.skip("host.lock is not here: this folder is not a whole copy of the source")
    rows = [line.split() for line in (build.GAME / "host.lock").read_text(encoding="utf-8").splitlines() if line.strip() and line[0] != "#"]
    assert rows and all(re.fullmatch(r"[0-9a-f]{40}", commit) for _, _, commit in rows)


# --- the original game's tables (romdata.py). The numbers here are made up. ---
SOURCE = """#include "x.h"
/* int dOne[2] = { 9, 9 }; */
const int dOne[] =
{
    11, 12, /* } */ 13
};
Pair dTwo[2] = { { 14, &gThing }, { 15, NULL } };
Lights1 dThree = MAKE_LIGHTS(16, 17,
    18);
void work(void)
{
    int local[3] = { 21, 22, 23 };
    static u8 kept[] = { 24, 25 };
    use(local, kept);
}
"""


def row(name, **values):
    found = romdata.initialisers(SOURCE, name)  # the comment that looks like a table counts, too
    _, _, start, end = found[-1]
    return {"file": "a.c", "function": "", "name": name, "nth": str(len(found) - 1), "checksum": romdata.checksum(SOURCE[start:end]), "length": "", "edits": "-",
            "from": "0x1000:3c"} | values


def test_tables_are_emptied(tmp_path, monkeypatch):
    inside = SOURCE[romdata.initialisers(SOURCE, "dTwo")[0][2]:]
    edits = f"{inside.index('14')}+2*1 {inside.index('15')}+2*1"
    listed = [row("dOne", length="3"), row("dTwo", edits=edits, **{"from": "0x80400010:2(cP)"}), row("dThree"), row("local", function="work"),
              row("kept", function="work", length="2")]
    monkeypatch.setattr(romdata, "rows", lambda: listed)
    (tmp_path / "port").mkdir()
    (tmp_path / "a.c").write_text(SOURCE, newline="\n")
    assert romdata.apply(tmp_path) == 5
    text = (tmp_path / "a.c").read_text()
    code = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    assert not re.search(r"\b(1[1-8]|2[1-5])\b", code)
    assert "&gThing" in text and "int dOne[3] =" in text and "const int dOne" not in text
    assert 'srdRomTable(&dTwo, 0x80400010u, "2(cP)");' in text and '24' not in text.split("work(void)")[1]
    lines = text.split("#line 1\n")[1].splitlines()  # a message about a line still names the right one
    assert lines.index("void work(void)") == SOURCE.splitlines().index("void work(void)")
    assert "srdRomTables_a();" in (tmp_path / "port/srd_rom_tables_fill.c").read_text()


def test_another_version_of_the_source_stops_the_build(tmp_path, monkeypatch):
    (tmp_path / "port").mkdir()
    (tmp_path / "a.c").write_text(SOURCE.replace("12", "99"), newline="\n")
    for listed, words in ((row("dOne"), "not the version"), (row("dTwo") | {"name": "dGone"}, "not found")):
        monkeypatch.setattr(romdata, "rows", lambda listed=listed: [listed])
        with pytest.raises(SystemExit, match=words):
            romdata.apply(tmp_path)


def test_the_list_holds_places_not_numbers():
    listed = romdata.rows()
    assert len(listed) > 1000 and len({(r["file"], r["function"], r["name"], r["nth"]) for r in listed}) == len(listed)
    for r in listed:
        assert set(r) == {"file", "function", "name", "nth", "checksum", "length", "edits", "from"}
        assert re.fullmatch(r"[0-9a-f]{16}", r["checksum"]) and re.fullmatch(r"\d*", r["length"] + r["nth"])
        assert re.fullmatch(r"-|\d+\+\d+\*\d+( \d+\+\d+\*\d+)*", r["edits"])
        for place in r["from"].split():
            address, layout = place.split(":")
            assert re.fullmatch(r"[\dabcdshklpABCDSHKLPxyz()]+", layout)
            assert 0x1000 <= int(address, 16) < 0x1AC870 or 0x80400000 <= int(address, 16) < 0x80800000
