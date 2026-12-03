# Subsystem extensions (included in revision 5)

The complete revision **5** SDK includes these extensions from the earlier expanded revision-4 client. Their original wire IDs, payloads, permission checks and `@since(4)` metadata are preserved. Use `Capabilities` to detect individual operations, including when running on an older or incomplete build that reports revision 4 or 5. See `API.md` for every generated request/response type, `AUTOMATION.md` for replay and actor automation, and `REVISION5.md` for retained graphics and batching.

## Rendering and resources

`PostEffect` is now backed by the native post-processing path, rather than being declared-only. Query `PostEffectAvailable` first. Submit `PostEffectData` with `enabled=true`, `ticks=0` for a persistent effect, or a positive duration in 20 Hz ticks. Brightness, contrast, saturation, gamma, RGB tint, vignette, blur, grayscale and inversion are supported. Disable the effect explicitly or unload the plugin. Lexicographically first plugin name wins when effects overlap. Java shader chains and unsupported graphics backends return unavailable; arbitrary world render-graph insertion is not provided by this operation. The existing GPU API continues to support custom shaders, resources, pipelines, drawing, compute and supported pass locations.

```cpp
if (auto supported = perlin::api::post_effect_available(); supported && *supported) {
    perlin::abi::PostEffectData fx;
    fx.enabled = true;
    fx.ticks = 0;
    fx.saturation = 0.8f;
    fx.vignette = 0.3f;
    perlin::api::post_effect(fx);
}
```

`RuntimeAssetsReplace` atomically replaces a plugin-owned in-memory resource layer. Supply pack-relative paths such as `textures/ui/example.png` with encoded bytes. Paths are case-sensitive and must not contain absolute paths, backslashes, empty/dot segments, traversal or control characters. Each layer has a 256-file, 8 MiB limit, with 64 MiB across plugins. An empty list removes it; changes are reflected by the resource reload on the main thread. These layers have priority over mounted local packs, in plugin-name order, and are removed on unload. `RuntimeAssetsList` lists the caller's paths. The Files permission is required. This is a TexturePack override, not a universal virtual filesystem for all sound, server pack, and executable loaders. Do not resubmit unchanged assets every frame.

## Actor and world controls

`LocalActorMove`, `LocalActorVariableSet` and `LocalActorVariableRemove` update owned local actors without resending their entire resource-pack state from WASM. They use the same recording-aware update path as `LocalActorUpdate`. Compose behavior controllers in plugin tick callbacks. This is not arbitrary ECS registration or a replacement for server-side AI.

`VirtualSectionSet` creates or updates an owned client-only chunk section in an offline level. The request includes section coordinates, active-palette runtime IDs, 4096 indices ordered YZX, optional 4096 liquid indices, and optional 4096 biome bytes. Only newly created chunks may be owned; existing preview chunks and another plugin's chunks cannot be overwritten. The limit is 64 chunks per plugin, 256 total. `VirtualChunkRemove` removes an owned chunk. The world and chunk incarnation guard prevents cleanup from removing a replacement chunk. Both operations require Control and return Unavailable when a live server session is attached. This is a procedural preview/sandbox tool, not authoritative world generation.

## UI replacement

Use `ScreenReplace` with a `ScreenRoute`, subscribe to the cancellable `ScreenReplaceFrame` event, submit `screen:` prefixed plugin layers, and cancel the event only when the replacement is ready. The event carries GUI size and scaled mouse coordinates. A handler that does not cancel lets the native screen run normally; holding Escape also gives the native screen control. Replacement is exclusive per native screen route, and the registration is released on unload. Existing input events and custom screens remain available. `ScreenCloseCustom` closes only the calling plugin's screen. This replaces open screen update/render, not arbitrary native widget internals; use existing slot, tooltip and screen hooks for supported widget behavior.

## Audio

`AudioVoiceStart` accepts finite PCM16LE samples (8-96 kHz, mono or stereo, maximum 2 MiB) and returns a voice ID. Set category, volume, pitch, loop, position and audible range. `AudioVoiceUpdate`, `AudioVoiceSeek`, `AudioVoiceStop`, and `AudioVoiceList` only operate on the caller's voices. Up to 16 owned voices may be active per plugin. The audio device must be open. For continuously generated audio, use the existing audio stream API. `AudioMixerGet` exposes effective category gains and device status. `AudioMixerSet` with Control permission sets ten category multipliers in AudioCategory order, 0 to 1, or clears them with an empty list. The multipliers combine with the user's gains and those of other plugins. Voices and gain contributions are cleaned up on unload. Native arbitrary DSP callbacks are not exposed.

## Services and development

Publish `PluginService` with a name, version, ModSend channel and description; discover providers using `ServiceList`, with an empty name listing all. Check the returned version before sending directed `ModSend` messages to that provider and channel. Advertisements are per-loaded-instance, at most 32 per provider; they disappear on unload. This is service discovery and messaging, not automatic dependency loading or synchronous RPC.

```cpp
perlin::api::service_publish({"example.renderer", 1, "render", "Renderer extension"});
perlin::api::plugin_profile_enable(true);
// Do work, then inspect the counters.
auto p = perlin::api::plugin_profile_get();
perlin::api::plugin_profile_enable(false);
```

Profiling is disabled by default. Counters cover completed event wall time, maximum event time, guest-to-host call counts, timings, and request/response bytes. `PluginProfileReset` clears counters. The existing manager already watches plugin files for reloads. `PluginReloadSelf` (Control permission) queues a reload after a callback returns and rejects calls during initial load. This is not an interactive WASM debugger.

## Capability boundaries

The existing packet, socket, gameplay input, local block editing, camera, shader, GPU, and UI hooks remain available. Plugins remain permissioned WASM modules. Network protocol and server-authoritative gameplay cannot be arbitrarily replaced through these local operations. Capability presence does not guarantee that a particular renderer, device, world or session supports an operation; handle status codes.
