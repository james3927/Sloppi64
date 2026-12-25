"""Takes the original game's data tables out of the downloaded source, so that they are not compiled into the program.

The public decompilation writes the N64 game's own tables (credits text, menu positions, a debug font, move lists, attack settings and
so on) as C initialisers. We don't want to give those out, so the build empties them, and the game fills them when it starts from the
player's ROM (port/srd_rom_tables.cpp).

romdata.tsv lists each table: its name, how many entries it has, and where its numbers are in the ROM. It holds none of the numbers.
Each row also has a checksum of the initialiser it expects. If the downloaded source is not what the row was made for, the build stops.

Columns: file, function (for a table inside one), name, which one of that name in the file, checksum, length of the first dimension if
the source leaves it out, edits, and one or more `address:layout`.
  edits    "-" empties the whole initialiser. Otherwise `from+length*count` marks the expressions in it that become 0; the rest are
           pointers, or the port authors' own values.
  address  below 0x80000000 a position in the ROM file; otherwise an address in Smash Remix's memory image.
  layout   one letter for each value: a 1 byte, b 2 bytes, c 4 bytes, d 4 bytes widened to 8, s the same with its sign, h 2 bytes
           from a number of 4, k and l 4 bytes from a number of 2 and 1, P a pointer. A capital letter is stepped over and keeps what
           the source gives it. x, y, z realign to 2, 4, 8 bytes. 12c and 3(2cP) repeat.
"""
import csv
import hashlib
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
SKIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
PROTOTYPE = "void srdRomTable(void *table, unsigned int address, const char *layout);"


def closing(text, at):
    """Position after the bracket that closes the one at `at`."""
    pair = {"{": "}", "(": ")"}[text[at]]
    depth = {text[at]: 1, pair: -1}
    level = 0
    while at < len(text):
        skip = SKIP.match(text, at)
        if skip:
            at = skip.end()
            continue
        level += depth.get(text[at], 0)
        at += 1
        if level == 0:
            return at
    raise ValueError("unclosed bracket")


def initialisers(text, name):
    """(position of the name, of the first [, of the initialiser, after it) of each `name = { ... }` and `name = MACRO(...)`."""
    gap = r"(?:\s|/\*.*?\*/|//[^\n]*)*"
    pattern = re.compile(rf"(?<![\w.>]){re.escape(name)}\b({gap}(?:\[[^\]]*\]{gap})*)={gap}(?:[A-Za-z_]\w*\s*(?=\()|(?=\{{))", re.S)
    found = []
    for m in pattern.finditer(text):
        start = re.search(r"\w*\s*\Z", text[m.start(1):m.end()]).start() + m.start(1) if text[m.end()] == "(" else m.end()
        found.append((m.start(), m.start(1), start + len(text[start:]) - len(text[start:].lstrip()), closing(text, m.end())))
    return found


def checksum(text):
    return hashlib.sha256(text.encode()).hexdigest()[:16]


def rows():
    with (HERE / "romdata.tsv").open(encoding="utf-8", newline="") as stream:
        return [row for row in csv.DictReader(stream, delimiter="\t")]


def fills(name, row):
    return " ".join(f'srdRomTable(&{name}, {address}u, "{layout}");'
                    for address, layout in (part.split(":") for part in row["from"].split()))


def empty(text, row):
    """The text with one table emptied, and the calls that fill it when they belong at the end of the file."""
    found = initialisers(text, row["name"])
    if int(row["nth"]) >= len(found):
        raise ValueError(f"{row['name']} not found")
    at, dims, start, end = found[int(row["nth"])]
    old = text[start:end]
    if checksum(old) != row["checksum"]:
        raise ValueError(f"{row['name']} is not the version this list was made for")
    if row["edits"] == "-":
        new = "{ 0 }"
    else:
        new, last = "", 0
        for edit in row["edits"].split():
            begin, length, count = map(int, re.fullmatch(r"(\d+)\+(\d+)\*(\d+)", edit).groups())
            new += old[last:begin] + ", ".join(["0"] * count)
            last = begin + length
        new += old[last:]
    new += "\n" * (old.count("\n") - new.count("\n"))  # keep the line numbers
    bracket = text[dims:start]
    if row["length"]:
        bracket = re.sub(r"\[[^\]]*\]", f"[{row['length']}]", bracket, count=1)
    line = text.rfind("\n", 0, at) + 1
    before = re.sub(r"\bconst\s+", "", text[line:at])  # the table is written once, at start-up
    call = fills(row["name"], row)
    if row["file"].endswith(".h"):  # shared by several files: one copy, defined next to the loader
        kind = re.sub(r"\bstatic\s+", "", before).strip()
        semicolon = text.index(";", end)
        declared = f"extern {kind} {row['name']}{bracket.split('=')[0].strip()};"
        text = text[:line] + '#ifdef __cplusplus\nextern "C"\n#endif\n' + declared + "\n" * old.count("\n") + text[semicolon + 1:]
        return text, declared.removeprefix("extern ") + "\n", call
    if row["function"]:
        semicolon = end
        while text[semicolon] != ";":
            semicolon = closing(text, semicolon) if text[semicolon] == "{" else semicolon + 1
        text = text[:line] + before + row["name"] + bracket + new + text[end:semicolon + 1] + " " + call + text[semicolon + 1:]
        return text, "", ""
    return text[:line] + before + row["name"] + bracket + new + text[end:], "", call


def apply(tree):
    """Empty every listed table in the prepared source tree and write the function that fills them."""
    by_file = {}
    for row in rows():
        by_file.setdefault(row["file"], []).append(row)
    functions, shared, shared_calls = [], "", []
    for name, listed in sorted(by_file.items()):
        path = tree / name
        text = path.read_bytes().decode("utf-8").replace("\r\n", "\n")
        calls = []
        # From the end of the file to its start, so that the order of equal names does not change under us.
        order = sorted(listed, key=lambda row: initialisers(text, row["name"])[int(row["nth"])][0]
                       if int(row["nth"]) < len(initialisers(text, row["name"])) else -1, reverse=True)
        for row in order:
            try:
                text, definition, call = empty(text, row)
            except ValueError as err:
                raise SystemExit(f"build: {name}: {err}") from None
            shared += definition
            (shared_calls if definition else calls).append(call)
        if not name.endswith(".h"):
            text = f"{PROTOTYPE}\n#line 1\n{text}"
            calls = [c for c in reversed(calls) if c]
            if calls:
                function = "srdRomTables_" + re.sub(r"\W", "_", name.removesuffix(".c").removeprefix("decomp/src/"))
                text += f"\n\nvoid {function}(void)\n{{\n    " + "\n    ".join(calls) + "\n}\n"
                functions.append(function)
        path.write_bytes(text.encode())
    out = ["/* Written by game/romdata.py. Fills the tables listed in game/romdata.tsv from the player's ROM. */", "#include <stdint.h>"]
    out += [f'#include "{name.removeprefix("port/")}"' for name in sorted(by_file) if name.endswith(".h")]
    out += [PROTOTYPE, shared]
    out += [f"void {f}(void);" for f in functions]
    out += ["void srdRomTablesFill(void)", "{"] + [f"    {c}" for c in shared_calls] + [f"    {f}();" for f in functions] + ["}", ""]
    target = tree / "port/srd_rom_tables_fill.c"
    target.write_text("\n".join(out), encoding="utf-8", newline="\n")
    return sum(map(len, by_file.values()))
