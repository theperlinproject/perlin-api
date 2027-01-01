# Revision 4: client automation and local actors

Use `api/gameplay/53_replay_local_actors.papi` as the wire-contract source of truth. C/C++ generated bindings and the schema JSON are included. Check supported operations/revisions with the existing `api_info` and `capabilities` calls. Request the normal `Control` and `Files` permissions for replay operations, and `Control` for local actors. The host does not auto-approve mods in headless mode.

## Replay studio

```cpp
#include <perlin/perlin.hpp>
using namespace perlin;

// In a callback: enqueue the request; keep the ticket in plugin state.
abi::ReplayActionData open;
open.action = abi::ReplayAction::Open;
open.path = "clip.perlinreplay";
auto ticket = api::replay_submit(open);
// In a later callback: if (ticket) { auto result = api::replay_result(*ticket); ... }
```

The caller must wait for the open ticket's `done && success` before dependent operations. `ReplaySubmit` supports record start/stop, open/close, seek, transport (pause, base playback speed and camera mode), replacing all timeline tracks, saving the timeline into the replay archive, adding a marker, starting/cancelling an export. `ReplayStatus` includes recording duration/bytes/path/errors, replay time/duration/seek state and export frame counts and terminal status. All times are milliseconds; an export range of `startMs=-1,endMs=-1` uses the full replay. Camera keys carry position, yaw, pitch, roll, FOV and interpolation. Use camera mode `Keyframes` when evaluating camera track. `SetTimeline` is a full replacement; read and modify the existing track if preserving keys. Export completion is separate from ticket completion. `ReplayExportSettings` defaults to 1920x1080, 60 fps, 1x SSAA, hide HUD, default MP4/H.264 if container/codec are omitted; explicit PNG/builtin AVI can be used without FFmpeg. Paths are relative to the folder of replays. A plugin can open and write there and in its own folder, other places answer `Denied`. Replay I/O runs at render-frame boundaries, and the ticket queue is capped at 64. The most recent 512 completed results are retained. Do not block a WASM callback polling a ticket.

## Local resource-pack actors

```cpp
abi::LocalActorState a;
a.type = "example:studio_actor";
a.x = 10; a.y = 64; a.z = -5;
a.variant = 2;
a.variables.push_back({"variable.animation_speed", 1.25f});
auto id = api::local_actor_spawn(a);
if (id) {
    a.x += 5;
    api::local_actor_update({*id, a});
    // api::local_actor_remove(*id); when finished
}
```

The entity identifier must refer to an available client entity definition in installed or mounted resource packs. These actors are client-local render-only objects with distinct runtime IDs, not authoritative server entities or attack targets. They support full position/rotation, name tag, scale, variant, mark variant, color, ground flag, and named numeric Molang variables. Update replaces the entire state including the variables; omitted variables are removed. `local_actor_get` and `local_actor_list` return the calling plugin's actors. IDs are scoped to the client session and owners; a plugin cannot update another plugin's actors. Session changes, dimension changes, and plugin unload clean up local actors. The cap is 1024 per session and 128 Molang overrides per actor. Rendering depends on supported resource-pack definitions and Molang functionality. Replay-local actor records retain full state for snapshots and seek reconstruction; resource-pack definitions still need to be available on playback machines (the existing recorder embeds server packs, not every local/plugin asset).

Accepted `PacketInject` traffic now uses the recording tap before packet dropping/dispatch, preserving raw payloads during active recordings, including IDs normally excluded as transport/handshake traffic. Live server handshake traffic remains filtered. Reconstructing arbitrary injected packet effects that predate recording or were omitted by an existing generic state-cache snapshot is not guaranteed; the typed local actor path specifically retains actor state for snapshots and removal. Injection is still subject to existing packet/control permissions and size and packet-ID checks.

`client_headless()` indicates a windowless desktop client. Existing WASM plugin UI, input, control, resource, GPU, and world APIs continue to use the same host; native window-only operations may be unavailable or have no visible effect. Headless mode still needs a functioning graphics backend; it is not a renderer-free simulator. For CLI and MCP instructions see Perlin's `docs/HEADLESS.md`.
