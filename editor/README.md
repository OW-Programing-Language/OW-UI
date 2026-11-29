# OW Editor native prototype

A native desktop visual editor built with OW UI, OW Engine, OW Graphics and
native flOW. The executable is compiled to LLVM and links native GLFW/OpenGL;
no JVM is required to run it.

The editor shows a hierarchy, real 3D viewport, transform inspector,
toolbar and play/stop mode. Select a cube in the hierarchy, drag in the
viewport to move it, or use the position and scale sliders. Play advances the
ECS simulation; stop pauses it. Use SAVE to persist the scene, the asset browser to reopen it, and UNDO/REDO to restore snapshots.

Build from this directory using the pinned compiler and graphics revisions:

```sh
ow deps install
bash ../native/build.sh ../../ow-lang/target/OwIDE.jar main.ow target/ow-editor native/scene.c native/browser.c native/smoke.c
./target/ow-editor
```

This prototype is staged in OW-UI until a separate OW-Editor repository is
created. It uses a fixed 960x600 layout, three sample entities, no arbitrary asset importing, object picking, docking, script editing,
or full scene authoring. The editor restores its editable world after play.
The native scene and graphics APIs are experimental subsets.

For a real-window automated smoke test, run `OW_EDITOR_SMOKE=1 ./target/ow-editor`
in a disposable project directory. It drives 14 frames of scripted pointer input,
checks framebuffer pixels and state, saves `scene.owscene`, and exits. Windows
uses `.exe`; desktop CI provisions GLFW, FreeType, HarfBuzz and a Windows Mesa
software driver. This is automated interaction, not manual hardware validation.
