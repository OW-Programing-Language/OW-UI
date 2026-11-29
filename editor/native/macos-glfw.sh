#!/usr/bin/env bash
# CI-only GLFW build. Retry an NSGL pixel format without requiring acceleration.
set -euo pipefail
src="$RUNNER_TEMP/ow-glfw-src"
prefix="$RUNNER_TEMP/ow-glfw"
git init -q "$src"
git -C "$src" fetch --quiet --depth=1 https://github.com/glfw/glfw.git 7b6aead9fb88b3623e3b3725ebb42670cbe4c579
git -C "$src" checkout --quiet FETCH_HEAD
python3 - "$src/src/nsgl_context.m" <<'PY'
import pathlib, sys
p = pathlib.Path(sys.argv[1])
s = p.read_text()
needle = '    if (window->context.nsgl.pixelFormat == nil)\n    {\n        _glfwInputError(GLFW_FORMAT_UNAVAILABLE,'
assert s.count(needle) == 1
assert s.index('ADD_ATTRIB(NSOpenGLPFAAccelerated);') < s.index(needle)
s = s.replace(needle, '''    if (window->context.nsgl.pixelFormat == nil)
    {
        assert(attribs[0] == NSOpenGLPFAAccelerated);
        window->context.nsgl.pixelFormat =
            [[NSOpenGLPixelFormat alloc] initWithAttributes:attribs + 1];
    }
''' + needle)
p.write_text(s)
PY
cmake -S "$src" -B "$src/build" -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_SHARED_LIBS=ON -DGLFW_BUILD_EXAMPLES=OFF -DGLFW_BUILD_TESTS=OFF \
  -DGLFW_BUILD_DOCS=OFF -DCMAKE_INSTALL_PREFIX="$prefix"
cmake --build "$src/build" --config Release -j 4
cmake --install "$src/build" --config Release
echo "PKG_CONFIG_PATH=$prefix/lib/pkgconfig" >> "$GITHUB_ENV"
echo "DYLD_LIBRARY_PATH=$prefix/lib" >> "$GITHUB_ENV"
