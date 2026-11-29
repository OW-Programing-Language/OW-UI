# Development

## Architecture

- `core`: retained widget state and logical-pixel bounds.
- `input`: topmost hit testing and pointer capture; GLFW adapter.
- `layout`: ordered horizontal or vertical stacks.
- `style`: overridable RGBA palette.
- `render`: shared quad resources and a final screen-space overlay.
- `UiModule`: flOW services `ui.canvas` and `ui.pointer`.

## Contract

Canvas capacity is 128 widgets; ID 0 means no widget. Draw order is insertion
order, hit testing reverses it. Hidden widgets neither draw nor hit. Visible
disabled widgets and panels occlude input. The pointer reports `clicked` and
`changed` for one update only. Buttons/toggles activate on release over the
captured target. Sliders drag outside bounds and clamp to [0,1].
Call `update` once per input sample and consume events before the next update.

The renderer returns quad draw count (including visible glyphs) or -1 on failure. Open after creating the GL
context; close before shutdown. It disables depth testing and enables blending
and intentionally does not restore GL state: draw UI last. It never clears.
Canvas resize changes the logical coordinate space, not widget bounds.

## OpenGL example

Clone the pinned ow-lang and OW-Graphics revisions alongside this project.
Build the runtime and Graphics SPI provider using the upstream development guide.
Resolve the OW dependencies in this repository, then from its root run:

```sh
java -cp "../ow-lang/target/OwIDE.jar:../OW-Graphics/native-bridge/target/classes:../OW-Graphics/native-bridge/target/lib/*" dev.oreo.Main run examples/game_menu/main.ow
```

Use semicolons on Windows. The example draws colored widgets with centered 5x7 bitmap labels, not a
finished visual design. Click the top button, toggle the middle button, drag
the slider and watch the progress bar. Escape closes the window.

## Roadmap

1. Scalable typography, full Unicode and keyboard focus.
2. Parent-child hierarchy, clipping, anchors and responsive layout.
3. Text fields, scrolling, animation and data binding.
4. Declarative UI assets and a separate OW-Editor visual designer.

For the JVM-free native path, see [native guide](NATIVE.md).
