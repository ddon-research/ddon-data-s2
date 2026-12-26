#!/usr/bin/env bash
# Builds and tests the project on Linux inside WSL, from Git Bash or an MSYS2
# shell on Windows: the preset `linux`, or with `check` the preset
# `linux-check`, which reads every unit and writes no code.
#
# The sources stay where they are. The build folder goes on WSL's own file
# system, since every write under /mnt/<drive> crosses to Windows:
# ~/.cache/ddon-recompilation/<hash of this folder>. `clean` removes it.
# DDON_WSL_DISTRO names the distribution (default WSL's own default), which
# needs cmake 3.25 or newer, ninja, clang and zlib's headers. DDON_CXX names its
# compiler, by the name that it has in WSL, and CMAKE_BUILD_PARALLEL_LEVEL limits
# the parallel jobs, as in every other build. DDON_ROM names the game client's
# `rom` folder, as a Windows path, for the test that loads the game's files.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
step="${1:-build}"
case "$step" in build|check|clean) ;; *) echo "usage: build-wsl.sh [check|clean]" >&2; exit 2 ;; esac
command -v wsl.exe >/dev/null || { echo "build-wsl: wsl.exe not found; install WSL and a distribution (wsl --install -d Ubuntu)" >&2; exit 2; }
command -v cygpath >/dev/null || { echo "build-wsl: run this from Git Bash or an MSYS2 shell (no cygpath)" >&2; exit 2; }
wsl=(wsl.exe)
[ -z "${DDON_WSL_DISTRO:-}" ] || wsl+=(-d "$DDON_WSL_DISTRO")
inside='set -euo pipefail
cd "$(wslpath -u "$1")"
build="${XDG_CACHE_HOME:-$HOME/.cache}/ddon-recompilation/$(printf %s "$PWD" | sha256sum | cut -c1-16)"
if [ "$2" = clean ]; then rm -rf "$build"; echo "build-wsl: removed $build"; exit 0; fi
missing=()
for tool in cmake ninja "${DDON_CXX:-clang++}"; do command -v "$tool" >/dev/null || missing+=("$tool"); done
[ -z "${missing[*]}" ] || { echo "build-wsl: not found in WSL: ${missing[*]}; Ubuntu: sudo apt install cmake ninja-build clang zlib1g-dev" >&2; exit 2; }
echo "build-wsl: building in $build"
cmake --preset linux -B "$build"
if [ "$2" = check ]; then exec cmake --build "$build" --target check-syntax -- -k 0; fi
cmake --build "$build" -- -k 0
[ -z "$3" ] || { DDON_ROM="$(wslpath -u "$3")"; export DDON_ROM; }
ctest --test-dir "$build" --output-on-failure
cmake --build "$build" --target test-summary
echo "build-wsl: the sample is $build/samples/load-resource/load-resource"'
rom="${DDON_ROM:+$(cygpath -m "$DDON_ROM")}"
# WSL sees the variables of this shell that WSLENV names; one that is not set
# would be set there, and empty.
for name in CMAKE_BUILD_PARALLEL_LEVEL DDON_CXX; do
  [ -z "${!name:-}" ] || export WSLENV="${WSLENV:+$WSLENV:}$name"
done
# MSYS would rewrite the arguments that look like paths.
MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*' "${wsl[@]}" -e bash -c "$inside" build-wsl "$(cygpath -m "$root")" "$step" "$rom"
