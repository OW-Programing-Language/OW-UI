#!/usr/bin/env bash
set -euo pipefail
if [ "$#" -lt 3 ]; then
  echo "Usage: bash native/build.sh OW_JAR ENTRY.ow OUTPUT [EXTRA_C_SOURCES...]" >&2
  exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
graphics="${OW_GRAPHICS_DIR:-$root/../ow-graphics}"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
jar="$1"; source="$2"; out="$3"; shift 3
mkdir -p "$(dirname "$out")"
java -jar "$jar" llvm "$source" "$tmp/main.ll"
case "$(uname -s)" in
  Darwin) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 freetype2 harfbuzz)"; flags+=(-framework OpenGL -DGL_SILENCE_DEPRECATION) ;;
  MSYS*|MINGW*|UCRT*) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 glew freetype2 harfbuzz)"; flags+=(-lopengl32) ;;
  *) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 gl freetype2 harfbuzz)" ;;
esac
sanitize=(-g0) # Bash 3.2 on macOS treats empty arrays as unbound under set -u
if [ "${OWUI_SANITIZE:-0}" = 1 ]; then
  sanitize=(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
fi
clang -O2 "${sanitize[@]}" -I"$graphics/native-aot" "$tmp/main.ll" \
  "$graphics/native-aot/window.c" "$graphics/native-aot/shaders.c" \
  "$graphics/native-aot/frame.c" "$graphics/native-aot/primitives.c" \
  "$graphics/native-aot/assets.c" "$graphics/native-aot/mesh.c" "$graphics/native-aot/texture.c" \
  "$graphics/native-aot/material.c" "$graphics/native-aot/asset_shader.c" \
  "$graphics/native-aot/asset_draw.c" "$graphics/native-aot/skin.c" \
  "$root/native/text.c" "$root/native/require.c" "$root/native/unicode_font.c" \
  "$root/native/unicode_shape.c" "$root/native/unicode_draw.c" "$@" "${flags[@]}" -lm -o "$out"
