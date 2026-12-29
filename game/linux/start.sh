#!/bin/bash
# Starts Sloppi64 from its own folder, and says in plain words what is missing if it can't start.
# Works as ./start.sh and as: bash start.sh
cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" || exit 1

say() {
    echo "$1" >&2
    # Started from the file manager there is no terminal to read this in.
    if [ ! -t 2 ] && command -v zenity >/dev/null; then zenity --error --no-markup --title=Sloppi64 --text="$1" 2>/dev/null; fi
}

# Players copy what this says into a public page. A folder's name can hold theirs, so nothing here says where the game is.

# The packages of Ubuntu 24.04, Linux Mint 22 and Debian 13 for the libraries that the game takes from the system.
package_of() {
    case "$1" in
        libOpenGL.so.0) echo libopengl0 ;;
        libsamplerate.so.0) echo libsamplerate0 ;;
        libdecor-0.so.0) echo libdecor-0-0 ;;
        libpulse.so.0) echo libpulse0 ;;
        libasound.so.2) echo libasound2t64 ;;
        libgbm.so.1) echo libgbm1 ;;
        libdrm.so.2) echo libdrm2 ;;
        libxkbcommon.so.0) echo libxkbcommon0 ;;
        libXcursor.so.1) echo libxcursor1 ;;
        libXi.so.6) echo libxi6 ;;
        libXfixes.so.3) echo libxfixes3 ;;
        libXrandr.so.2) echo libxrandr2 ;;
        libXext.so.6) echo libxext6 ;;
        libX11.so.6) echo libx11-6 ;;
        libwayland-egl.so.1) echo libwayland-egl1 ;;
        libwayland-client.so.0) echo libwayland-client0 ;;
        libwayland-cursor.so.0) echo libwayland-cursor0 ;;
    esac
}

# How to install the libraries named, on the systems where we know it.
advice() {
    [ $# -gt 0 ] || return
    if command -v apt-get >/dev/null; then
        for library in "$@"; do package_of "$library"; done | sort -u | tr '\n' ' ' | sed 's/^\(.*[^ ]\) *$/Try:  sudo apt install \1/'
    elif command -v dnf >/dev/null; then
        echo "Try:  sudo dnf install$(printf " '%s()(64bit)'" "$@")"
    elif command -v pacman >/dev/null; then
        for library in "$@"; do
            case "$library" in # Arch
                libOpenGL.so.0) echo libglvnd ;;
                libsamplerate.so.0) echo libsamplerate ;;
                libdecor-0.so.0) echo libdecor ;;
                libpulse.so.0) echo libpulse ;;
                libasound.so.2) echo alsa-lib ;;
            esac
        done | sort -u | tr '\n' ' ' | sed 's/^\(.*[^ ]\) *$/Try:  sudo pacman -S \1/'
    fi
}

if [ "$(uname -m)" != x86_64 ]; then
    say "Sloppi64 needs a 64-bit Intel or AMD PC. This one is: $(uname -m)."
    exit 1
fi
if [ -z "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ]; then
    say "The game needs a desktop with a screen. Start it from a terminal on the desktop, not over ssh or from a text console."
    exit 1
fi
if [ ! -w . ]; then
    say "The game writes its files into its own folder, and the folder of start.sh can't be written to. Move it to your home folder."
    exit 1
fi
# Some unzip tools lose the mark that says these two may run.
for program in Sloppi64 torch; do
    if [ ! -f "$program" ]; then
        say "The file $program is missing beside start.sh. Unpack the whole download again and start start.sh in the new folder."
        exit 1
    fi
    if [ ! -x "$program" ] && ! chmod +x "$program" 2>/dev/null; then
        say "The file $program may not run, and start.sh can't change that. Move the folder of start.sh to your home folder."
        exit 1
    fi
done

problems=$(for program in ./Sloppi64 ./torch; do ldd "$program" 2>&1; done | grep -E "not found" | sort -u)
problems=${problems//"$PWD/"/}
if [ -n "$problems" ]; then
    case "$problems" in
        *GLIBC*|*GLIBCXX*) say "This Linux is too old for Sloppi64. It needs glibc @GLIBC@ or newer, as in Ubuntu 24.04, Debian 13 or Fedora 40. Yours: $(getconf GNU_LIBC_VERSION).

$problems" ;;
        *) missing=$(echo "$problems" | sed -n 's/^[[:space:]]*\(lib[^ ]*\) => not found.*/\1/p' | sort -u)
           say "These libraries are missing on this PC. Install them with your system's package manager:

${missing:-$problems}

$(advice $missing)" ;;
    esac
    exit 1
fi

# Without this the log goes to ~/.local/share/BattleShip, where nobody looks.
export SSB64_LOG_PATH="${SSB64_LOG_PATH:-$PWD/ssb64.log}"
./Sloppi64 "$@"
code=$?
if [ "$code" -ne 0 ]; then
    say "The game ended with an error (code $code). The file ssb64.log in the folder of start.sh says more.
README.txt says how to tell us, and what not to post."
fi
exit "$code"
