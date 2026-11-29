# OW-UI

A retained-mode, game-oriented UI toolkit for OW, inspired by Unity UI Toolkit.
Built in OW on top of flOW and OW Graphics. **Phase 1: foundation.**

## Features

- Logical-pixel canvases with stable widget IDs and insertion-order drawing.
- Panels, buttons, toggles, sliders and progress bars.
- Pointer hit testing, capture, release activation and value changes.
- Horizontal and vertical stack layout; theme colors and interaction states.
- Shared quad mesh and shader; headless and OpenGL rendering through OW Graphics.
- Visible fitted bitmap labels with a shared OW font.
- Separate LLVM-native retained UI and OW Graphics GLFW/OpenGL host, without a JVM at runtime.
- Optional flOW service integration.

## Quick start

```sh
ow deps install
ow check tests/headless_input.ow
ow run tests/headless_input.ow
ow run tests/headless_layout.ow
ow run tests/headless_renderer.ow
```

```ow
import "src/ui/Ui.ow"

main:
  set canvas: new UiCanvas(640, 480)
  set start: canvas.add("button", "Start", 20, 20, 160, 40)
  set pointer: new UiPointer()
  call: pointer.update(canvas, 40, 30, 1)
  call: assert(pointer.update(canvas, 40, 30, 0) == start)
```

See [game menu example](examples/game_menu/main.ow) and
[development and API notes](docs/DEVELOPMENT.md).

## Current limits

The original class API still uses Java-hosted OW Graphics. The new native
procedural API compiles to LLVM and links native OW Graphics; see [native guide](docs/NATIVE.md).
Bitmap text currently supports uppercase ASCII, digits and basic punctuation
(lowercase maps to uppercase). Text fields, hierarchy/clipping, keyboard focus,
accessibility, animations, responsive anchors and a visual editor are future work.

Dependencies are SHA-pinned in `dependencies.yml` and `dependencies.lock.yml`.
