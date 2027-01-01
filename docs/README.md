# Perlin API documentation

Start with a language below. See [Versioning](versioning.md) for compatibility.

## Start here

| Guide | What it covers |
| --- | --- |
| [Choose a language](languages.md) | Compare Lua, C++ and C by workload and workflow |
| [Lua scripting with Luau](luau.md) | Edit a script in game, reload on save and use the same API as WASM |
| [Getting started](getting-started.md) | Get the headers, write a first plugin, build it, run it |
| [Building plugins](building.md) | `build.sh`, `build.cmd`, Emscripten and wasi-sdk, plain C, your own CMake project, installing |
| [Plugins and the C++ API](cpp-api.md) | `perlin::Plugin`, typed events, commands, options, timers |
| [Manifest and permissions](manifest.md) | The JSON of a mod, permissions and approval, dependencies, the sandbox |
| [Settings](settings.md) | Declaring settings in the manifest and reading them in code |
| [Building real features](feature-guide.md) | Which calls build which feature |
| [Speed and platforms](performance.md) | Where plugins are compiled and where they are interpreted, and how to keep them fast |

## Reference

Download the **perlin-sdk** artifact from GitHub Actions or run `python3 codegen/generate.py` in the repository root. Both include the following generated pages.

| File | What it covers |
| --- | --- |
| `docs/OPERATIONS.md` | Operations by feature, permission and first revision |
| `docs/API.md` | Types, fields, events and operations |
| `docs/REVISIONS.md` | Changes in each release |
| `api/README.md` | Source files and declaration counts |

The [feature guide](feature-guide.md), [host limits](CLIENT-COVERAGE.md) and [revision notes](revisions/) are available directly in the repository.

## Client guides

| Guide | What it covers |
| --- | --- |
| [Using the game API](game-api.md) | `game::`, `act::`, `ui::`, `io::`, camera, motion, blocks |
| [Client hooks](hooks.md) | HUD, screens, entities, tooltips, messages between mods |
| [Graphics and input](graphics-and-input.md) | HUD drawing, your own renderer, Dear ImGui, raw input |
| [Retained graphics](revisions/REVISION5.md) | Layers that are sent once and then moved or hidden, batch calls, pack files |
| [Drawing with the GPU](gpu.md) | Your own shaders, buffers, textures, pipelines and compute |
| [Camera, block rendering and animation](camera-blocks-animation.md) | Freelook and freecam, x-ray, bone poses, emotes, animation packs |
| [Presentation and movement](presentation.md) | Terrain materials, world depth, widgets, hand and movement |
| [Lighting](revisions/REVISION7.md) | Fullbright, light rules for blocks, moving lights |
| [Effects, lights and camera paths](revisions/REVISION22.md) | Post effects, coloured lights, camera paths, audio filters, decals |
| [Rigging, atmosphere, emitters, waypoints](revisions/REVISION23.md) | Bones, tint and scale of actors, sky and fog, 3D sound, markers |
| [Packets, forms, input, items, chat, HUD, rendering](revisions/REVISION26.md) | The largest revision, made from the gaps that mod ports found |
| [Packet control](PACKETS.md) | Watch, hold, edit and release packets |
| [Network, audio and slots](live-features.md) | Sockets, audio streams, microphone, item info, slot overlays |
| [Subsystem extensions](EXTENSIONS.md) | Screen replacement, audio voices, in-memory packs, services, profiler |
| [Client automation](AUTOMATION.md) | Replays, local actors, running without a window |
| [Background callbacks](background.md) | Frames and tasks the game does not wait for |
| [Culling](revisions/REVISION27.md) | Leave out what is behind walls |
| [Performance control](revisions/REVISION28.md) | Chunk work, animation rates, memory |

## Server and content

| Guide | What it covers |
| --- | --- |
| [Content mods](content-mods.md) | A server mod and a client mod that belong together |
| [Items, blocks, machines, dimensions](revisions/REVISION10.md) | Registering content and generating it |
| [Mobs and projectiles](revisions/REVISION7.md#server-simulated-actors) | Spawn and control simulated actors |
| [World edits and recipes](revisions/REVISION8.md) | Regions, block transactions, recipes, mob traits |
| [Timers, data jobs, mob navigation](revisions/REVISION9.md) | Timers, compression, snapshots, mob equipment and effects |
| [Custom projectiles and undoable edits](revisions/REVISION23.md) | Projectiles with your own physics, fill, copy, paste, undo |

## Working on the API itself

| Guide | What it covers |
| --- | --- |
| [Versioning and compatibility](versioning.md) | How plugins and the API stay compatible |
| [Other languages](other-languages.md) | The wire contract for plugins that are not C++ |
| [Schema and code generation](schema-and-codegen.md) | The `.papi` schema and what is generated from it |
| [Contributing](contributing.md) | Repository layout, changing the API, tests |
| [Roadmap](EXPANSION_ROADMAP.md) | What is still open |
