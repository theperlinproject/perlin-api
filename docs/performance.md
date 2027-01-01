# Speed and platforms

For a [Lua script](luau.md), subscribe only to the events you need and keep repeated work out of the frame callback. The engine table and measurements below cover WASM. See [choosing a language](languages.md).

## Which engine runs a compiled plugin

| Platform | Engine | Modules |
| --- | --- | --- |
| Windows, Linux, macOS, 64-bit Android | Wasmtime, compiles to native code | 32-bit and 64-bit |
| iOS, Xbox, FreeBSD, NetBSD, OpenBSD, web, 32-bit Android | wasm3, an interpreter | 32-bit only |
| Dedicated server (Perlite) | wasm3 | 32-bit only |

**Ship a 32-bit module unless you only target the first row.** `build.sh` builds 64-bit modules by default; pass `--wasm32`.

The log says which engine loaded a plugin: `my_plugin: wasm32 on Wasmtime 48.0.12, api revision 28`.

## How much slower interpreting is

Measured on an Apple M4 with the engine versions Perlin uses. Each row is the best of five runs of the same 32-bit module.

| Work | Wasmtime | wasm3 | Factor |
| --- | --- | --- | --- |
| Integers and table lookups | 2.7 ms | 11.7 ms | 4 |
| Transforming points with a matrix | 3.0 ms | 17.4 ms | 6 |
| Building quads for text | 3.4 ms | 22.7 ms | 7 |
| 300,000 calls of an empty host function | 1.4 ms | 2.3 ms | 2 |

Phones and consoles are slower than this computer, so expect longer times there. The factor is what matters: test on an interpreted platform if your plugin computes a lot.

## Keep a plugin fast

* **Compile with `-O2` or `-O3`.** `build.sh` uses `-O2`. With `-Os` the text example took 36.6 ms on wasm3 instead of 22.7.
* **Subscribe only to what you need.** A plugin that has no handler for an event is not called.
* **Do not send what did not change.** `ctx.hud` and `gfx::Layer` compare for you. To move, fade or hide a layer, use [`GfxLayerConfigure`](revisions/REVISION5.md) or `LayerTransformSet` and leave its content alone.
* **Ask once per frame, not once per item.** `Entities`, `Region`, `BatchRead` and `BatchApply` return many things with one call.
* **Work on ticks when you can.** There are 20 ticks per second and often more than 100 frames.
* **Move heavy work off the frame.** [Background callbacks](background.md) do not hold up the game.
* **Let the host do it.** Data jobs compress and check data, `CullBoxesTest` tests thousands of boxes, compute shaders run on the GPU. All of them run at full speed on every platform.

## Measure

* F3+M shows the time of each plugin in the game.
* `PluginProfileEnable` counts events, host calls and bytes, `PluginProfileGet` reads them.
* `GpuProfileEnable` measures your GPU layers.

## Time limits

An event may compute for 250 ms before the plugin is stopped, some events for less, and an event that has not finished after 2 seconds stops it in any case. Time spent waiting for a busy processor does not count. The compiling engine can interrupt a plugin that never returns. The interpreter cannot, so a plugin stuck in a loop keeps one thread busy until the game closes.
