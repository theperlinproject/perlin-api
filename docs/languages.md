# Lua or WebAssembly?

**Start with Lua for small client mods. Choose C++ compiled to WebAssembly for a large plugin with demanding work or an existing C++ codebase.** C is available if you prefer a smaller, lower-level interface.

Perlin runs Lua scripts with **Luau**. You save a text file and Perlin handles compilation in memory. **WebAssembly (WASM)** is the file format produced when you build a plugin written in C or C++.

| What you want to build | Start with | Why |
| --- | --- | --- |
| A key that reads coordinates, an accessibility reminder or a chat filter | [Lua](luau.md) | Most of the time the script is idle. You can change the behavior while playing. |
| A small HUD, a custom command or a prototype | [Lua](luau.md) | A single file is enough. No compiler setup, including on mobile. |
| A minimap processing thousands of cells, entity culling or a mesh generator | [C++ → WASM](getting-started.md) | Typed buffers, reusable storage and batching help with large workloads. |
| A plugin with multiple modules, shared game logic and a test suite | [C++ → WASM](cpp-api.md) | Use classes, typed events, reusable libraries and compiler checks. |
| A dedicated Perlite server plugin | [C++ or C → WASM](content-mods.md) | This Luau integration runs in the client. Perlite uses wasm32. |
| An existing C library or a binding for another language | [C → WASM](other-languages.md) | The C header exposes the wire format and generated calls directly. |

## What changes when you switch?

For a coordinates shortcut, Lua calls `papi.PlayerState()` and reads `player.x`. A C++ plugin can use `game::player()` and `game::position(*player)`. Both ask the host for player state. C++ adds convenience helpers and static types. Lua uses the names and fields from the schema.

| Workflow | Lua or Luau | C or C++ |
| --- | --- | --- |
| Install | Copy a `.lua` or `.luau` file into `mods/` | Build and install a `.wasm` module |
| Iterate | Save in game or in an external editor | Rebuild the module and replace it |
| Debug | Read the script error and line number in Mods | Start with compiler diagnostics, then check the host log |
| Permissions | Same manifest and approval rules | Same manifest and approval rules |

## When is a rewrite worth it?

Consider a HUD that shows the nearest player. If a script requests every entity every frame, most of its time might go into collecting the data and turning it into tables. Read a smaller set on a tick, cache the result and draw the cached label. Check frame times again on the device you care about.

If the remaining cost comes from your own per-entity calculations, benchmark that part in C++ with reusable buffers. If most time goes into a host call or GPU work, changing languages alone may have little effect. WASM engines also vary by platform. See [performance](performance.md) before choosing a build target.

You can keep the mod ID, manifest and settings when porting. Move the old entry file out of `mods/` before installing the replacement so the client sees one entry point for that ID.
