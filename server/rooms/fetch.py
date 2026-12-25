"""Download Jay-Day's lobby server at the version Sloppi64 uses into ./src and apply sloppi64.patch."""
import subprocess
import sys
from pathlib import Path

REPO = "https://github.com/Jay-Day/mupen-rollback-lobby"
COMMIT = "64ccaecb6b9cc7db3804c293b68f75ec945303e7"
HERE = Path(__file__).resolve().parent
SRC = HERE / "src"


def git(*args):
    subprocess.run(["git", "-c", "core.autocrlf=false", *args], check=True)


if SRC.exists():
    sys.exit(f"{SRC} already exists; delete it to download again")
git("init", "-q", str(SRC))
git("-C", str(SRC), "fetch", "-q", "--depth", "1", REPO, COMMIT)
git("-C", str(SRC), "checkout", "-q", "FETCH_HEAD")
git("-C", str(SRC), "apply", str(HERE / "sloppi64.patch"))
print(f"ready: {SRC}")
