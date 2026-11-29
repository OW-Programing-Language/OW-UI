# LLVM-native OW UI

The procedural native path is separate from the existing class-based flOW /
OW Graphics API. UI state, hit testing, capture, layouts, themes, rendering
commands and bitmap glyph definitions are compiled from OW to LLVM machine
code. SDL2 supplies OS windowing, input and rasterization through a small C ABI.
No JVM, JNI, Java interpreter or OW source files are required at runtime.

## Build (Linux)

Install JDK 17, Maven, Python 3, Clang, pkg-config and SDL2 development headers.
Build the pinned ow-lang compiler (377b7c18981b9028e7f9dbbda4f6bf6aa8bfed32).
From the OW-UI root:

```sh
bash native/build.sh ../ow-lang/target/OwIDE.jar examples/native_menu/main.ow target/native-menu
./target/native-menu
```

The executable links the platform SDL2 library. Windows/macOS packaging is
not verified. On Linux, install the SDL2 runtime if not already present.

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
The build adapter validates and replaces only named host stub definitions in
generated IR. It unwraps OW-managed UTF-8 strings for synchronous C calls,
then releases the transferred reference. This is a private pinned ABI, not a
general-purpose FFI. No compiler or OW-Graphics changes are required.

## Verification and limits

CI builds a real executable, checks native hit/capture/slider behavior and
framebuffer glyph colors, runs ASan/UBSan, and checks runtime dependencies.
The native backend uses SDL2 rather than the current OW Graphics OpenGL 3.3
Java bridge. The two APIs are not interchangeable. This is not a native port
of the entire OW Graphics or OW Engine 3D pipeline.
