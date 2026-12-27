#!/usr/bin/env python3
"""Build Sloppi64 from this repository, on Windows or Linux. Needs no ROM.

    python game/build.py                    # fetch, patch and build into build/game
    python game/build.py --package NAME     # also make build/game/NAME, a folder to play from or zip
    python game/build.py --work ../s64      # build somewhere else (a short path without spaces is best)
    python game/build.py --release --package NAME    # a build to publish: new folder, clean commit, nothing reused
    python game/build.py --package NAME --viewer DIR # with the replay page. DIR is Emscripten's emsdk folder
    python game/build.py --package NAME --viewer-from ZIP # on Linux: to play with that finished Windows package (docs/building.md)

Steps:
 1. fetch the four upstream projects in host.lock at exactly those commits (build/game/host);
 2. copy them to build/game/tree, apply game/patches, add our online code from client/, and empty the original game's data tables
    (romdata.py: the game reads those from the player's ROM);
 3. build the libraries with vcpkg, at the commit below (build/game/vcpkg; --vcpkg uses your own checkout instead);
 4. configure and compile (build/game/out);
 5. with --viewer, compile the same source once more for the browser (build/game/viewer).
On Linux step 3 is different: the libraries come from the system's development packages (docs/building.md), except libcurl and OpenSSL,
which are built from their pinned sources (build/game/netlibs).
A later run repeats steps 2 to 4 and rebuilds only what changed. docs/building.md lists the tools you need.

Every download is fixed: git commits for the projects, vcpkg and the libraries CMake fetches; hashes for the rest. Before reusing a
folder this script compares each file with its commit, and stops if one differs. It never resets a folder with changes in it.
"""
import argparse
import csv
import gzip
import hashlib
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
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


LINUX = sys.platform.startswith("linux")
# There the compiler takes the port's options as they are. Only the folder of the twins' own headers has to come first.
LINUX_TWIN_CMAKE = """\
function(srd_twin_options)
    foreach(source IN LISTS SRD_TWINS)
        get_source_file_property(opts "${source}" COMPILE_OPTIONS)
        list(PREPEND opts "-I${SRD_ROOT}/pc/twins")
        set_property(SOURCE "${source}" PROPERTY COMPILE_OPTIONS "${opts}")
    endforeach()
endfunction()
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


def online_libraries(prefix, downloads, jobs=None):
    """Linux: build LINUX_SOURCES as static libraries into this folder. A folder that this version of the recipe finished is used again."""
    recipe = json.dumps([LINUX_SOURCES, OPENSSL_OPTIONS, OPENSSL_HOME, CURL_OPTIONS])
    done = prefix / "recipe.json"
    if done.is_file() and done.read_text(encoding="utf-8") == recipe:
        return
    if prefix.exists():
        shutil.rmtree(prefix)
    downloads.mkdir(parents=True, exist_ok=True)
    source = prefix / "source"
    for name, (url, expected) in LINUX_SOURCES.items():
        archive = downloads / url.rsplit("/", 1)[1]
        if not archive.is_file():
            with urllib.request.urlopen(url, timeout=120) as answer:
                archive.write_bytes(answer.read())
        if sha256(archive) != expected:
            sys.exit(f"build: {archive} is not the expected file; it was not used. Delete it to download it again.")
        (source / name).mkdir(parents=True)
        run("tar", "-xf", archive, "-C", source / name, "--strip-components=1")
    # Not the settings of the game's build: OpenSSL keeps the compiler's options as a text in the library.
    env = {k: v for k, v in os.environ.items() if k not in ("CPATH", "LIBRARY_PATH", "CPPFLAGS", "CXXFLAGS", "LDFLAGS", "PKG_CONFIG_PATH")}
    env |= {"CC": "clang", "CFLAGS": "-O2 -fPIC"}
    make = ["make", f"-j{jobs or os.cpu_count()}"]
    with (prefix / "build.log").open("w", encoding="utf-8") as log:
        def step(name, *cmd):
            log.write(f"== {name}: {' '.join(map(str, cmd))}\n")
            log.flush()
            if subprocess.run([str(c) for c in cmd], cwd=source / name, env=env, stdout=log, stderr=log).returncode:
                sys.exit(f"build: {name} was not built; see {log.name}")
        print("building OpenSSL and libcurl", flush=True)
        step("openssl", "./Configure", "linux-x86_64", f"--prefix={OPENSSL_HOME}", "--libdir=lib", "--openssldir=/etc/ssl", *OPENSSL_OPTIONS)
        step("openssl", *make, "build_libs")
        step("openssl", "make", "install_dev", f"DESTDIR={prefix / 'made'}")
        for part in ("include", "lib"):
            (prefix / "made" / OPENSSL_HOME.strip("/") / part).rename(prefix / part)
        for note in (prefix / "lib/pkgconfig").glob("*.pc"):  # where the files really are, for the builds below
            note.write_text(note.read_text(encoding="utf-8").replace(OPENSSL_HOME, str(prefix)), encoding="utf-8")
        step("curl", "./configure", f"--prefix={prefix}", f"--with-openssl={prefix}", *CURL_OPTIONS)
        step("curl", *make, "-C", "lib")
        for part in (["-C", "lib", "install"], ["-C", "include", "install"], ["install-pkgconfigDATA"]):
            step("curl", "make", *part)
    (prefix / "licenses").mkdir()
    shutil.copyfile(source / "openssl/LICENSE.txt", prefix / "licenses/OpenSSL.txt")
    shutil.copyfile(source / "curl/COPYING", prefix / "licenses/curl.txt")
    shutil.rmtree(source)
    done.write_text(recipe, encoding="utf-8")


def configure(tree, out, vcpkg, env, version):
    twins, replaces = [], []
    with (GAME / "twins.csv").open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            twins.append((GAME / "pc/twins" / (row["twin"] + ".c")).as_posix())
            replaces += row["replaces"].split()
    twins.append((GAME / "pc/bind/homes.c").as_posix())
    out.mkdir(parents=True, exist_ok=True)
    (out / "twins.cmake").write_text(LINUX_TWIN_CMAKE if LINUX else TWIN_CMAKE, encoding="utf-8")
    (out / "selection.cmake").write_text(
        f'set(SRD_TWINS {bracket(";".join(twins))} CACHE STRING "" FORCE)\n'
        f'set(SRD_OVERRIDES {bracket(";".join(replaces))} CACHE STRING "" FORCE)\n', encoding="utf-8")
    if LINUX:
        # The package's own libraries are found beside the program (package()), also by each other, so an rpath and not a runpath.
        system = ["-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++", "-DCMAKE_SKIP_BUILD_RPATH=ON", "-DSLOPPI_CURL=ON",
                  "-DCMAKE_EXE_LINKER_FLAGS=-Wl,--disable-new-dtags -Wl,-rpath,'$ORIGIN/lib'"]
    else:
        system = ["-DCMAKE_C_COMPILER=clang-cl", "-DCMAKE_CXX_COMPILER=clang-cl",
                  "-DCMAKE_C_COMPILER_TARGET=x86_64-pc-windows-msvc", "-DCMAKE_CXX_COMPILER_TARGET=x86_64-pc-windows-msvc",
                  "-DVCPKG_TARGET_TRIPLET=x64-windows",
                  "-DCMAKE_TOOLCHAIN_FILE=" + (vcpkg / "scripts/buildsystems/vcpkg.cmake").as_posix()]
    run("cmake", "-S", tree.as_posix(), "-B", out.as_posix(), "-G", "Ninja",
        "-C", (out / "selection.cmake").as_posix(), *system, "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
        "-DSSB64_VERSION=remix", "-DDISABLE_SCRIPTING=ON", "-DSRD_NO_NET=ON", "-DLUS_GCADAPTER=OFF",
        "-DSRD_ROOT=" + GAME.as_posix(),
        "-DSRD_TWIN_UBSAN=ON", "-DCMAKE_PROJECT_INCLUDE=" + (out / "twins.cmake").as_posix(),
        "-DSRD_NETPLAY=ON", "-DSRD_RMGK_CORE=ON", *version, "-DUSE_AUTO_VCPKG=OFF", "-DVCPKG_MANIFEST_MODE=OFF",
        # Nothing that other projects on this PC have registered with CMake.
        "-DCMAKE_FIND_USE_PACKAGE_REGISTRY=OFF", "-DCMAKE_FIND_USE_SYSTEM_PACKAGE_REGISTRY=OFF", env=env)


def neutral_paths(env, work):
    """Keep this PC's folder names out of the programs we build, as far as the compiler allows.

    Clang's sanitizer messages keep the full path of our C files whatever we pass, so build a copy you mean to publish in a
    folder whose path says nothing about you, such as sloppi64 at the top of a drive. check_package() warns when that was forgotten.
    """
    maps = [(work, "build"), (ROOT, "sloppi64")]
    if LINUX:  # and the folders of libraries that are not installed in the system
        maps += [(Path(folder), "include") for folder in env.get("CPATH", "").split(":") if folder]
        env = dict(env)
        for key in ("CFLAGS", "CXXFLAGS"):
            env[key] = " ".join([env.get(key, ""), *(f"-ffile-prefix-map={path}={name}" for path, name in maps)]).strip()
        return env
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


# The same for the engine of the replay page (viewer/web/port.patch). A file that a patch or a build takes away has None.
VIEWER_DEPENDENCIES = {name: DEPENDENCIES[name] for name in ("gekkonet", "imgui", "prism", "threadpool", "stb")} | {
    "sdl2": "5d249570393f7a37e037abf22cd6012a4cc56a71", "zlib": "51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf",
    "nlohmann_json": "55f93686c01528224f448c19128836e7df245f72", "tinyxml2": "9148bdf719e997d1f474be6bcc7943881046dba1",
    "spdlog": "486b55554f11c9cccc913e11a87085b2a91f706f", "libzip": "6f8a0cdd24a0dc6cce9dac4a7679da784ab124ea",
}
VIEWER_PATCHED = PATCHED | {
    "prism": {"src/prism/processor.cpp": "38225e16e4ca71225517608039d0729634e0ec227615eec543ca71691e4c2edd"},
    # zlib's own CMakeLists.txt renames this one.
    "zlib": {"zconf.h": None, "zconf.h.included": "f5134250a67d57459234b63858f0d9d3ef8dcc48e9e1028d3f4fdcf6eae677ae"},
}


# The Linux package. Libraries that a plain Ubuntu desktop lacks travel in lib/, with the Debian package each comes from.
LINUX_SHIP = ["Sloppi64", "torch", "f3d.o2r", "gamecontrollerdb.txt", "config.yml", "yamls"]
LINUX_SHIPPED = {name.removesuffix(".exe"): licence for name, licence in SHIPPED.items() if not name.endswith(".dll")} | {"lib": "SDL2"}
# A release packs only the files in LINUX_FILES: these are Ubuntu 24.04's, by SHA-256. A newer Ubuntu package means looking at it and changing the number.
LINUX_LIBRARIES = {
    "libSDL2-2.0.so.0": ("SDL2", "libsdl2-2.0-0", "Sam Lantinga"), "libzip.so.4": ("libzip", "libzip4t64", "Dieter Baron"),
    "libtinyxml2.so.10": ("tinyxml2", "libtinyxml2-10", "Lee Thomason"), "libspdlog.so.1.12": ("spdlog", "libspdlog1.12", "Gabi Melman"),
    "libfmt.so.9": ("fmt", "libfmt9", "Victor Zverovich"), "libXss.so.1": ("libXss", "libxss1", "Permission"),
    "libbz2.so.1.0": ("bzip2", "libbz2-1.0", "Julian"),  # Fedora has it only under another name, and libzip asks for this one
    "libcrypto.so.3": ("OpenSSL-3.0", "libssl3t64", "The OpenSSL Project Authors"),  # also for libzip; the newest systems have only OpenSSL 4
}
LINUX_FILES = {
    "libSDL2-2.0.so.0": "2507acbbe40afe7d3e2e775dd8af00a1dba93579b9e837563032f3d751a9a45b",
    "libzip.so.4": "686612e6af220e2de954795ac7184695ebe3660541b13fa793cf5dc6ed352b5b",
    "libtinyxml2.so.10": "f9e01d87fb78af744a426af8c992e94abf8cd3810a256e117bcc94cd84d2be6d",
    "libspdlog.so.1.12": "62bb2fbc92edc05b35888e624882b78f5b38c0aca6a3df7ab7db32bb9c2629b6",
    "libfmt.so.9": "da008b908b32e428eaa1c09e36d6894c8f88362e254b503c7c2c6112b4ec9ed0",
    "libXss.so.1": "1e165bf4777952eb9bb34c93f12e4fbd5de082a7f88a3c39fcd05e87dd8ddb07",
    "libbz2.so.1.0": "cc08c9f50a8009ffd6391e0116a100369b11ca9238fa52392c019e6645b122a1",
    "libcrypto.so.3": "2785b623b3867b92d9c996b65b475a2e7ea048fd62155b80db5fbc1ead88b05e",
}
# The online service needs a libcurl with WebSocket, which Ubuntu 24.04's is built without. Both of these go into the program itself.
LINUX_SOURCES = {
    "openssl": ("https://github.com/openssl/openssl/releases/download/openssl-3.5.10/openssl-3.5.10.tar.gz",
                "809c73022dfbda5dc7c6c6908cb838d59cbbace61c02f4e6b5cbf0b3c456ca03"),
    "curl": ("https://curl.se/download/curl-8.24.0.tar.xz", "fc2186817a3966cc99567da5d7284bcd5ed0538d654a634f666ebeeeebe4b174"),
}
# No code from outside the program: no modules or engines, and no openssl.cnf that could ask for one.
OPENSSL_OPTIONS = ["no-shared", "no-tests", "no-docs", "no-apps", "no-module", "no-legacy", "no-dso", "no-engine", "no-autoload-config"]
# OpenSSL keeps the folder it was made for in the program. Only the system's administrator can write below /usr; nothing is put there.
OPENSSL_HOME = "/usr/lib/sloppi64"
# Web requests and WebSocket only. No fixed place for certificates: client/port/netplay/net_curl_common.h finds the system's list.
CURL_OPTIONS = ["--disable-shared", "--enable-static", "--enable-websockets", "--enable-threaded-resolver", "--disable-openssl-auto-load-config", *(f"--disable-{name}" for name in (
    "ftp file ldap ldaps rtsp dict telnet tftp pop3 imap smb smtp gopher mqtt ipfs docs manual").split()), *(f"--without-{name}" for name in (
        "ca-bundle ca-path zlib brotli zstd libpsl libidn2 nghttp2 librtmp libssh2").split())]
# Libraries that the desktop itself needs. Anything else that the programs ask for directly stops the packaging.
LINUX_SYSTEM = {
    "libOpenGL.so.0", "libudev.so.1", "libstdc++.so.6", "libm.so.6", "libresolv.so.2", "libgcc_s.so.1", "libc.so.6",
    "libz.so.1", "liblzma.so.5", "libzstd.so.1", "libasound.so.2", "libpulse.so.0", "libsamplerate.so.0", "libX11.so.6",
    "libXext.so.6", "libXcursor.so.1", "libXi.so.6", "libXfixes.so.3", "libXrandr.so.2", "libdrm.so.2", "libgbm.so.1",
    "libwayland-egl.so.1", "libwayland-client.so.0", "libwayland-cursor.so.0", "libxkbcommon.so.0", "libdecor-0.so.0",
    "ld-linux-x86-64.so.2",
}


def dependency_folders(work):
    return (work / "out/_deps", DEPENDENCIES), (work / "out/TorchExternal/src/TorchExternal-build/_deps", TORCH_DEPENDENCIES)


def check_dependency(repo, commit, patched=None):
    """What differs between this checkout and exactly this commit with exactly these patched files, or nothing."""
    patched = patched or {}
    head = git(repo, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip()
    if head != commit:
        return f"on {head[:12] or 'no commit'}, not {commit[:12]}"
    wrong = [n for n in changes(repo) if (sha256(repo / n) if (repo / n).is_file() else None) != patched.get(n, "")]
    return f"changed: {', '.join(wrong[:3])}" if wrong else ""


def check_sources(work, viewer=False):
    """After the build: every source it used is still what the pins say. Something may have changed one while the build ran."""
    fetch_host(work / "host")
    lists = [(folder, known, PATCHED) for folder, known in dependency_folders(work)]
    if viewer:
        lists.append((work / "viewer/out/_deps", VIEWER_DEPENDENCIES, VIEWER_PATCHED))
    for folder, known, patched in lists:
        found = {p.name.removesuffix("-src") for p in folder.iterdir() if p.is_dir() and not re.search(r"-(build|subbuild)$", p.name)}
        if found != set(known):
            sys.exit(f"build: the libraries in {folder} changed ({sorted(found ^ set(known))}): update them in game/build.py")
        for name, commit in known.items():
            if name == "stb":
                wrong = "" if sha256(folder / "stb/stb_image.h") == STB_SHA256 else "changed: stb_image.h"
            else:
                wrong = check_dependency(folder / f"{name}-src", commit, patched.get(name))
            if wrong:
                sys.exit(f"build: the source of {name} is not the expected one ({wrong})")
    print("ok", sum(len(known) for _, known, _ in lists), "libraries", flush=True)


def play_id(exe):
    """The id that this program writes into its replays: a checksum of when it was compiled (client/port/netplay/build_id.h)."""
    found = set(re.findall(rb"SLOPPI64_STAMP=([A-Z][a-z]{2} [ \d]\d \d{4} \d\d:\d\d:\d\d);", exe.read_bytes()))
    if len(found) != 1:
        sys.exit(f"build: {exe.name} does not say when it was compiled")
    value = 2166136261
    for byte in found.pop():
        value = (value ^ byte) * 16777619 & 0xFFFFFFFF
    return f"{value:08x}"


def viewer_files():
    """The files of the replay page, as the game gives them out: the list in viewer_server.cpp, without the player's own game files."""
    text = (ROOT / "client/port/netplay/viewer_server.cpp").read_text(encoding="utf-8")
    return [f"{folder}/{name}" for folder, name in re.findall(r'\{"(page|engine|wasm)", "([^"]+)", k\w+\}', text)]


def viewer(work, emsdk, jobs):
    """The engine that plays this very program's replays again: the same source, compiled for the browser, with the program's play id."""
    run(sys.executable, ROOT / "viewer/web/build.py", work / "tree", GAME, work / "viewer", "--emsdk", emsdk,
        "--play-id", play_id(work / "out/Sloppi64.exe"), *(["--jobs", jobs] if jobs else []))


def add_viewer(work, dest):
    for name in [*viewer_files(), "wasm/engine.json"]:
        folder, file = name.split("/")
        (dest / folder).mkdir(parents=True, exist_ok=True)
        shutil.copyfile((work / "viewer/engine" if folder == "wasm" else ROOT / "viewer" / folder) / file, dest / name)


VIEWER_LICENCES = ("spdlog", "zlib", "Emscripten", "musl", "libcxx", "libcxxabi", "compiler-rt")


def release_number(exe):
    """The number that the update check of this program compares (version_options), or None."""
    found = {int(n) for n in re.findall(rb"SLOPPI64_RELEASE=(\d+);", exe.read_bytes())}
    return found.pop() if len(found) == 1 else None


def release_page(package, number=None):
    """The replay page of a finished Windows package: its play id, its files and its licences, each under its name in a package.

    number: the release it has to be, for a release build."""
    try:
        with zipfile.ZipFile(package) as z:
            names = [n for n in z.namelist() if n.rsplit("/", 1)[-1] == "Sloppi64.exe"]
            if len(names) != 1:
                sys.exit(f"build: {package.name} is not a Windows package of the game")
            top = names[0].removesuffix("Sloppi64.exe")
            with tempfile.TemporaryDirectory() as tmp:
                exe = Path(tmp) / "Sloppi64.exe"
                exe.write_bytes(z.read(names[0]))
                played = play_id(exe)
                release = release_number(exe)
            wanted = {f"viewer/{n}" for n in (*viewer_files(), "wasm/engine.json")}
            found = {n.removeprefix(top) for n in z.namelist() if n.startswith(top + "viewer/") and not n.endswith("/")}
            if found != wanted:
                sys.exit(f"build: the replay page in {package.name} is not whole, or this source has another one: {sorted(found ^ wanted)}")
            files = {n: z.read(top + n) for n in (*sorted(wanted), *(f"licenses/Viewer-{x}.txt" for x in VIEWER_LICENCES))}
    except (OSError, KeyError, zipfile.BadZipFile) as err:
        sys.exit(f"build: {package} can't be read, or a licence is missing in it: {err}")
    try:
        said = json.loads(files["viewer/wasm/engine.json"])
        engine, sums = said["playId"], {f"viewer/wasm/sloppi64.{kind}": said["sha256"][kind] for kind in ("js", "wasm")}
    except (ValueError, KeyError, TypeError):
        sys.exit(f"build: the engine.json in {package.name} can't be read")
    if number is not None and release != number:
        sys.exit(f"build: {package.name} is release {release}, and game/version.json says {number}")
    print(f"Windows package: {package.name}, SHA-256 {sha256(package)}, release {release}, play id {played}", flush=True)
    if engine != played or any(hashlib.sha256(files[n]).hexdigest() != value for n, value in sums.items()):
        sys.exit(f"build: the replay page in {package.name} does not belong to the program beside it")
    return played, files


def add_release_page(page, exe, dest):
    """Only for a Linux program that took over the play id of the Windows release (client/port/netplay/build_id.h): the engine plays
    that program's replays and no other's."""
    played, files = page
    ours = {m.decode().lower() for m in re.findall(rb"SLOPPI64_PLAY_ID=0x([0-9a-fA-F]{8});", exe.read_bytes())}
    if ours != {played}:
        sys.exit(f"build: the replay page plays the replays of play id {played}, but this program has {', '.join(sorted(ours)) or 'one of its own'}")
    for name, data in files.items():
        (dest / name).parent.mkdir(parents=True, exist_ok=True)
        (dest / name).write_bytes(data)


def notices(work, vcpkg, dest, emsdk=None):
    """Every licence that travels with the program. A text that is missing, or is not what it should be, stops the packaging."""
    dest.mkdir()
    host = work / "host"
    deps, torch = (folder for folder, _ in dependency_folders(work))
    share, rmgk = None if LINUX else vcpkg / "installed/x64-windows/share", ROOT / "client/rmgk"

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
    }
    if emsdk:  # the replay page's engine. Its other libraries have the same texts as the game's
        own, system = work / "viewer/out/_deps", emsdk / "upstream/emscripten/system/lib"
        texts |= {
            "Viewer-spdlog": (own / "spdlog-src/LICENSE", "Gabi Melman"),
            "Viewer-zlib": (own / "zlib-src/LICENSE", "Jean-loup Gailly"),
            "Viewer-Emscripten": (emsdk / "upstream/emscripten/LICENSE", "Emscripten authors"),
            "Viewer-musl": (system / "libc/musl/COPYRIGHT", "Rich Felker"),
            "Viewer-libcxx": (system / "libcxx/LICENSE.TXT", "LLVM Exceptions"),
            "Viewer-libcxxabi": (system / "libcxxabi/LICENSE.TXT", "LLVM Exceptions"),
            "Viewer-compiler-rt": (system / "compiler-rt/LICENSE.TXT", "LLVM Exceptions"),
        }
    if LINUX:
        texts |= linux_licences(vcpkg)
        texts |= {"curl": (work / "netlibs/licenses/curl.txt", "Daniel Stenberg"),
                  "OpenSSL": (work / "netlibs/licenses/OpenSSL.txt", "Apache License")}
    else:
        texts |= {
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
    if LINUX:
        del kept["Microsoft-Visual-C++-runtime"]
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


def needed(path):
    """The libraries that a program or library asks for itself."""
    out = subprocess.run(["readelf", "-d", str(path)], check=True, capture_output=True, text=True).stdout
    return re.findall(r"\(NEEDED\).*\[(.+)\]", out)


def linux_libraries(programs, env):
    """name -> file of each library to pack. One that is neither packed nor known to be on a desktop stops the packaging."""
    found, todo = {}, list(programs)
    while todo:
        path = todo.pop()
        where = dict(re.findall(r"^\s*(\S+) => (/\S+)", subprocess.run(["ldd", str(path)], env=env, check=True, capture_output=True,
                                                                        text=True).stdout, re.M))
        for name in needed(path):
            if name in LINUX_LIBRARIES and name not in found:
                found[name] = Path(where[name]).resolve()
                todo.append(found[name])
            elif name not in LINUX_LIBRARIES and name not in LINUX_SYSTEM:
                sys.exit(f"build: {path.name} needs {name}: pack it, or add it to LINUX_SYSTEM if every desktop has it")
    if set(found) != set(LINUX_LIBRARIES):
        sys.exit(f"build: LINUX_LIBRARIES names files that nothing needs: {sorted(set(LINUX_LIBRARIES) - set(found))}")
    return found


def linux_licences(libraries):
    """The copyright file of each package a library comes from, beside it in the same tree: PREFIX/lib/... and PREFIX/share/doc/..."""
    prefixes = {name: next(p.parent for p in path.parents if p.name == "lib") for name, path in libraries.items()}
    texts = {licence: (prefixes[name] / "share/doc" / package_name / "copyright", words)
             for name, (licence, package_name, words) in LINUX_LIBRARIES.items()}
    json_texts = [prefix / "share/doc/nlohmann-json3-dev/copyright" for prefix in dict.fromkeys(prefixes.values())]  # headers only: from any of them
    texts["nlohmann-json"] = (next((p for p in json_texts if p.is_file()), json_texts[0]), "Niels Lohmann")
    return texts


# The newest glibc and libstdc++ of the systems that game/linux/README.txt names. A program that needs newer ones would not start there.
LINUX_NEEDS = {"GLIBC": (2, 38), "GLIBCXX": (3, 4, 32)}
LINUX_TEXTS = {
    True: "You can play with everybody who has the Windows version with the same name.",
    False: "This is somebody's own build: it can only play online with exact copies of itself.",
}


def linux_needs(dest):
    """What the programs and libraries of a package need from the system: the newest version of each."""
    needs = dict.fromkeys(LINUX_NEEDS, (0,))
    for path in (dest / "Sloppi64", dest / "torch", *(dest / "lib").iterdir()):
        table = subprocess.run(["objdump", "-T", str(path)], check=True, capture_output=True, text=True).stdout
        for kind, version in re.findall(r"\b(GLIBC|GLIBCXX)_([0-9.]+)", table):
            needs[kind] = max(needs[kind], tuple(map(int, version.split("."))))
    return needs


def linux_texts(dest, page):
    needs = linux_needs(dest)
    too_new = [f"{kind} {'.'.join(map(str, needs[kind]))}" for kind, most in LINUX_NEEDS.items() if needs[kind] > most]
    if too_new:
        sys.exit(f"build: this package needs {' and '.join(too_new)}, newer than the systems that game/linux/README.txt names. Build on an older system.")
    for name in ("README.txt", "start.sh"):
        text = (GAME / "linux" / name).read_text(encoding="utf-8")
        text = text.replace("@GLIBC@", ".".join(map(str, needs["GLIBC"]))).replace("@ONLINE@", LINUX_TEXTS[bool(page)]).replace("@NAME@", dest.name)
        (dest / name).write_text(text, encoding="utf-8", newline="\n")
    print("needs from the system:", ", ".join(f"{kind} {'.'.join(map(str, version))}" for kind, version in needs.items()))


def archive_linux(dest, when):
    """NAME.tar.gz and its checksum. It holds no name, number or time of whoever packed it: two archives of one folder are the same."""
    packed = dest.with_name(dest.name + ".tar.gz")

    def entry(path):
        info = tarfile.TarInfo(path.relative_to(dest.parent).as_posix())
        info.mtime = when
        if path.is_dir():
            info.type, info.mode = tarfile.DIRTYPE, 0o755
        else:
            info.size, info.mode = path.stat().st_size, 0o755 if path.name in ("Sloppi64", "torch", "start.sh") else 0o644
        return info

    with open(packed, "wb") as raw, gzip.GzipFile("", "wb", 9, raw, mtime=0) as zipped, tarfile.open(mode="w", fileobj=zipped, format=tarfile.USTAR_FORMAT) as tar:
        for path in [dest, *sorted(dest.rglob("*"), key=lambda p: p.as_posix())]:  # the same order on Windows, which sorts without case
            if path.is_symlink() or not (path.is_dir() or path.is_file()):
                sys.exit(f"build: {path.relative_to(dest)} is no plain file")
            if path.is_dir():
                tar.addfile(entry(path))
            else:
                with path.open("rb") as file:
                    tar.addfile(entry(path), file)
    dest.with_name("SHA256SUMS-linux.txt").write_text(f"{sha256(packed)}  {packed.name}\n", encoding="utf-8", newline="\n")
    print("archive:", packed)


def package_linux(work, out, env, name, page=None, release=False):
    dest = work / name
    if dest.exists():
        shutil.rmtree(dest)
    (dest / "lib").mkdir(parents=True)
    for item in LINUX_SHIP:
        (shutil.copytree if (out / item).is_dir() else shutil.copyfile)(out / item, dest / item)
    libraries = linux_libraries([out / "Sloppi64", out / "torch"], env)
    strange = {soname: sha256(path) for soname, path in libraries.items() if sha256(path) != LINUX_FILES.get(soname)}
    if strange:
        lines = "".join(f"\n  {soname}: {found}" for soname, found in strange.items())
        (sys.exit if release else print)(f"{'build' if release else 'note'}: not the files that LINUX_FILES names:{lines}")
    for soname, path in libraries.items():
        shutil.copyfile(path, dest / "lib" / soname)
    for program in ("Sloppi64", "torch"):  # without debug information; the names for a crash report stay in Sloppi64
        run("strip", "--strip-debug" if program == "Sloppi64" else "--strip-all", dest / program)
        (dest / program).chmod(0o755)
    linux_texts(dest, page)
    (dest / "start.sh").chmod(0o755)
    shutil.copyfile(ROOT / "LICENSE", dest / "LICENSE.txt")
    notices(work, libraries, dest / "licenses")
    if page:
        add_release_page(page, dest / "Sloppi64", dest)
    check_package(dest, bool(page))
    # The time of the commit, or a fixed one outside of a repository.
    seen = git(ROOT, "log", "-1", "--format=%ct", capture_output=True, text=True).stdout.strip()
    archive_linux(dest, int(seen) if seen.isdigit() else 1_500_000_000)
    print("package:", dest)


def check_package(dest, viewer=False):
    known = (set(LINUX_SHIPPED) | {"README.txt", "start.sh"} if LINUX else set(SHIPPED) | {"HOW-TO-PLAY.txt"}) | {"LICENSE.txt", "licenses"}
    known |= {"viewer"} if viewer else set()
    names = {p.name for p in dest.iterdir()}
    if names != known:
        sys.exit(f"build: files that are not expected in the package, or are missing: {sorted(names ^ known)}")
    if LINUX and {p.name for p in (dest / "lib").iterdir()} != set(LINUX_LIBRARIES):
        sys.exit("build: lib/ in the package does not hold exactly the libraries that LINUX_LIBRARIES names")
    for name in set((LINUX_SHIPPED if LINUX else SHIPPED).values()):
        if " " not in name and not (dest / "licenses" / f"{name}.txt").is_file():
            sys.exit(f"build: no licence in the package for {name}")
    if LINUX:
        for path in (p for p in dest.rglob("*") if p.is_file()):
            data = path.read_bytes()
            if path == dest / "viewer/wasm/sloppi64.js":
                # Emscripten's made-up user, the same in every engine. In two parts, or the check of the public copy would find it here.
                data = data.replace(b'"/home' + b'/web_user"', b"")
            if re.search(rb"(?<![\w.~])/(?:home|root|srv|mnt|media)/[^/\0\s]+/", data):
                sys.exit(f"build: {path.relative_to(dest)} contains the path of somebody's home folder. Build in a neutral folder.")
        return
    home = Path.home().name.encode()
    for path in dest.rglob("*"):
        if path.suffix in (".exe", ".dll", ".js", ".wasm") and re.search(rb"[\\/]Users[\\/]+" + re.escape(home) + rb"[\\/]", path.read_bytes(), re.I):
            print(f"WARNING: {path.name} contains the path of your user folder. Build in a neutral folder before sharing it.")


def package(work, out, vcpkg, env, name, emsdk=None):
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
    if emsdk:
        add_viewer(work, dest / "viewer")
    notices(work, vcpkg, dest / "licenses", emsdk)
    check_package(dest, bool(emsdk))
    print("package:", dest)


# What a release build takes from the environment of whoever runs it: where Windows, the tools and the temporary folder are.
RELEASE_ENVIRONMENT = {
    "ALLUSERSPROFILE", "APPDATA", "COMMONPROGRAMFILES", "COMMONPROGRAMFILES(X86)", "COMMONPROGRAMW6432", "COMPUTERNAME", "COMSPEC",
    "HOME", "HOMEDRIVE", "HOMEPATH", "HTTPS_PROXY", "HTTP_PROXY", "LANG", "LOCALAPPDATA", "NO_PROXY", "NUMBER_OF_PROCESSORS", "OS", "PATH",
    "PATHEXT", "PROCESSOR_ARCHITECTURE", "PROCESSOR_IDENTIFIER", "PROCESSOR_LEVEL", "PROCESSOR_REVISION", "PROGRAMDATA", "PROGRAMFILES",
    "PROGRAMFILES(X86)", "PROGRAMW6432", "PUBLIC", "SYSTEMDRIVE", "SYSTEMROOT", "TEMP", "TMP", "USERDOMAIN", "USERNAME", "USERPROFILE", "WINDIR",
}


# On Linux also where the development packages are, if they are not installed in the system.
RELEASE_ENVIRONMENT_LINUX = {"CMAKE_PREFIX_PATH", "CPATH", "LIBRARY_PATH", "LD_LIBRARY_PATH", "PKG_CONFIG_PATH"}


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
    kept = RELEASE_ENVIRONMENT | RELEASE_ENVIRONMENT_LINUX if LINUX else RELEASE_ENVIRONMENT
    for name in [n for n in os.environ if n.upper() not in kept]:
        del os.environ[name]
    for name in sorted(RELEASE_ENVIRONMENT_LINUX & set(os.environ)) if LINUX else ():
        print(f"from this PC: {name}={os.environ[name]}", flush=True)
        if "" in os.environ[name].split(":"):
            sys.exit(f"build: an empty part in {name} means the current folder: a release refuses that")
    os.environ["VCPKG_BINARY_SOURCES"] = "clear"  # build every library here instead of taking it from this user's cache


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--work", type=Path, default=ROOT / "build/game", help="build folder (default: build/game)")
    ap.add_argument("--vcpkg", type=Path, help="an existing vcpkg checkout to use")
    ap.add_argument("--vcvars", type=Path, help="path of vcvars64.bat, if Visual Studio is not found")
    ap.add_argument("--jobs", type=int, help="compile jobs at once (default: all cores)")
    ap.add_argument("--package", metavar="NAME", help="also make a folder to play from or zip")
    ap.add_argument("--viewer", type=Path, metavar="EMSDK", help="with the replay page; needs Emscripten's emsdk folder")
    ap.add_argument("--viewer-from", type=Path, metavar="ZIP", help="on Linux: take over the play id and the replay page of this finished Windows package")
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
    if sys.platform != "win32" and not LINUX:
        sys.exit("build: the game builds on Windows and Linux only")
    if LINUX and args.vcpkg:
        sys.exit("build: on Linux the libraries come from the system, not from vcpkg")
    if LINUX and args.viewer:
        sys.exit("build: the replay page's engine belongs to the Windows release: take the page from its package with --viewer-from")
    if args.viewer_from and not (LINUX and args.package):
        sys.exit("build: --viewer-from is for a package on Linux")
    if LINUX and args.release and not args.viewer_from:
        sys.exit("build: a release for Linux needs --viewer-from: the finished Windows package that it plays with")
    page = None
    if args.viewer_from:
        page = release_page(args.viewer_from, json.loads((GAME / "version.json").read_text(encoding="utf-8"))["release"] if args.release else None)
    if LINUX:  # always, or a folder that is used again would remember the last one
        version = [*version, f"-DSLOPPI_PLAY_ID={'0x' + page[0] if page else ''}"]
    env = dict(os.environ) if LINUX else visual_studio_env(args.vcvars)
    for tool in ("cmake", "ninja", *(("clang", "clang++", "pkg-config", "make", "perl") if LINUX else ("clang-cl",))):
        if not shutil.which(tool, path=env.get("PATH", env.get("Path"))):
            sys.exit(f"build: {tool} is not on PATH; see docs/building.md")
    vcpkg = (args.vcpkg or work / "vcpkg").resolve()
    # The port's own CMake calls vcpkg too: point it at the same checkout and settings.
    if not LINUX:
        env.update(VCPKG_ROOT=str(vcpkg), VCPKG_OVERLAY_TRIPLETS=str(GAME / "triplets"), VCPKG_DISABLE_METRICS="1")
        libraries(vcpkg, env, own=bool(args.vcpkg))
    else:
        online_libraries(work / "netlibs", work / "downloads", args.jobs)
        env["PKG_CONFIG_PATH"] = ":".join(filter(None, (str(work / "netlibs/lib/pkgconfig"), env.get("PKG_CONFIG_PATH"))))
    env = neutral_paths(env, work)
    # CMake downloads with git too. Its files must be the commit's, whatever line endings this PC prefers.
    env.update(GIT_CONFIG_COUNT="2", GIT_CONFIG_KEY_0="core.autocrlf", GIT_CONFIG_VALUE_0="false",
               GIT_CONFIG_KEY_1="core.eol", GIT_CONFIG_VALUE_1="lf")
    configure(tree, out, vcpkg, env, version)
    run("cmake", "--build", out.as_posix(), "--parallel", *([args.jobs] if args.jobs else []), env=env)
    print("built", out / ("Sloppi64" if LINUX else "Sloppi64.exe"))
    emsdk = args.viewer.resolve() if args.viewer else None
    if emsdk:
        viewer(work, emsdk, args.jobs)
    if args.package and LINUX:
        check_sources(work)
        package_linux(work, out, env, args.package, page, args.release)
    elif args.package:
        check_sources(work, bool(emsdk))
        if not args.vcpkg:
            fetch(VCPKG_URL, VCPKG_COMMIT, vcpkg, ignored=False)
            vcpkg_program(vcpkg)
        package(work, out, vcpkg, env, args.package, emsdk)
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
