#!/usr/bin/env bash
set -euo pipefail
if [ "$#" -ne 3 ]; then
  echo "Usage: bash native/build.sh OW_JAR ENTRY.ow OUTPUT" >&2
  exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
graphics="${OW_GRAPHICS_DIR:-$root/../ow-graphics}"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$(dirname "$3")"
java -jar "$1" llvm "$2" "$tmp/main.ll"
read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 gl)"
sanitize=()
if [ "${OWUI_SANITIZE:-0}" = 1 ]; then
  sanitize=(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
fi
extra=()
if [ "${OW_EDITOR_HOST:-0}" = 1 ]; then
  extra=("$root/editor/native/scene.c" "$root/editor/native/browser.c")
fi
clang -O2 "${sanitize[@]}" -I"$graphics/native-aot" "$tmp/main.ll" \
  "$graphics/native-aot/window.c" "$graphics/native-aot/shaders.c" \
  "$graphics/native-aot/frame.c" "$graphics/native-aot/primitives.c" \
  "$root/native/text.c" "$root/native/require.c" "${extra[@]}" "${flags[@]}" -o "$3"
