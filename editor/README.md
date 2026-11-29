# OW Editor native prototype

A Linux-first visual editor built with OW UI, OW Engine, OW Graphics and
native flOW. The executable is compiled to LLVM and links native GLFW/OpenGL;
no JVM is required to run it.

The editor shows a hierarchy, real 3D viewport, transform inspector,
toolbar and play/stop mode. Select a cube in the hierarchy, drag in the
viewport to move it, or use the position and scale sliders. Play advances the
ECS simulation; stop pauses it. Current edits remain in memory.

Build from this directory using the pinned compiler and graphics revisions:

```sh
ow deps install
bash ../native/build.sh ../../ow-lang/target/OwIDE.jar main.ow target/ow-editor
./target/ow-editor
```

This prototype is staged in OW-UI until a separate OW-Editor repository is
created. It uses a fixed 960x600 layout, three sample entities, no file
persistence, picking/gizmos, asset browser, undo, docking, script editing,
or full scene authoring. Play mode does not snapshot or restore state.
The native scene and graphics APIs are experimental subsets.
