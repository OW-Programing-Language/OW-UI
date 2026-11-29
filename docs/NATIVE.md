# LLVM-native OW UI

The procedural native path is separate from the existing class-based flOW /
OW Graphics API. UI state, hit testing, capture, layouts, themes, rendering
commands and bitmap glyph definitions are compiled from OW to LLVM machine
code. OW Graphics supplies native GLFW/OpenGL windowing, input and drawing.
No JVM, JNI, Java interpreter or OW source files are required at runtime.

## Build (Linux)

Install JDK 17, Maven, Clang, pkg-config, GLFW and GL development headers.
Build the pinned ow-lang compiler (d27146caba4dc313bea7ba741e54900aeef87154).
Check out Graphics e2fcff9bfbe603918f636767156d50217d2a05c8 in ../ow-graphics.
From the OW-UI root, run `ow deps install` with the pinned compiler, then:

```sh
bash native/build.sh ../ow-lang/target/OwIDE.jar examples/native_menu/main.ow target/native-menu
./target/native-menu
```

The executable links GLFW/OpenGL. Windows/macOS packaging is not verified.

## API

Import `src/native/NativeUi.ow`. Create state with `native_ui_canvas(w,h)`,
a label array with `array(129,"")`, a pointer with `native_ui_pointer()` and
a palette with `native_ui_theme()`. Add widgets with
`native_ui_add(state,labels,kind,label,x,y,w,h)`.
Kinds: 1 panel, 2 button, 3 toggle, 4 slider, 5 progress.
Values use fixed point 0..1000. Use the state setters, stack layout and pointer
update functions. `pointer[3]` is the clicked ID; `pointer[4]` is the changed ID.
See the interactive example for frame lifecycle and cleanup.

## Compiler boundary

OW's existing native backend does not lower objects or Java runtime extensions.
The compiler's direct `extern fn` ABI emits C calls and owns UTF-8 cleanup.
No generated IR is rewritten. The native renderer shares OW Graphics' frame,
input and rectangle API; only the UI glyph rasterizer is UI-specific.

## Verification and limits

CI builds a real executable, checks native hit/capture/slider behavior and
framebuffer glyph colors, runs ASan/UBSan, and checks runtime dependencies.
Both paths use OW Graphics, but their public UI state APIs remain distinct.
The native backend uses the GLFW/OpenGL AOT subset, not the full Java-hosted
3D pipeline. GPU sanitizers disable leak detection for external GL drivers;
the pure OW core runs separately with leak detection enabled.
