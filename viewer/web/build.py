#!/usr/bin/env python3
"""build.py TREE GAME WORK --emsdk DIR [--play-id 0x........]: the game as a WebAssembly engine for the replay page.

TREE is the patched source that game/build.py makes (tree in its build folder), with the original game's tables emptied. GAME is the folder
game that belongs to it. So the engine holds nothing from the ROM: it fills the tables from the player's own game archive when it starts, as
Sloppi64.exe does. game/build.py --viewer runs this for a package.

--play-id says which release this engine calculates like: the `stamp` in the start-up line of that release's log. Give it only when the check
in viewer/web/check.mjs found every step the same. Without it, the engine refuses matches that carry an id.

Steps: copy both parts to WORK, apply port.patch (the browser's version of the game), configure with Emscripten, compile. A later run compiles
only what changed. The result is WORK/engine: sloppi64.js, sloppi64.wasm and engine.json.
"""
import argparse
import csv
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
PATCH = HERE / "port.patch"
EMSDK = "releases-eb132757325583b787fe9414b09afea9442b72ad-64bit"  # Emscripten 6.0.13
# WebAssembly has no second names for a function, so the declaration behind RMX_XL must have the type of the function it stands for.
TYPES = {"extern void dedede_on_hit_subroutine_(void); RMX_XL": "extern void dedede_on_hit_subroutine_(GObj *fighter_gobj); RMX_XL",
         "extern void dsp_on_hit_(void); RMX_XL": "extern void dsp_on_hit_(GObj *fighter_gobj); RMX_XL",
         "extern u8 Size_item_render_routine_[]; RMX_XL": "extern void Size_item_render_routine_(GObj *gobj); RMX_XL",
         "extern void wpNessPKFireMakeWeapon(GObj *fighter_gobj, Vec3f *pos,": "extern GObj *wpNessPKFireMakeWeapon(GObj *fighter_gobj, Vec3f *pos,",
         "extern void rmxPeppyNSPCreateOrangeBlastGfx(void *arg0);": "extern void *rmxPeppyNSPCreateOrangeBlastGfx(void *arg0);",
         "extern void rmxPokemonAnnouncerDigAnnouncement(GObj *gobj);": "extern void rmxPokemonAnnouncerDigAnnouncement(void);",
         "    rmxPokemonAnnouncerDigAnnouncement(gobj);": "    rmxPokemonAnnouncerDigAnnouncement();"}
RENAME = """#elif defined(__EMSCRIPTEN__)
#define SRD_XL_PRAGMA(directive) _Pragma(#directive)
#define SRD_XL_RENAME(name, target) SRD_XL_PRAGMA(redefine_extname name target)
#define RMX_XL(name, target) SRD_XL_RENAME(name, target)
#else
#define RMX_XL(name, target) __asm__("""


def run(*command, **more):
    if subprocess.run([str(c) for c in command], **more).returncode:
        sys.exit(f"FAILED: {command[0]} {command[1] if len(command) > 1 else ''}")


def refresh(files, folder):
    """Make `folder` hold exactly these files (path -> bytes), writing only what changed, so that a rebuild is quick."""
    for old in folder.rglob("*"):
        if old.is_file() and old.relative_to(folder).as_posix() not in files:
            old.unlink()
    for name, data in files.items():
        path = folder / name
        if not path.exists() or path.read_bytes() != data:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)


def patched(tree, work):
    """The game's source with the browser's changes."""
    new = work / "new"
    shutil.rmtree(new, ignore_errors=True)
    shutil.copytree(tree, new, ignore=shutil.ignore_patterns(".git", "__pycache__", "baserom*"))
    env = dict(os.environ, GIT_CEILING_DIRECTORIES=str(work))
    run("git", "-c", "core.autocrlf=false", "apply", "--whitespace=nowarn", PATCH, cwd=new, env=env)
    files = {p.relative_to(new).as_posix(): p.read_bytes() for p in new.rglob("*") if p.is_file()}
    shutil.rmtree(new)
    return files


def our_code(game):
    """pc/ and src/ with the few changes that WebAssembly needs; stops when a text to change is no longer there."""
    files = {p.relative_to(game).as_posix(): p.read_bytes() for part in ("pc", "src") for p in (game / part).rglob("*") if p.is_file()}
    header = files["pc/include/rmx_pc.h"].decode()
    old = '#else\n#define RMX_XL(name, target) __asm__('
    if header.count(old) != 1:
        sys.exit("rmx_pc.h: RMX_XL looks different; change build.py")
    files["pc/include/rmx_pc.h"] = header.replace(old, RENAME).encode()
    short = dict(re.findall(r"^#define (\w+) (\w+)", files["pc/bind/overrides.h"].decode("latin-1"), re.M))
    found = set()
    for name in [n for n in files if re.match(r"pc/(twins|bulk-\w+)/.*\.c$", n)]:
        text = files[name].decode("latin-1")
        for before, after in TYPES.items():
            if before in text:
                found.add(before)
                text = text.replace(before, after)
        # A static wrapper with the very name of the function that it calls through RMX_XL would call itself: give the wrapper another name.
        for line, target in re.findall(r"^(extern [^\n;]*; RMX_XL\(\w+, *(\w+)\))", text, re.M):
            for own in set(re.findall(r"^static [\w\* ]*?\b(\w+)\([^;{]*\)\s*\{", text, re.M)):
                if short.get(own, own) == target:
                    text = text.replace(line, f"#undef {own}\n#define {own} {own}_wrapper\n{line}", 1)
        files[name] = text.encode("latin-1")
    if found != set(TYPES):
        sys.exit(f"these declarations are gone, change build.py: {set(TYPES) - found}")
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("tree", type=Path)
    parser.add_argument("game", type=Path)
    parser.add_argument("work", type=Path)
    parser.add_argument("--emsdk", type=Path)
    parser.add_argument("--prepare-only", action="store_true", help="only make the patched source: shows that every change still applies")
    parser.add_argument("--play-id", type=lambda v: int(v, 16))
    parser.add_argument("--jobs", type=int, default=8)
    args = parser.parse_args()
    tree, game, work = (p.resolve() for p in (args.tree, args.game, args.work))
    if not args.emsdk and not args.prepare_only:
        parser.error("--emsdk is missing")
    emsdk = (args.emsdk or work).resolve()
    version = emsdk / "upstream/.emsdk_version"
    if not args.prepare_only and (not version.is_file() or version.read_text(encoding="utf-8").strip() != EMSDK):
        sys.exit(f"{emsdk} is not Emscripten 6.0.13: emsdk install 6.0.13, then emsdk activate 6.0.13")
    work.mkdir(parents=True, exist_ok=True)
    out = work / "out"
    refresh(patched(tree, work), work / "tree")
    refresh(our_code(game), work / "game")
    if args.prepare_only:
        print("ready", work / "tree")
        return

    twins, replaces = [], []
    with (game / "twins.csv").open(encoding="utf-8", newline="") as rows:
        for row in csv.DictReader(rows):
            twins.append((work / "game/pc/twins" / (row["twin"] + ".c")).as_posix())
            replaces += row["replaces"].split()
    twins.append((work / "game/pc/bind/homes.c").as_posix())
    out.mkdir(exist_ok=True)
    selection = (f'set(SRD_TWINS [==[{";".join(twins)}]==] CACHE STRING "" FORCE)\nset(SRD_OVERRIDES [==[{";".join(replaces)}]==] CACHE STRING "" FORCE)\n')
    (out / "selection.cmake").write_text(selection, encoding="utf-8")
    emscripten = emsdk / "upstream/emscripten"
    # This PC's folder names stay out of the engine.
    flags = "-fno-fast-math -ffp-contract=off -Wno-everything -DSLOPPI_VIEWER=1" + "".join(
        f" -ffile-prefix-map={path.as_posix()}={name}" for path, name in ((work, "viewer"), (game, "game"), (emsdk, "emsdk")))
    slow = dict(creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
    env = dict(os.environ, EMSDK=str(emsdk), EM_CONFIG=str(emsdk / ".emscripten"))
    # CMake downloads with git: the files must be the commit's, whatever line endings this PC prefers.
    env.update(GIT_CONFIG_COUNT="2", GIT_CONFIG_KEY_0="core.autocrlf", GIT_CONFIG_VALUE_0="false", GIT_CONFIG_KEY_1="core.eol", GIT_CONFIG_VALUE_1="lf")
    run("cmake", "-S", work / "tree", "-B", out, "-G", "Ninja", "-C", out / "selection.cmake", "-DCMAKE_BUILD_TYPE=Release",
        f"-DCMAKE_TOOLCHAIN_FILE={(emscripten / 'cmake/Modules/Platform/Emscripten.cmake').as_posix()}", "-DCMAKE_POLICY_VERSION_MINIMUM=3.5",
        f"-DCMAKE_C_FLAGS={flags}", f"-DCMAKE_CXX_FLAGS={flags}", "-DSSB64_VERSION=remix", "-DDISABLE_SCRIPTING=ON", "-DSRD_NO_NET=ON",
        "-DLUS_GCADAPTER=OFF", f"-DSRD_ROOT={(work / 'game').as_posix()}", "-DSRD_TWIN_UBSAN=OFF", "-DSRD_NETPLAY=ON", "-DSRD_RMGK_CORE=OFF",
        "-DNO_ASIO_BUILD=ON", f"-DSLOPPI_SIM_BUILD_ID={hex(args.play_id) if args.play_id else 0}", "-DUSE_AUTO_VCPKG=OFF", env=env, **slow)
    run("cmake", "--build", out, "--target", "ssb64", "-j", args.jobs, "--", "-k", "0", env=env, **slow)
    engine = work / "engine"
    engine.mkdir(exist_ok=True)
    built = {kind: next(p for p in (out / f"{name}.{kind}" for name in ("Sloppi64", "BattleShip-Remix")) if p.exists()) for kind in ("js", "wasm")}
    for kind, path in built.items():
        shutil.copyfile(path, engine / f"sloppi64.{kind}")
    said = {"playId": f"{args.play_id:08x}" if args.play_id else None, "sha256": {k: hashlib.sha256(p.read_bytes()).hexdigest() for k, p in built.items()}}
    (engine / "engine.json").write_text(json.dumps(said, indent=1) + "\n", encoding="utf-8")
    print("built", engine)


if __name__ == "__main__":
    main()
