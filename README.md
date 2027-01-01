# Perlin API

Use **Lua** for small mods you can edit while playing. Use **C++ or C compiled to WebAssembly** for larger plugins and performance-sensitive work. All three use one [API schema](api/).

| I want to | Start here |
| --- | --- |
| Choose a language | [Lua for small scripts, C++ or C for compiled plugins](docs/languages.md) |
| Edit a mod while playing | [Luau guide](docs/luau.md) · [Coordinates example](examples/luau/Coordinates.luau) |
| Build a WebAssembly mod | [C++ quickstart](docs/getting-started.md) · [Build tools](docs/building.md) · [Examples](examples/) |
| Find a call or event | [Feature guide](docs/feature-guide.md) · [Reference](docs/README.md#reference) |
| Change the API | [Contributing](docs/contributing.md) · [Schema syntax](docs/schema-and-codegen.md) |

## Try Lua with Luau

Save this as `mods/hello.luau` in a Luau-enabled Perlin client.

```luau
papi.on("Connected", function()
    papi.Toast({text = "Connected", ms = 3000})
end)
```

Open **Mods** to edit, reload or disable it. You can also use an external editor with **Hot Reload On Save** enabled.

## Get the SDK

GitHub Actions builds **perlin-sdk** with ready-to-use headers, Luau definitions, examples and the reference. **perlin-schema** contains an optional JSON export for developers writing language bindings.

For a source checkout, CMake and the plugin build scripts generate the headers with Python 3. Run `python3 codegen/generate.py` once before using a raw include path. Link CMake targets to `perlin::api` or include `<perlin/perlin.hpp>` with `sdk/` on the include path.

## Repository map

| Folder | Purpose |
| --- | --- |
| [api](api/) | Editable declarations grouped by feature and frozen compatibility snapshots |
| [sdk](sdk/) | Public headers for compiled mods |
| [host](host/) | Plugin execution, sandboxing and dispatch |
| [codegen](codegen/) | One parser and the output generators |
| [cmake](cmake/) · [tools](tools/) · [tests](tests/) | Build integration, checks and tests |
| [docs](docs/) · [examples](examples/) | Guides and working mods |
