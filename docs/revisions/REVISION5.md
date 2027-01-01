# Revision 5: retained graphics and expanded host access

Revision 5 adds 13 client operations, bringing the schema to 280 operations and 79 events across the client and server hosts. Existing operation numbers and wire formats remain compatible. Check `ApiInfo` and `Capabilities` before calling revision-5 operations on older clients. Replay, local actors and headless automation from revision 4 remain available; see [Client automation](../AUTOMATION.md).

## Retained graphics

Use a persistent `gfx::Layer` for static or partially animated UI. Submit the geometry once, then configure visibility, z-order, positive scale and translation without resending it. Keep the layer alive as long as you want it displayed.

```cpp
#include <perlin/perlin.hpp>
using namespace perlin;

// Keep this object as a member of your plugin.
gfx::Layer panel("panel", 10);

void build_panel() {
    panel.begin().batch(0, 0, 0, 800, 600)
         .rect(20, 20, 180, 80, gfx::rgba8(32, 32, 32, 220));
    (void)panel.submit();
}

void move_panel(float x, float y) {
    abi::GfxLayerConfig cfg;
    cfg.z = 10;
    cfg.translateX = x;
    cfg.translateY = y;
    (void)panel.configure(cfg);
}
```

* `GfxLayerGet`, `GfxLayerList`, `GfxUsageGet`: inspect your own layers, geometry versions, texture and geometry bytes, and accepted/unchanged submission counts.
* `GfxLayerPatchVertices` and `GfxLayerPatchCommands`: replace an existing consecutive range without retransmitting the full layer. The vertex/index/command counts cannot change via patches. Use `gfx::patch_vertices` and `gfx::patch_commands`, which accept spans of ABI vertices and commands. Invalid ranges or invalid resulting geometry are rejected without publishing a change. If mixing direct patches or direct clears with a cached `gfx::Layer`, call its `invalidate()` before the next full submission to ensure the cache is refreshed.
* `GfxLayerConfigure`: set `streaming = true` only for geometry that changes frequently; this opts into the frame mesh ring. Static geometry should retain the default `false`. Configuration is a full replacement of the layer's transform, visibility, streaming mode and z-order, not a partial merge.

The host renderer shares indexed geometry between a layer's commands, merges consecutive commands with identical texture and clip, and retains draw order. Same-sized retained meshes can update changed vertex/index spans rather than creating new meshes. Command-only changes with identical geometry do not require geometry uploads. A submitted layer must exist before it is configured or patched. Existing raw graphics wire format is unchanged. These optimizations do not imply that every draw will merge or that frame rate will improve by a particular amount.

## Batch calls

`BatchSupported` reports the operations available for batching. The typed C++ helpers are in `perlin/batch.hpp` (also included by `perlin/perlin.hpp`). For example:

```cpp
using namespace perlin;
void inspect() {
    auto response = batch::read({
        batch::request<Op::PlayerState>(),
        batch::request<Op::WorldState>(),
        batch::request<Op::GfxDisplay>()
    });
    if (response && response->results.size() == 3) {
        auto player = batch::decode<Op::PlayerState>(response->results[0]);
        auto world = batch::decode<Op::WorldState>(response->results[1]);
        auto display = batch::decode<Op::GfxDisplay>(response->results[2]);
        // Check each result before using it.
    }
}
```

`BatchRead` accepts up to 64 allowlisted reads, with a 1 MiB request and 4 MiB response limit. `BatchApply` accepts up to 64 allowlisted void mutations and an 8 MiB request limit. Apply operations execute in order, return individual statuses, and are not transactional. The host preflights the reply capacity before executing writes, so a too-small output buffer does not execute a mutation twice. Read results are not an atomic game-state snapshot. Each nested operation retains its original permission check; nested batches are not allowed. For operations with raw wire requests, construct `abi::HostBatchCall` with the operation ID and encoded request bytes rather than the typed helper.

## Mounted local pack assets

With the `Files` permission, `api::resource_layer_list()` enumerates mounted local pack layers (including their generation and index), `api::resource_layer_files(generation, index, directory, suffix)` lists direct child files (up to 4096), and `api::resource_layer_read(generation, index, path)` reads an asset (up to 1 MiB). Paths are pack-relative and use forward slashes. Re-enumerate if the stack changes. These operations are read-only and do not expose arbitrary filesystem paths, built-in assets or server resource packs.

## Process lifecycle

`api::client_exit()` requests orderly shutdown of the graphical or headless client with the `Control` permission. Combined with the revision-4 replay and control interfaces, a plugin can run its own test/export workflow and exit when finished. The call is queued to the main thread; its success indicates acceptance of the request, not completed process shutdown.
