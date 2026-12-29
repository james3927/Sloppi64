"""What game/build.py refuses, tried on made-up repositories. Nothing here is downloaded, built or run."""
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tarfile
import zipfile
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
    # On Linux the development packages may lie elsewhere; the compiler's and linker's own settings are dropped there, too.
    kept = {"VCPKG_BINARY_SOURCES"} | (build.RELEASE_ENVIRONMENT_LINUX if build.LINUX else set())
    assert not {n.upper() for n in os.environ} & {n.upper() for n in names} - kept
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
    online = ["-DSLOPPI_CURL=ON"] if build.LINUX else []  # Windows has its own way into the internet
    assert [a for a in ran[0] if str(a).startswith("-DSLOPPI")] == online + build.version_options(False)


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


@pytest.mark.parametrize("kept", [False, True])  # a new download, or a file that was there already
def test_a_wrong_source_of_the_online_libraries_is_not_used(tmp_path, monkeypatch, kept):
    ran = []
    monkeypatch.setattr(build.subprocess, "run", lambda cmd, **_: ran.append(cmd))
    monkeypatch.setattr(build.urllib.request, "urlopen", lambda *_, **__: io.BytesIO(b"something else"))
    if kept:
        (tmp_path / "downloads").mkdir()
        for url, _ in build.LINUX_SOURCES.values():
            (tmp_path / "downloads" / url.rsplit("/", 1)[1]).write_bytes(b"something else")
    with pytest.raises(SystemExit, match="is not the expected file"):
        build.online_libraries(tmp_path / "netlibs", tmp_path / "downloads")
    assert not ran and not (tmp_path / "netlibs/recipe.json").exists()


@pytest.mark.parametrize("change", ["nothing", "option", "folder", "pin", "half"])
def test_the_online_libraries_are_built_again_when_the_recipe_changes(tmp_path, monkeypatch, change):
    def download(*_, **__):
        raise ConnectionError("asked for a download")

    monkeypatch.setattr(build.urllib.request, "urlopen", download)
    prefix = tmp_path / "netlibs"
    prefix.mkdir()
    if change != "half":  # the recipe is written last
        (prefix / "recipe.json").write_text(json.dumps([build.LINUX_SOURCES, build.OPENSSL_OPTIONS, build.OPENSSL_HOME, build.CURL_OPTIONS]), encoding="utf-8")
    if change == "option":
        monkeypatch.setattr(build, "CURL_OPTIONS", build.CURL_OPTIONS[1:])
    if change == "folder":
        monkeypatch.setattr(build, "OPENSSL_HOME", "/usr/lib/elsewhere")
    if change == "pin":
        monkeypatch.setattr(build, "LINUX_SOURCES", {k: (url, "0" * 64) for k, (url, _) in build.LINUX_SOURCES.items()})
    if change == "nothing":
        build.online_libraries(prefix, tmp_path / "downloads")
    else:
        with pytest.raises(ConnectionError):
            build.online_libraries(prefix, tmp_path / "downloads")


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
    assert all(re.fullmatch(r"[0-9a-f]{64}", expected) and url.startswith("https://") for url, expected in build.LINUX_SOURCES.values())
    if not (build.GAME / "patches/decomp").is_dir():
        pytest.skip("host.lock is not here: this folder is not a whole copy of the source")
    rows = [line.split() for line in (build.GAME / "host.lock").read_text(encoding="utf-8").splitlines() if line.strip() and line[0] != "#"]
    assert rows and all(re.fullmatch(r"[0-9a-f]{40}", commit) for _, _, commit in rows)


# --- the replay page ---
def test_a_file_that_a_library_takes_away(tmp_path, upstream):
    repo = tmp_path / "lib"
    build.fetch(upstream.url, upstream.first, repo)
    (repo / "a.c").rename(repo / "a.c.old")
    (repo / "a.c.old").write_bytes(b"abcd\n")
    right = {"a.c": None, "a.c.old": build.sha256(repo / "a.c.old")}
    assert build.check_dependency(repo, upstream.first, right) == ""
    assert "a.c" in build.check_dependency(repo, upstream.first, {"a.c.old": right["a.c.old"]})
    assert "a.c.old" in build.check_dependency(repo, upstream.first, {"a.c": None})
    (repo / "a.c").write_bytes(b"x\n")
    assert "a.c" in build.check_dependency(repo, upstream.first, right)


def test_the_engine_gets_the_id_of_this_very_program(tmp_path):
    exe = tmp_path / "Sloppi64.exe"
    exe.write_bytes(b"MZ\0SLOPPI64_STAMP=Dec 26 2026 15:08:03;\0")
    value = 2166136261
    for byte in b"Dec 26 2026 15:08:03":
        value = (value ^ byte) * 16777619 % 2**32
    assert build.play_id(exe) == f"{value:08x}"
    for text in (b"MZ", b"SLOPPI64_STAMP=Dec 26 2026 15:08:03;SLOPPI64_STAMP=Dec 27 2026 15:08:03;"):
        exe.write_bytes(text)
        with pytest.raises(SystemExit, match="does not say when"):
            build.play_id(exe)


def test_the_page_is_packed_whole(tmp_path):
    if not (build.ROOT / "viewer/page").is_dir():
        pytest.skip("viewer/ is not here: this folder is not a whole copy of the source")
    engine = tmp_path / "viewer/engine"
    engine.mkdir(parents=True)
    for name in ("sloppi64.js", "sloppi64.wasm", "engine.json"):
        (engine / name).write_bytes(name.encode())
    build.add_viewer(tmp_path, tmp_path / "package")
    packed = {p.relative_to(tmp_path / "package").as_posix(): p.read_bytes() for p in (tmp_path / "package").rglob("*") if p.is_file()}
    assert set(packed) == {*build.viewer_files(), "wasm/engine.json"} and len(packed) == 18
    assert packed["page/index.html"] == (build.ROOT / "viewer/page/index.html").read_bytes() and packed["wasm/sloppi64.wasm"] == b"sloppi64.wasm"
    # Every file that one of them asks for is there, too.
    for name, data in packed.items():
        for wanted in re.findall(rb"from '(\.\.?/[\w./-]+)'", data):
            assert os.path.normpath(os.path.join(os.path.dirname(name), wanted.decode())).replace(os.sep, "/") in packed, (name, wanted)


STAMP = b"SLOPPI64_STAMP=Dec 26 2026 15:08:03;SLOPPI64_RELEASE=7;"


def windows_zip(tmp_path, change=None):
    """A finished Windows package, as far as the page needs it. change: a file's name in the package -> its content, or None."""
    if not (build.ROOT / "client/port/netplay/viewer_server.cpp").is_file():
        pytest.skip("this folder is not a whole copy of the source")
    (tmp_path / "stamp.exe").write_bytes(STAMP)
    files = {f"viewer/{n}": n.encode() for n in build.viewer_files()} | {f"licenses/Viewer-{n}.txt": n.encode() for n in build.VIEWER_LICENCES}
    files |= {"Sloppi64.exe": STAMP, "viewer/wasm/engine.json": json.dumps({"playId": build.play_id(tmp_path / "stamp.exe"), "sha256": {
        kind: hashlib.sha256(files[f"viewer/wasm/sloppi64.{kind}"]).hexdigest() for kind in ("js", "wasm")}}).encode()}
    files |= change or {}
    with zipfile.ZipFile(tmp_path / "windows.zip", "w") as z:
        for name, data in files.items():
            if data is not None:
                z.writestr("Sloppi64-beta/" + name, data)
    return tmp_path / "windows.zip"


def test_a_linux_package_takes_the_page_of_the_windows_release(tmp_path):
    page = build.release_page(windows_zip(tmp_path))
    exe = tmp_path / "Sloppi64"
    exe.write_bytes(b"\x7fELF SLOPPI64_PLAY_ID=0x" + page[0].upper().encode() + b";")
    build.add_release_page(page, exe, tmp_path / "package")
    packed = {p.relative_to(tmp_path / "package").as_posix(): p.read_bytes() for p in (tmp_path / "package").rglob("*") if p.is_file()}
    assert packed == page[1] and len(packed) == len(build.viewer_files()) + 1 + len(build.VIEWER_LICENCES)
    assert set(build.VIEWER_LICENCES) == set(re.findall(r'"Viewer-([\w-]+)": \(', Path(build.__file__).read_text(encoding="utf-8")))
    for other in (b"\x7fELF", b"SLOPPI64_PLAY_ID=0x0817cb06;"):  # a play id of its own, or another release's
        exe.write_bytes(other)
        with pytest.raises(SystemExit, match="but this program has"):
            build.add_release_page(page, exe, tmp_path / "refused")
    assert not (tmp_path / "refused").exists()


@pytest.mark.parametrize("files, why", [
    ({"Sloppi64.exe": None}, "not a Windows package"),
    ({"Sloppi64.exe": STAMP.replace(b"26", b"27")}, "does not belong to the program"),
    ({"viewer/wasm/sloppi64.wasm": b"another"}, "does not belong to the program"),
    ({"viewer/wasm/engine.json": b"[]"}, "engine.json"),
    ({"viewer/page/index.html": None}, "not whole"),
    ({"viewer/page/more.js": b"x"}, "not whole"),
    ({"licenses/Viewer-musl.txt": None}, "licence is missing"),
])
def test_a_wrong_windows_package_gives_no_page(tmp_path, files, why):
    with pytest.raises(SystemExit, match=why):
        build.release_page(windows_zip(tmp_path, files))


def test_an_archive_says_nothing_about_who_packed_it(tmp_path):
    packed = []
    for folder in ("one", "two"):
        dest = tmp_path / folder / "Sloppi64-x-linux"
        (dest / "lib").mkdir(parents=True)
        for name in ("start.sh", "Sloppi64", "torch", "README.txt", "lib/a.so"):
            (dest / name).write_bytes(name.encode() * 100)
        os.utime(dest / "torch", (1, 1) if folder == "one" else (2_000_000_000, 2_000_000_000))
        build.archive_linux(dest, 1_700_000_000)
        packed.append((tmp_path / folder / "Sloppi64-x-linux.tar.gz").read_bytes())
    assert packed[0] == packed[1]
    assert (tmp_path / "two/SHA256SUMS-linux.txt").read_bytes() == f"{hashlib.sha256(packed[1]).hexdigest()}  Sloppi64-x-linux.tar.gz\n".encode()
    with tarfile.open(tmp_path / "two/Sloppi64-x-linux.tar.gz") as tar:
        entries = {m.name: m for m in tar.getmembers()}
        assert tar.extractfile("Sloppi64-x-linux/lib/a.so").read() == b"lib/a.so" * 100
    assert list(entries) == ["Sloppi64-x-linux", *(f"Sloppi64-x-linux/{n}" for n in ("README.txt", "Sloppi64", "lib", "lib/a.so", "start.sh", "torch"))]
    assert {(m.uid, m.gid, m.uname, m.gname, m.mtime) for m in entries.values()} == {(0, 0, "", "", 1_700_000_000)}
    assert {n.split("/", 1)[1]: m.mode for n, m in entries.items() if "/" in n} == {
        "README.txt": 0o644, "Sloppi64": 0o755, "lib": 0o755, "lib/a.so": 0o644, "start.sh": 0o755, "torch": 0o755}


def test_the_texts_name_what_the_package_needs(tmp_path, monkeypatch):
    needs = {"GLIBC": (2, 38), "GLIBCXX": (3, 4, 30)}
    monkeypatch.setattr(build, "linux_needs", lambda dest: needs)
    for page, words in (({}, "own build"), (("id", {}), "Windows version")):
        build.linux_texts(tmp_path, page)
        text = (tmp_path / "README.txt").read_text(encoding="utf-8")
        assert "glibc 2.38)" in text and words in text and not re.search("@[A-Z]", text) and f"cd {tmp_path.name}\n" in text and "glibc 2.38 or newer" in (tmp_path / "start.sh").read_text(encoding="utf-8")
    needs["GLIBC"] = (2, 39)
    with pytest.raises(SystemExit, match="needs GLIBC 2.39, newer than"):
        build.linux_texts(tmp_path, None)


@pytest.mark.skipif(not build.LINUX, reason="start.sh runs on Linux only")
@pytest.mark.parametrize("ldd, tool, says", [
    ("libzip.so.4 => /x/libzip.so.4", "apt-get", None),
    ("libOpenGL.so.0 => not found", "apt-get", "Try:  sudo apt install libopengl0"),
    ("libOpenGL.so.0 => not found\n\tlibdecor-0.so.0 => not found", "dnf", "Try:  sudo dnf install 'libOpenGL.so.0()(64bit)' 'libdecor-0.so.0()(64bit)'"),
    ("libOpenGL.so.0 => not found\n\tlibdecor-0.so.0 => not found", "pacman", "Try:  sudo pacman -S libdecor libglvnd"),
    ("libnobody.so.7 => not found", "apt-get", "libnobody.so.7"),
    ("libnobody.so.7 => not found", "pacman", "libnobody.so.7"),
    ("/lib/libc.so.6: version `GLIBC_2.38' not found (required by ./Sloppi64)", "apt-get", "too old for Sloppi64"),
    ("/lib/libc.so.6: version `GLIBC_2.38' not found (required by @GAME@/lib/libSDL2-2.0.so.0)", "apt-get", "(required by lib/libSDL2-2.0.so.0)"),
    ("/lib/libx.so.1: version `X_2' not found (required by @GAME@/lib/liby.so.0)", "dnf", "(required by lib/liby.so.0)"),
])
def test_start_names_what_is_missing_and_nobody(tmp_path, ldd, tool, says):
    game, tools = tmp_path / "me/games/Sloppi64", tmp_path / "bin"
    game.mkdir(parents=True)
    tools.mkdir()
    shutil.copyfile(build.GAME / "linux/start.sh", game / "start.sh")
    for path, text in ((game / "Sloppi64", "exit 3"), (game / "torch", ""), (tools / "ldd", f"cat <<'E'\n\t{ldd.replace('@GAME@', str(game))}\nE"), (tools / tool, "")):
        path.write_text(f"#!/bin/sh\n{text}\n")
        path.chmod(0o755)
    for name in ("bash", "sh", "cat", "sed", "sort", "tr", "grep", "uname", "readlink", "dirname", "getconf", "chmod"):
        (tools / name).symlink_to(shutil.which(name))
    done = subprocess.run(["bash", "start.sh"], cwd=game, env={"PATH": str(tools), "HOME": str(tmp_path / "me"), "DISPLAY": ":1"}, capture_output=True, text=True)
    said = done.stdout + done.stderr
    assert str(tmp_path) not in said
    if says is None:
        assert done.returncode == 3 and "code 3" in said
    else:
        assert done.returncode == 1 and says in said and "install \n" not in said and "'()" not in said


@pytest.mark.skipif(not build.LINUX, reason="start.sh runs on Linux only")
@pytest.mark.parametrize("there, chmod_works, says", [
    (("torch",), True, "The file Sloppi64 is missing"),
    (("Sloppi64",), True, "The file torch is missing"),
    (("Sloppi64", "torch"), False, "The file Sloppi64 may not run"),
])
def test_start_says_so_when_a_program_is_missing_or_may_not_run(tmp_path, there, chmod_works, says):
    game, tools = tmp_path / "me/games/Sloppi64", tmp_path / "bin"
    game.mkdir(parents=True)
    tools.mkdir()
    shutil.copyfile(build.GAME / "linux/start.sh", game / "start.sh")
    for name in there:
        (game / name).write_text("#!/bin/sh\n")
        (game / name).chmod(0o644)
    for name in ("bash", "uname", "readlink", "dirname"):
        (tools / name).symlink_to(shutil.which(name))
    # Started from the file manager: no terminal, so a window has to say it.
    for name, text in (("chmod", "" if chmod_works else "exit 1"), ("zenity", 'echo "WINDOW $*"')):
        (tools / name).write_text(f"#!/bin/sh\n{text}\n")
        (tools / name).chmod(0o755)
    done = subprocess.run(["bash", "start.sh"], cwd=game, env={"PATH": str(tools), "HOME": str(tmp_path / "me"), "DISPLAY": ":1"}, capture_output=True, text=True)
    assert done.returncode == 1 and says in done.stderr and "WINDOW" in done.stdout and says in done.stdout
    assert str(tmp_path) not in done.stdout + done.stderr


# Each in two parts, or the check of the public copy would find them here.
SOMEBODY, WEB_USER = b"/home" + b"/somebody/s64/x.c", b'mkdir("/home' + b'/web_user")},f(){/'


@pytest.mark.parametrize("name, data, stops", [
    ("viewer/wasm/sloppi64.js", WEB_USER, False),
    ("viewer/wasm/sloppi64.js", WEB_USER + SOMEBODY, True),
    ("viewer/page/page.mjs", WEB_USER, True),
    ("Sloppi64", SOMEBODY, True),
])
def test_a_linux_package_names_nobodys_home_folder(tmp_path, monkeypatch, name, data, stops):
    monkeypatch.setattr(build, "LINUX", True)
    texts = [f"licenses/{n}.txt" for n in set(build.LINUX_SHIPPED.values()) if " " not in n]
    for item in (*build.LINUX_SHIPPED, "README.txt", "start.sh", "LICENSE.txt", *texts, *(f"lib/{n}" for n in build.LINUX_LIBRARIES), name):
        if item != "lib":
            (tmp_path / item).parent.mkdir(parents=True, exist_ok=True)
            (tmp_path / item).write_bytes(b"")
    (tmp_path / name).write_bytes(data)
    if stops:
        with pytest.raises(SystemExit, match="home folder"):
            build.check_package(tmp_path, name.startswith("viewer"))
    else:
        build.check_package(tmp_path, True)


def test_a_release_takes_only_the_windows_package_of_its_own_number(tmp_path):
    package = windows_zip(tmp_path)
    assert build.release_page(package, 7)[0] == build.release_page(package)[0]
    with pytest.raises(SystemExit, match="is release 7, and game/version.json says 8"):
        build.release_page(package, 8)
    package = windows_zip(tmp_path, {"Sloppi64.exe": STAMP.split(b"SLOPPI64_RELEASE")[0]})
    with pytest.raises(SystemExit, match="is release None"):
        build.release_page(package, 7)


def test_every_packed_library_has_a_checksum_and_a_licence(tmp_path):
    assert build.LINUX_FILES.keys() == build.LINUX_LIBRARIES.keys() and all(re.fullmatch("[0-9a-f]{64}", v) for v in build.LINUX_FILES.values())
    assert not build.LINUX_LIBRARIES.keys() & build.LINUX_SYSTEM
    one, two = tmp_path / "one/usr", tmp_path / "two/usr"  # some libraries can come from another place than the others
    (one / "share/doc/nlohmann-json3-dev").mkdir(parents=True)
    (one / "share/doc/nlohmann-json3-dev/copyright").write_text("Niels Lohmann")
    libraries = {n: (two if n == "libbz2.so.1.0" else one) / "lib/x86_64-linux-gnu" / n for n in build.LINUX_LIBRARIES}
    texts = build.linux_licences(libraries)
    assert texts["nlohmann-json"][0].is_file() and texts["bzip2"][0] == two / "share/doc/libbz2-1.0/copyright" and len(texts) == len(build.LINUX_LIBRARIES) + 1


def test_the_page_libraries_are_fixed():
    for name, commit in build.VIEWER_DEPENDENCIES.items():
        assert name == "stb" or re.fullmatch(r"[0-9a-f]{40}", commit), name
    patch = build.ROOT / "viewer/web/port.patch"
    if not patch.is_file():
        pytest.skip("viewer/ is not here: this folder is not a whole copy of the source")
    tags = re.findall(r"^\+ +GIT_TAG (\S+)", patch.read_text(encoding="utf-8"), re.M)
    assert sorted(tags) == sorted(build.VIEWER_DEPENDENCIES[n] for n in ("sdl2", "zlib", "nlohmann_json", "tinyxml2", "spdlog", "libzip"))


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
