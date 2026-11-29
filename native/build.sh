#!/usr/bin/env bash
set -euo pipefail
if [ "$#" -ne 3 ]; then
  echo "Usage: bash native/build.sh OW_JAR ENTRY.ow OUTPUT" >&2
  exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
jar="$1"
source="$2"
out="$3"
mkdir -p "$(dirname "$out")"
java -jar "$jar" llvm "$source" "$tmp/raw.ll"
python3 "$root/native/link_abi.py" "$tmp/raw.ll" "$tmp/linked.ll"
read -r -a cflags <<< "$(pkg-config --cflags sdl2)"
read -r -a libs <<< "$(pkg-config --libs sdl2)"
# Set OWUI_SANITIZE=1 for memory-safety CI builds.
sanitize=()
if [ "${OWUI_SANITIZE:-0}" = 1 ]; then
  sanitize=(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
fi
clang -O2 "${sanitize[@]}" "${cflags[@]}" "$tmp/linked.ll" \
  "$root/native/window.c" "$root/native/draw.c" "$root/native/text.c" \
  "${libs[@]}" -o "$out"
