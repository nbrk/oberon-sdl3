# SDL3 bindings for Oberon-07

Bindings to SDL3, SDL3_image, and SDL3_ttf for OBNC (Oberon-07) on Linux. The project follows the structure of `oberon-sockets`: a low-level layer close to SDL with explicit success flags, and a higher-level layer that reports failures with `ASSERT` and provides deterministic resource cleanup.

## Modules

- `SDL3` / `SDL` — initialization, windows, renderers, events, textures, surfaces, geometry, pixels, clipboard, cursors, and timers.
- `SDL3Image` / `SDLImage` — image loading, PNG/JPEG saving, memory loading, format detection, and texture loading.
- `SDL3TTF` / `SDLTTF` — font lifecycle, style/hinting/SDF/outline/kerning controls, text measurement and wrapping, and Solid/Shaded/Blended/LCD rendering.

The low-level modules take `VAR ok: BOOLEAN` where an SDL call can fail and return `NIL` for failed constructors. The high-level modules use `ASSERT` for failed operations and return non-`NIL` values on success.

`SDL3.Object` is an opaque resource handle. Windows, renderers, textures, surfaces, and fonts carry their ownership kind. The C layer registers GC finalizers as a safety net; explicit `Destroy`/`CloseFont` is the deterministic release path. Cleanup is idempotent.

## Nuklear compatibility

The SDL3 renderer path used by Nuklear is covered:

- window creation and resize events, `SDL_GetWindowFromEvent`
- `SDL_RenderGeometryRaw` with interleaved `[x, y, u, v, r, g, b, a]` vertices and 8/16/32-bit index packing (`SDL3.RenderGeometryRaw`, `SDL.RenderGeometryRaw`)
- clipping, viewport, blend modes, render scale, logical presentation, render targets, and texture rendering
- key/mouse/wheel/text input events, text-input start/stop/area, clipboard access, cursor visibility, and millisecond timers
- texture creation/update/blend/scale and software renderer/surface workflows

Raw C integration is available through `SDL3Interop.h` and `SDL3RawObject`, `SDL3RawHandle`, `SDL3RawCreateObject`, and `SDL3RawCreateObjectWithDestructor`. These are intended for a future Nuklear C adapter without changing the Oberon ownership model.

SDL main callbacks are not required: OBNC programs keep a normal `main`, and SDL is initialized through the binding.

## Ownership and errors

`SDL3.ErrorText(buffer)` returns the current SDL error string. High-level SDL operations use `ASSERT` for invalid arguments and failed calls. Constructors return objects only on success.

`Destroy` releases renderers, windows, textures, and surfaces. `SDLTTF.CloseFont` releases a font. Release resources in dependency order: textures and surfaces before their renderer, renderer before its window, font before `SDLTTF.Quit`, and all SDL resources before `SDL.Quit`. The GC finalizer is only a safety net.

## Building

Requirements: OBNC 0.17.x, a C compiler, and SDL3, SDL3_image, SDL3_ttf with development headers and `pkg-config` metadata.

```sh
make            # build libsdl3.a
make test       # run headless tests with the SDL dummy driver
make examples   # build examples/SDLDemo
make clean
```

Override the compiler or pkg-config command when needed:

```sh
make OBNC=/path/to/obnc CC=clang PKG_CONFIG=pkg-config
```

To link an application against the archive, put its object file before `libsdl3.a`, then add the OBNC runtime, the standard modules used by the application, SDL libraries, GC, and math:

```sh
cc -o app app.o libsdl3.a \
  /usr/local/lib/obnc/OBNC.o /usr/local/lib/obnc/Out.o \
  $(pkg-config --libs sdl3 sdl3-image sdl3-ttf) -lgc -lm
```

## Tests and example

`make test` runs:

- `LowLevel` — surfaces, pixel access, software renderer, state queries, geometry rendering with a pixel check, texture creation, events, and cleanup;
- `EventsTest` — synthetic key, text, mouse, wheel, and window events plus window/input state;
- `ImageTest` — PNG/JPEG save/load round trips and pixel preservation;
- `TTFTest` — font controls, measurement, wrapping, and render modes with DejaVu Sans.

`examples/SDLDemo` opens an interactive window, draws colored geometry and text rendered with SDL3_ttf, handles quit/close/key events, and exits on `Esc` or `Q`. Build it with `make examples` and start it from a graphical session:

```sh
./examples/SDLDemo
```

The headless tests do not require a display server; the demo does.

## Scope

This version covers the core SDL3 application and Nuklear path plus the SDL3_image and SDL3_ttf application slice. Audio, gamepad, haptic, camera, HID, dialogs, and other SDL subsystems are intentionally out of scope and can be added as separate modules without changing the current API.
