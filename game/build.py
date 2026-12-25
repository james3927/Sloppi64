#!/usr/bin/env python3
"""Build Sloppi64.exe on Windows from this repository. Needs no ROM.

    python game/build.py                    # fetch, patch and build into build/game
    python game/build.py --package NAME     # also make build/game/NAME, a folder to play from or zip
    python game/build.py --work ../s64      # build somewhere else (a short path without spaces is best)
    python game/build.py --release --package NAME    # a build to publish: new folder, clean commit, nothing reused

Steps:
 1. fetch the four upstream projects in host.lock at exactly those commits (build/game/host);
 2. copy them to build/game/tree, apply game/patches, add our online code from client/, and empty the original game's data tables
    (romdata.py: the game reads those from the player's ROM);
 3. build the libraries with vcpkg, at the commit below (build/game/vcpkg; --vcpkg uses your own checkout instead);
 4. configure and compile (build/game/out).
A later run repeats steps 2 to 4 and rebuilds only what changed. docs/building.md lists the tools you need.

Every download is fixed: git commits for the projects, vcpkg and the libraries CMake fetches; hashes for the rest. Before reusing a
folder this script compares each file with its commit, and stops if one differs. It never resets a folder with changes in it.
"""
import argparse
import csv
import hashlib
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import urllib.request
from pathlib import Path

sys.dont_write_bytecode = True  # or importing romdata would add a file to the checkout, and --release needs a clean one
import romdata  # noqa: E402

GAME = Path(__file__).resolve().parent
ROOT = GAME.parent
VCPKG_URL = "https://github.com/microsoft/vcpkg.git"
VCPKG_COMMIT = "55fb359e40baf605d62f691e238d79158289e29d"
# Microsoft's program for this commit (scripts/vcpkg-tool-metadata.txt names the version) and its SHA-256, as GitHub lists it.
VCPKG_PROGRAM = "https://github.com/microsoft/vcpkg-tool/releases/download/2026-11-30/vcpkg.exe"
VCPKG_PROGRAM_SHA256 = "7c4019759e715731e068fe689b91e3c95c0dd2d3e64da80300c0e90cc3ca565b"
VCPKG_PORTS = ["sdl2", "glew", "libzip", "nlohmann-json", "spdlog", "tinyxml2", "opengl"]
VSWHERE = r"Microsoft Visual Studio\Installer\vswhere.exe"

# Runs at the end of the port's top-level CMakeLists, after it has set the options for our C files ("twins").
TWIN_CMAKE = """\
function(srd_twin_options)
    foreach(source IN LISTS SRD_TWINS)
        get_source_file_property(opts "${source}" COMPILE_OPTIONS)
        list(PREPEND opts "-I${SRD_ROOT}/pc/twins")
        string(REPLACE "-include;" "/FI" opts "${opts}")
        list(TRANSFORM opts REPLACE "^-I" "/I")
        list(TRANSFORM opts PREPEND "/clang:" REGEX "^-[fW]")
        set_property(SOURCE "${source}" PROPERTY COMPILE_OPTIONS "${opts}")
    endforeach()
    # The link step calls lld-link directly, so give it the sanitizer runtime instead of the compiler option.
    get_target_property(opts "${PROJECT_NAME}" LINK_OPTIONS)
    list(REMOVE_ITEM opts "-fsanitize=undefined")
    set_property(TARGET "${PROJECT_NAME}" PROPERTY LINK_OPTIONS "${opts}")
    execute_process(COMMAND "${CMAKE_C_COMPILER}" /clang:--print-runtime-dir
                    OUTPUT_VARIABLE runtime_dir OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
    find_library(SRD_UBSAN_RUNTIME NAMES clang_rt.ubsan_standalone-x86_64 clang_rt.ubsan_standalone
                 HINTS "${runtime_dir}" "${runtime_dir}/../windows" NO_DEFAULT_PATH REQUIRED)
    target_link_libraries("${PROJECT_NAME}" PRIVATE "${SRD_UBSAN_RUNTIME}")
endfunction()
# A thousand -D flags do not fit on a Windows command line.
set(CMAKE_NINJA_FORCE_RESPONSE_FILE 1 CACHE BOOL "" FORCE)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    cmake_language(DEFER CALL srd_twin_options)
endif()
"""


def run(*cmd, **kw):
    subprocess.run([str(c) for c in cmd], check=True, **kw)


def git(where, *args, **kw):
    return subprocess.run(["git", "-c", "core.autocrlf=false", "-c", "core.eol=lf", "-c", "core.longpaths=true",
                           "-c", "advice.detachedHead=false", "-C", str(where), *map(str, args)], **kw)


def writable(func, path, _):
    os.chmod(path, stat.S_IWRITE)
    func(path)


def changes(repo, nested=(), ignored=True):
    """Files in this checkout that are not exactly its commit's: changed, missing or extra.

    A separate index makes git read every file again, so a change that kept its size and time is seen as well. `nested` are the
    other checkouts inside this one. With ignored=False, files the project itself ignores (such as build output) are left out.
    """
    with tempfile.TemporaryDirectory() as tmp:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(tmp) / "index"), GIT_OPTIONAL_LOCKS="0")
        git(repo, "read-tree", "HEAD", env=env, check=True)
        out = git(repo, "-c", "core.fileMode=false", "diff", "--name-only", "--ignore-submodules=all", "-z", env=env, check=True,
                  capture_output=True).stdout
        out += git(repo, "ls-files", "-o", "-z", *([] if ignored else ["--exclude-standard"]), env=env, check=True,
                   capture_output=True).stdout
    names = [n.rstrip("/") for n in out.decode("utf-8", "replace").split("\0") if n]
    return [n for n in names if n not in nested]


def fetch(url, commit, dest, nested=(), ignored=True):
    """Check out exactly this commit, with no history, or prove that an earlier run's checkout still is exactly it."""
    if dest.exists() and any(dest.iterdir()) and not (dest / ".git").is_dir():
        # The host project's folder is made first, so only the folders it leaves for the nested projects can be here already.
        sys.exit(f"build: {dest} has files but is not a git checkout; move it away")
    dest.mkdir(parents=True, exist_ok=True)
    if not (dest / ".git").exists():
        git(dest, "init", "-q", check=True)
    head = git(dest, "rev-parse", "-q", "--verify", "HEAD", capture_output=True, text=True).stdout.strip()
    if head:
        # Never overwrite someone's work: a changed checkout stops the build, whatever commit it is on.
        found = changes(dest, nested, ignored)
        if found:
            sys.exit(f"build: {dest} was changed ({len(found)} files, first: {found[0]}). Undo that, or use another --work folder.")
    if head != commit:
        git(dest, "fetch", "-q", "--depth", "1", url, commit, check=True)
        git(dest, "checkout", "-q", commit, check=True)
        if git(dest, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip() != commit or changes(dest, nested, ignored):
            sys.exit(f"build: {dest} is not exactly {commit} after the download")
    print("ok", dest.name, commit[:12], flush=True)


def fetch_host(host):
    rows = [line.split() for line in (GAME / "host.lock").read_text(encoding="utf-8").splitlines()
            if line.strip() and not line.startswith("#")]
    for name, url, commit in rows:
        nested = [n for n, _, _ in rows if n != "."] if name == "." else ()
        fetch(url, commit, host / name, nested)


def patch_order(folder):
    # The callee-guards patch is made against a tree with every other patch applied, so it goes last.
    return sorted(folder.glob("*.patch"), key=lambda p: (p.name.endswith("-callee-guards.patch"), p.name))


def client_files():
    """Our online code -> its place in the port's tree. client/ is the only copy; tests stay out of the game."""
    files = {}
    for path in sorted((ROOT / "client").glob("sloppi_*")):
        files[path] = "port/netplay/" + path.name
    for path in sorted((ROOT / "client/port").rglob("*")):
        rel = path.relative_to(ROOT / "client").as_posix()
        if path.suffix in (".cpp", ".h", ".hpp") and not path.name.startswith("test_"):
            files[path] = rel
    for path in sorted((GAME / "port").glob("srd_*")):
        files[path] = "port/" + path.name
    for path in (ROOT / "brand").glob("icon-sloppi64.*"):
        files[path] = "assets/" + path.name
    return files


def prepare(host, tree):
    """Make the patched tree next to the old one, then move over only what changed, so a rebuild is quick."""
    new = tree.with_name("tree-new")
    if new.exists():
        shutil.rmtree(new, onerror=writable)
    shutil.copytree(host, new, ignore=lambda d, names: [n for n in names if n == ".git"])
    for folder in sorted(p for p in (GAME / "patches").iterdir() if p.is_dir()):
        at = new if folder.name == "battleship-remix" else new / folder.name
        for patch in patch_order(folder):
            # GIT_CEILING_DIRECTORIES: treat the tree as plain files, even though it is inside this repository.
            env = dict(os.environ, GIT_CEILING_DIRECTORIES=str(at.parent))
            if git(at, "apply", "--whitespace=nowarn", patch, env=env).returncode:
                sys.exit(f"build: {folder.name}/{patch.name} does not apply")
    for source, rel in client_files().items():
        (new / rel).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, new / rel)
    print("emptied", romdata.apply(new), "tables of the original game", flush=True)
    if not tree.exists():
        new.rename(tree)
        return
    fresh = {p.relative_to(new) for p in new.rglob("*") if p.is_file()}
    for old in [p for p in tree.rglob("*") if p.is_file() and p.relative_to(tree) not in fresh]:
        if "__pycache__" not in old.parts:
            os.chmod(old, stat.S_IWRITE)
            old.unlink()
    for rel in fresh:
        a, b = new / rel, tree / rel
        if not b.exists() or a.read_bytes() != b.read_bytes():
            b.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy(a, b)
    shutil.rmtree(new, onerror=writable)


def visual_studio_env(vcvars):
    """The environment of a Visual Studio x64 command prompt."""
    if os.environ.get("VSCMD_ARG_TGT_ARCH") == "x64":
        return dict(os.environ)
    if not vcvars:
        vswhere = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / VSWHERE
        found = subprocess.run([str(vswhere), "-latest", "-products", "*", "-property", "installationPath"],
                               capture_output=True, text=True).stdout.strip() if vswhere.exists() else ""
        if not found:
            sys.exit("build: Visual Studio Build Tools (C++ workload) not found; see docs/building.md")
        vcvars = Path(found) / "VC/Auxiliary/Build/vcvars64.bat"
    out = subprocess.run(f'cmd /d /s /c ""{vcvars}" >nul && set"', capture_output=True, text=True, check=True).stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line and not line.startswith("="))


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def vcpkg_program(vcpkg):
    """Put Microsoft's vcpkg.exe in place. It runs only after its SHA-256, its signature and its version are right, in that order."""
    exe, new = vcpkg / "vcpkg.exe", vcpkg / "vcpkg.exe.new"
    tag = re.search(r"^VCPKG_TOOL_RELEASE_TAG=(\S+)", (vcpkg / "scripts/vcpkg-tool-metadata.txt").read_text(encoding="utf-8"), re.M)[1]
    if f"/{tag}/" not in VCPKG_PROGRAM:
        sys.exit(f"build: VCPKG_PROGRAM in game/build.py is not the version this vcpkg commit names ({tag})")
    if exe.exists():
        if sha256(exe) != VCPKG_PROGRAM_SHA256:
            sys.exit(f"build: {exe} was changed. Delete it, or use another --work folder.")
    else:
        with urllib.request.urlopen(VCPKG_PROGRAM, timeout=120) as answer:
            new.write_bytes(answer.read())
        if sha256(new) != VCPKG_PROGRAM_SHA256:
            new.unlink()
            sys.exit("build: the vcpkg program that was downloaded is not the expected one; it was not run")
        new.replace(exe)
    # PSModulePath: a newer PowerShell's modules would hide the command from Windows PowerShell.
    env = {k: v for k, v in os.environ.items() if k.upper() != "PSMODULEPATH"} | {"FILE_TO_CHECK": str(exe)}
    signer = subprocess.run(["powershell", "-NoProfile", "-Command", "$s = Get-AuthenticodeSignature -LiteralPath $env:FILE_TO_CHECK; "
                             "$s.Status.ToString() + '|' + $s.SignerCertificate.Subject"], env=env, capture_output=True, text=True).stdout
    if not re.match(r"Valid\|.*O=Microsoft Corporation,", signer):
        sys.exit("build: the vcpkg program is not signed by Microsoft; it was not run")
    (vcpkg / "vcpkg.disable-metrics").touch()  # no usage data, whoever calls it
    version = subprocess.run([str(exe), "version", "--disable-metrics"], capture_output=True, text=True).stdout
    if f"version {tag}-" not in version:
        sys.exit("build: the vcpkg program is not the version this vcpkg commit names")


def libraries(vcpkg, env, own):
    if own:
        print(f"NOTE: using your vcpkg in {vcpkg} as it is. Don't publish this build.")
    else:
        # Its own .gitignore covers what it builds and downloads; its scripts and ports must be the commit's.
        fetch(VCPKG_URL, VCPKG_COMMIT, vcpkg, ignored=False)
        vcpkg_program(vcpkg)
    # Each port in the vcpkg commit names its source by version and SHA-512.
    run(vcpkg / "vcpkg.exe", "install", "--triplet", "x64-windows", "--classic", "--clean-after-build", *VCPKG_PORTS,
        env=env, cwd=vcpkg)


def bracket(value):
    return f"[==[{value}]==]"


def is_update_key(text):
    """The public half of a signing key: a point on the curve P-256, x and y as 64 hex digits each. The game ignores any other."""
    if not isinstance(text, str) or not re.fullmatch(r"[0-9a-f]{128}", text):
        return False
    x, y = int(text[:64], 16), int(text[64:], 16)
    p = 2**256 - 2**224 + 2**192 + 2**96 - 1
    b = 0x5AC635D8AA3A93E7B3EBBD55769886BC651D06B0CC53B0F63BCE3C3E27D2604B
    return x < p and y < p and (y * y - (x * x * x - 3 * x + b)) % p == 0


def version_options(release):
    """What this build tells the update check: its number and name, and the keys an update may be signed with, from version.json.

    A build that is not a release has number 0 and never looks for updates.
    """
    number, name, keys = 0, "dev", []
    if release:
        version = json.loads((GAME / "version.json").read_text(encoding="utf-8"))
        number, name, keys = version["release"], version["version"], version["update_keys"]
        if type(number) is not int or not 0 < number <= 1_000_000:
            sys.exit("build: a release needs a whole number from 1 as `release` in game/version.json")
        if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]{0,23}", name):
            sys.exit("build: `version` in game/version.json must be 1 to 24 letters, digits, dots or dashes")
        if len(keys) != 2 or keys[0] == keys[1] or not all(map(is_update_key, keys)):
            sys.exit("build: a release needs exactly two different P-256 keys in `update_keys` in game/version.json, or it could never update itself")
        # Only the owner of the keys can tell whose they are: compare them, all of each, with the ones that were made.
        print("updates must be signed with one of these keys:", *(f"\n  {key}" for key in keys), flush=True)
    # Always all four: a folder that is used again remembers the last ones. The test switch is for our own tests of the updater.
    return [f"-DSLOPPI_RELEASE={number}", f"-DSLOPPI_VERSION={name}", f"-DSLOPPI_UPDATE_KEYS={','.join(keys)}", "-DSLOPPI_UPDATE_TEST=OFF"]


def configure(tree, out, vcpkg, env, version):
    twins, replaces = [], []
    with (GAME / "twins.csv").open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            twins.append((GAME / "pc/twins" / (row["twin"] + ".c")).as_posix())
            replaces += row["replaces"].split()
    twins.append((GAME / "pc/bind/homes.c").as_posix())
    out.mkdir(parents=True, exist_ok=True)
    (out / "twins.cmake").write_text(TWIN_CMAKE, encoding="utf-8")
    (out / "selection.cmake").write_text(
        f'set(SRD_TWINS {bracket(";".join(twins))} CACHE STRING "" FORCE)\n'
        f'set(SRD_OVERRIDES {bracket(";".join(replaces))} CACHE STRING "" FORCE)\n', encoding="utf-8")
    run("cmake", "-S", tree.as_posix(), "-B", out.as_posix(), "-G", "Ninja",
        "-C", (out / "selection.cmake").as_posix(),
        "-DCMAKE_C_COMPILER=clang-cl", "-DCMAKE_CXX_COMPILER=clang-cl", "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
        "-DCMAKE_C_COMPILER_TARGET=x86_64-pc-windows-msvc", "-DCMAKE_CXX_COMPILER_TARGET=x86_64-pc-windows-msvc",
        "-DSSB64_VERSION=remix", "-DDISABLE_SCRIPTING=ON", "-DSRD_NO_NET=ON", "-DLUS_GCADAPTER=OFF",
        "-DSRD_ROOT=" + GAME.as_posix(),
        "-DSRD_TWIN_UBSAN=ON", "-DCMAKE_PROJECT_INCLUDE=" + (out / "twins.cmake").as_posix(),
        "-DSRD_NETPLAY=ON", "-DSRD_RMGK_CORE=ON", *version, "-DUSE_AUTO_VCPKG=OFF", "-DVCPKG_MANIFEST_MODE=OFF",
        "-DVCPKG_TARGET_TRIPLET=x64-windows",
        # Nothing that other projects on this PC have registered with CMake.
        "-DCMAKE_FIND_USE_PACKAGE_REGISTRY=OFF", "-DCMAKE_FIND_USE_SYSTEM_PACKAGE_REGISTRY=OFF",
        "-DCMAKE_TOOLCHAIN_FILE=" + (vcpkg / "scripts/buildsystems/vcpkg.cmake").as_posix(), env=env)


def neutral_paths(env, work):
    """Keep this PC's folder names out of the programs we build, as far as the compiler allows.

    Clang's sanitizer messages keep the full path of our C files whatever we pass, so build a copy you mean to publish in a
    folder whose path says nothing about you, such as sloppi64 at the top of a drive. check_package() warns when that was forgotten.
    """
    maps = [(work, "build"), (ROOT, "sloppi64")]
    flags = " ".join(f"/clang:-ffile-prefix-map={form}={name}" for path, name in maps
                     for form in (path.as_posix(), str(path)))
    env = dict(env)
    for key in ("CFLAGS", "CXXFLAGS"):
        env[key] = (env.get(key, "") + " " + flags).strip()
    env["LDFLAGS"] = (env.get("LDFLAGS", "") + " /PDBALTPATH:%_PDB%").strip()
    return env


# What a player needs, from the build folder. No ROM and nothing made from one: the game makes that on first start.
SHIP = ["Sloppi64.exe", "torch.exe", "f3d.o2r", "gamecontrollerdb.txt", "config.yml", "yamls"]


# Which licence covers each file we ship. A new file has to be added here, with its licence below.
SHIPPED = {
    "Sloppi64.exe": "everything not named otherwise", "torch.exe": "Torch and the names that start with Torch-",
    "yamls": "BattleShip-Remix", "config.yml": "BattleShip-Remix", "f3d.o2r": "shaders",
    "gamecontrollerdb.txt": "SDL_GameControllerDB", "SDL2.dll": "SDL2", "glew32.dll": "GLEW", "fmt.dll": "fmt",
    "spdlog.dll": "spdlog", "tinyxml2.dll": "tinyxml2", "zip.dll": "libzip", "libz.dll": "zlib", "bz2.dll": "bzip2",
    "msvcp140.dll": "Microsoft-Visual-C++-runtime", "msvcp140_atomic_wait.dll": "Microsoft-Visual-C++-runtime",
    "vcruntime140.dll": "Microsoft-Visual-C++-runtime", "vcruntime140_1.dll": "Microsoft-Visual-C++-runtime",
}
# The sources CMake downloads (the folders in _deps), and the commit the port names for each. A new one, or another commit, stops the
# packaging until it is added here and its licence below.
DEPENDENCIES = {
    "gekkonet": "14cbd83db794049fab0ab7940d83345298117b7d", "glslang": "8a85691a0740d390761a1008b4696f57facd02c4",
    "hidapi": "d3013f0af3f4029d82872c1a9487ea461a56dee4", "imgui": "4806a1924ff6181180bf5e4b8b79ab4394118875",
    "prism": "1de054450e7b3c5f777d2e3dfcb228ad120c329d", "spirv_cross": "ebe2aa0cd80f5eb5cd8a605da604cacf72205f3b",
    "threadpool": "097aa718f25d44315cadb80b407144ad455ee4f9", "stb": "",  # one file, below
}
TORCH_DEPENDENCIES = {
    "libgfxd": "96fd3b849f38b3a7c7b7f3ff03c5921d328e6cdf", "spdlog": "79524ddd08a4ec981b7fea76afd08ee05f83755d",
    "tinyxml2": "321ea883b7190d4e85cae5512a12e5eaa8f8731f", "yaml-cpp": "2f86d13775d119edbb69af52e5f566fd65c6953b",
}
# The files libultraship itself patches in Dear ImGui, and the SHA-256 each has then.
PATCHED = {"imgui": {
    "backends/imgui_impl_metal.mm": "81adfba1d8e313642ab4866241e144dcfcff53e738b8962d0f3ccda8d2b9bd3f",
    "backends/imgui_impl_sdl2.cpp": "bf9204d94f99c7062a1647f7825d465bfb6295e54497a252f49530bd996bd991",
    "docs/CHANGELOG.txt": "ad94c9e49589d0f360140552c1180ef79e117fa7d5125315040e5fdfe1b32d21",
    "imconfig.h": "f8def8cc3e96c9dcc966fbebdc05eacb334690a0604edfdf6bb09d13a4a12ef5",
}}
STB_SHA256 = "c54b15a689e6a1f32c75e2ec23afa442e3e0e37e894b73c1974d08679b20dd5c"


def dependency_folders(work):
    return (work / "out/_deps", DEPENDENCIES), (work / "out/TorchExternal/src/TorchExternal-build/_deps", TORCH_DEPENDENCIES)


def check_dependency(repo, commit, patched=None):
    """What differs between this checkout and exactly this commit with exactly these patched files, or nothing."""
    patched = patched or {}
    head = git(repo, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip()
    if head != commit:
        return f"on {head[:12] or 'no commit'}, not {commit[:12]}"
    wrong = [n for n in changes(repo) if not (repo / n).is_file() or sha256(repo / n) != patched.get(n)]
    return f"changed: {', '.join(wrong[:3])}" if wrong else ""


def check_sources(work):
    """After the build: every source it used is still what the pins say. Something may have changed one while the build ran."""
    fetch_host(work / "host")
    for folder, known in dependency_folders(work):
        found = {p.name.removesuffix("-src") for p in folder.iterdir() if p.is_dir() and not re.search(r"-(build|subbuild)$", p.name)}
        if found != set(known):
            sys.exit(f"build: the libraries in {folder} changed ({sorted(found ^ set(known))}): update them in game/build.py")
        for name, commit in known.items():
            if name == "stb":
                wrong = "" if sha256(folder / "stb/stb_image.h") == STB_SHA256 else "changed: stb_image.h"
            else:
                wrong = check_dependency(folder / f"{name}-src", commit, PATCHED.get(name))
            if wrong:
                sys.exit(f"build: the source of {name} is not the expected one ({wrong})")
    print("ok", len(DEPENDENCIES) + len(TORCH_DEPENDENCIES), "libraries", flush=True)


def notices(work, vcpkg, dest):
    """Every licence that travels with the program. A text that is missing, or is not what it should be, stops the packaging."""
    dest.mkdir()
    host = work / "host"
    deps, torch = (folder for folder, _ in dependency_folders(work))
    share, rmgk = vcpkg / "installed/x64-windows/share", ROOT / "client/rmgk"

    # name: (file, words it must have, and for a notice inside a source file where it starts and ends)
    texts = {
        "BattleShip-Remix": (host / "LICENSE", "JRickey and contributors"),
        "libultraship": (host / "libultraship/LICENSE", "MIT License"),
        "libultraship-fast3d": (host / "libultraship/src/fast/LICENSE.txt", "Emill, MaikelChan"),
        "libultraship-StrHash64": (host / "libultraship/src/ship/utils/StrHash64.cpp", "Dominik Reichl", "/*", "#include"),
        "libultraship-stb_image_write": (host / "libultraship/src/fast/backends/stb_image_write.h", "Sean Barrett",
                                         "This software is available under 2 licenses", "*/"),
        "stb_image": (deps / "stb/stb_image.h", "Sean Barrett", "This software is available under 2 licenses", "*/"),
        "Dear-ImGui": (deps / "imgui-src/LICENSE.txt", "Omar Cornut"),
        "glslang": (deps / "glslang-src/LICENSE.txt", "3Dlabs"),
        "SPIRV-Cross": (deps / "spirv_cross-src/LICENSE", "Apache License"),
        "hidapi": (deps / "hidapi-src/LICENSE-bsd.txt", "Alan Ott"),
        "Prism": (deps / "prism-src/LICENSE", "MIT License"),
        "thread-pool": (deps / "threadpool-src/LICENSE.txt", "Barak Shoshany"),
        "GekkoNet": (deps / "gekkonet-src/LICENSE", "Redistribution"),
        "GekkoNet-zpp": (deps / "gekkonet-src/GekkoLib/thirdparty/zpp/LICENSE", "Eyal Z"),
        "RMG-K": (rmgk / "LICENSE", "GNU GENERAL PUBLIC LICENSE"),
        "RMG-K-GekkoNet": (rmgk / "GekkoNet-main/LICENSE", "Redistribution"),
        "RMG-K-zpp": (rmgk / "GekkoNet-main/GekkoLib/thirdparty/zpp/LICENSE", "Eyal Z"),
        "Torch": (host / "torch/LICENSE", "MIT License"),
        "Torch-CLI11": (host / "torch/lib/CLI11.hpp", "University of Cincinnati", "// CLI11", "// Standard combined includes"),
        "Torch-TinySHA1": (host / "torch/lib/TinySHA1.hpp", "SAURAV MOHAPATRA", "/*", "*/"),
        "Torch-miniz-cpp": (host / "torch/lib/miniz/zip_file.hpp", "Thomas Fussell", "// Copyright", "/* miniz.c"),
        "Torch-miniz": (host / "torch/lib/miniz/zip_file.hpp", "public domain", "This is free and unencumbered software", "*/"),
        "Torch-StrHash64": (host / "torch/lib/strhash64/StrHash64.cpp", "Dominik Reichl", "/*", "#include"),
        "Torch-stb_image": (host / "torch/lib/n64graphics/stb_image.h", "Sean Barrett", "This software is available under 2 licenses", "*/"),
        "Torch-libgfxd": (torch / "libgfxd-src/LICENSE", "Permission is hereby granted"),
        "Torch-spdlog": (torch / "spdlog-src/LICENSE", "Gabi Melman"),
        "Torch-fmt": (torch / "spdlog-src/include/spdlog/fmt/bundled/fmt.license.rst", "Victor Zverovich"),
        "Torch-stb_image_write": (host / "torch/lib/n64graphics/stb_image_write.h", "Sean Barrett",
                                  "This software is available under 2 licenses", "*/"),
        "Torch-tinyxml2": (torch / "tinyxml2-src/LICENSE.txt", "warranty"),
        "Torch-yaml-cpp": (torch / "yaml-cpp-src/LICENSE", "Jesse Beder"),
        "SDL2": (share / "sdl2/copyright", "Sam Lantinga"),
        "GLEW": (share / "glew/copyright", "Milan Ikits"),
        "fmt": (share / "fmt/copyright", "Victor Zverovich"),
        "spdlog": (share / "spdlog/copyright", "Gabi Melman"),
        "tinyxml2": (share / "tinyxml2/copyright", "warranty"),
        "libzip": (share / "libzip/copyright", "Dieter Baron"),
        "zlib": (share / "zlib/copyright", "Jean-loup Gailly"),
        "bzip2": (share / "bzip2/copyright", "Julian"),
        "nlohmann-json": (share / "nlohmann-json/copyright", "Niels Lohmann"),
    }
    # Texts that the downloads above do not include. game/licenses says where each comes from.
    kept = {"asio": "Boost Software License", "CC0-1.0": "CC0 1.0 Universal", "Font-Awesome": "SIL OPEN FONT LICENSE",
            "IconFontCppHeaders": "Juliette Foucaut", "LLVM-compiler-rt": "Apache License", "Microsoft-Visual-C++-runtime": "Microsoft",
            "ProggyClean": "Tristan Grimmer", "SDL_GameControllerDB": "Sam Lantinga", "shaders": "f3d.o2r"}
    texts |= {name: (GAME / "licenses" / f"{name}.txt", words) for name, words in kept.items()}
    for name, (path, words, *part) in texts.items():
        if not path.is_file():
            sys.exit(f"build: licence missing: {name} ({path})")
        text = path.read_bytes().decode("utf-8-sig", "replace").replace("\r\n", "\n")
        if part:
            start = text.find(part[0])
            end = text.find(part[1], start + len(part[0])) if start >= 0 else -1
            text = text[start:end + (2 if part[1] == "*/" else 0)].strip() + "\n" if end >= 0 else ""
        if words not in text:
            sys.exit(f"build: this does not look like the licence of {name}: {path}")
        (dest / f"{name}.txt").write_text(text, encoding="utf-8", newline="\n")
    shutil.copyfile(ROOT / "THIRD_PARTY_NOTICES.md", dest / "THIRD_PARTY_NOTICES.md")


def check_package(dest):
    known = set(SHIPPED) | {"LICENSE.txt", "HOW-TO-PLAY.txt", "licenses"}
    names = {p.name for p in dest.iterdir()}
    if names != known:
        sys.exit(f"build: files that are not expected in the package, or are missing: {sorted(names ^ known)}")
    for name in set(SHIPPED.values()):
        if " " not in name and not (dest / "licenses" / f"{name}.txt").is_file():
            sys.exit(f"build: no licence in the package for {name}")
    home = Path.home().name.encode()
    for path in dest.rglob("*"):
        if path.suffix in (".exe", ".dll") and re.search(rb"[\\/]Users[\\/]+" + re.escape(home) + rb"[\\/]", path.read_bytes(), re.I):
            print(f"WARNING: {path.name} contains the path of your user folder. Build in a neutral folder before sharing it.")


def package(work, out, vcpkg, env, name):
    dest = work / name
    if dest.exists():
        shutil.rmtree(dest, onerror=writable)
    dest.mkdir()
    for item in SHIP + sorted(p.name for p in out.glob("*.dll")):
        (shutil.copytree if (out / item).is_dir() else shutil.copyfile)(out / item, dest / item)
    redist = next(Path(env["VCToolsRedistDir"]).glob("x64/Microsoft.VC*.CRT"))
    for dll in ("msvcp140.dll", "msvcp140_atomic_wait.dll", "vcruntime140.dll", "vcruntime140_1.dll"):
        shutil.copyfile(redist / dll, dest / dll)
    shutil.copyfile(ROOT / "LICENSE", dest / "LICENSE.txt")
    shutil.copyfile(ROOT / "docs/how-to-play.md", dest / "HOW-TO-PLAY.txt")
    notices(work, vcpkg, dest / "licenses")
    check_package(dest)
    print("package:", dest)


# What a release build takes from the environment of whoever runs it: where Windows, the tools and the temporary folder are.
RELEASE_ENVIRONMENT = {
    "ALLUSERSPROFILE", "APPDATA", "COMMONPROGRAMFILES", "COMMONPROGRAMFILES(X86)", "COMMONPROGRAMW6432", "COMPUTERNAME", "COMSPEC",
    "HOME", "HOMEDRIVE", "HOMEPATH", "HTTPS_PROXY", "HTTP_PROXY", "LANG", "LOCALAPPDATA", "NO_PROXY", "NUMBER_OF_PROCESSORS", "OS", "PATH",
    "PATHEXT", "PROCESSOR_ARCHITECTURE", "PROCESSOR_IDENTIFIER", "PROCESSOR_LEVEL", "PROCESSOR_REVISION", "PROGRAMDATA", "PROGRAMFILES",
    "PROGRAMFILES(X86)", "PROGRAMW6432", "PUBLIC", "SYSTEMDRIVE", "SYSTEMROOT", "TEMP", "TMP", "USERDOMAIN", "USERNAME", "USERPROFILE", "WINDIR",
}


def checkout_changes(work):
    """What is not exactly the commit's in this repository. The build folder may be inside it."""
    inside = work.relative_to(ROOT).as_posix() + "/" if work.is_relative_to(ROOT) else None
    return [n for n in changes(ROOT) if not (inside and n.startswith(inside))]


def check_release(work, args):
    """What goes into a published build must come from the commit alone. The PC and its tools are trusted: see docs/building.md."""
    if args.vcpkg:
        sys.exit("build: --release needs its own vcpkg, not --vcpkg")
    if work.exists() and any(work.iterdir()):
        sys.exit(f"build: --release needs a new folder, and {work} has files in it")
    if git(ROOT, "rev-parse", "-q", "--verify", "HEAD", capture_output=True).returncode or checkout_changes(work):
        sys.exit("build: --release needs a clean checkout of a commit: something here was changed or added")
    # Compiler, linker, CMake, vcpkg and package settings of this PC stay out: CL, LINK, CFLAGS, CMAKE_*, <package>_ROOT and the like.
    for name in [n for n in os.environ if n.upper() not in RELEASE_ENVIRONMENT]:
        del os.environ[name]
    os.environ["VCPKG_BINARY_SOURCES"] = "clear"  # build every library here instead of taking it from this user's cache


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--work", type=Path, default=ROOT / "build/game", help="build folder (default: build/game)")
    ap.add_argument("--vcpkg", type=Path, help="an existing vcpkg checkout to use")
    ap.add_argument("--vcvars", type=Path, help="path of vcvars64.bat, if Visual Studio is not found")
    ap.add_argument("--jobs", type=int, help="compile jobs at once (default: all cores)")
    ap.add_argument("--package", metavar="NAME", help="also make a folder to play from or zip")
    ap.add_argument("--release", action="store_true", help="a build to publish: refuses reused folders, local changes and overrides")
    ap.add_argument("--prepare-only", action="store_true", help="stop after fetching and patching")
    args = ap.parse_args()
    if sys.version_info < (3, 10):
        sys.exit("build: needs Python 3.10 or newer")
    work = args.work.resolve()
    version = version_options(args.release)
    if args.release:
        check_release(work, args)
    host, tree, out = work / "host", work / "tree", work / "out"
    fetch_host(host)
    prepare(host, tree)
    print("ready", tree, flush=True)
    if args.prepare_only:
        return
    if sys.platform != "win32":
        sys.exit("build: the game builds on Windows only")
    env = visual_studio_env(args.vcvars)
    for tool in ("cmake", "ninja", "clang-cl"):
        if not shutil.which(tool, path=env.get("PATH", env.get("Path"))):
            sys.exit(f"build: {tool} is not on PATH; see docs/building.md")
    vcpkg = (args.vcpkg or work / "vcpkg").resolve()
    # The port's own CMake calls vcpkg too: point it at the same checkout and settings.
    env.update(VCPKG_ROOT=str(vcpkg), VCPKG_OVERLAY_TRIPLETS=str(GAME / "triplets"), VCPKG_DISABLE_METRICS="1")
    libraries(vcpkg, env, own=bool(args.vcpkg))
    env = neutral_paths(env, work)
    # CMake downloads with git too. Its files must be the commit's, whatever line endings this PC prefers.
    env.update(GIT_CONFIG_COUNT="2", GIT_CONFIG_KEY_0="core.autocrlf", GIT_CONFIG_VALUE_0="false",
               GIT_CONFIG_KEY_1="core.eol", GIT_CONFIG_VALUE_1="lf")
    configure(tree, out, vcpkg, env, version)
    run("cmake", "--build", out.as_posix(), "--parallel", *([args.jobs] if args.jobs else []), env=env)
    print("built", out / "Sloppi64.exe")
    if args.package:
        check_sources(work)
        if not args.vcpkg:
            fetch(VCPKG_URL, VCPKG_COMMIT, vcpkg, ignored=False)
            vcpkg_program(vcpkg)
        package(work, out, vcpkg, env, args.package)
    if args.release:
        found = checkout_changes(work)
        if found:
            sys.exit(f"build: the checkout changed while it was being built ({found[0]}); this is not a release")
        head = git(ROOT, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip()
        print("release build of commit", head)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as err:
        sys.exit(f"build: step failed ({err.returncode}): {str(err.cmd)[:200]}")
