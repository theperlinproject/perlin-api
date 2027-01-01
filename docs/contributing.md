# Changing Perlin API

## Add a feature

1. Find a related declaration in [api](../api/). Shared definitions are at the top level. Feature files live in [content](../api/content/), [gameplay](../api/gameplay/), [graphics](../api/graphics/), [interface](../api/interface/) and [services](../api/services/).
2. Add the declaration once. Keep existing IDs and layouts intact. Add `@hosts`, `@since`, `@doc` and any required permission. For a new revision, increment the version in [00_tags.papi](../api/00_tags.papi). The SDK constant follows it.
3. Implement the operation or raise the event in the appropriate client or server. The [host checks](../tools/check_api.py) can scan source directories with `--client` and `--server`.
4. Add a test. Commit the source changes. Actions builds the SDK, reference and optional JSON export. Generated files are ignored by Git.

## Local checks

```sh
cmake -S . -B build -DPERLIN_API_BUILD_LUAU=ON -DPERLIN_API_BUILD_HOST=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Both runtime options are off by default. Omit them to test only the SDK. Python 3 runs the generator without third-party packages. Use `python3 codegen/generate.py` for a full refresh and `--check` to detect stale output.

## Release compatibility

The checks compare the live schema directly with compressed historical snapshots. Freeze a shipped revision with `python3 tools/check_compat.py --update`. Commit the new snapshot under [api/baselines](../api/baselines/). Existing baselines are immutable. See [versioning](versioning.md).

## Where code belongs

- [SDK](../sdk/perlin/) holds public C++ helpers. Runtime internals live in [detail/runtime](../sdk/perlin/detail/runtime/).
- [Host](../host/) runs plugins. Luau uses the same host call handler and event IDs as WASM.
- [Generator backends](../codegen/perlin_codegen/backends/) turn validated declarations into language bindings, tables and reference pages.
- [CMake](../cmake/) separates the SDK, plugin builds and optional runtimes. Register tests in [tests/CMakeLists.txt](../tests/CMakeLists.txt).
