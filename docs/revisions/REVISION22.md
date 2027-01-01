# Perlin API revision 22

[Wire contract](../../api/graphics/67_effects_lights_camera.papi) · [Revision 21](REVISION21.md)

Revision 22 pushes Perlin API into a full creative sandbox for modders across graphics, world queries, cinematics, audio DSP, VFX, and mod-to-mod communication. All additions are strictly additive and keep revisions 1–21 wire-compatible.

## Post-processing and dynamic lighting

- `PostEffectSet` / `PostEffectRemove` / `PostEffectList` manage ordered custom post-processing shader passes with per-pass intensity and float parameter lists.
- `DynamicLightSet` / `DynamicLightRemove` / `DynamicLightClear` let plugins place, animate, flicker, and clean up colored point lights in the world.

Requires `Gpu` permission for mutations.

## World raycasting, biomes and light sampling

- `ClientRaycast` casts an arbitrary ray from `(x, y, z)` along `(dx, dy, dz)` with configurable `maxDistance`, `includeEntities`, and `includeFluids`, returning block/entity hit details.
- `ClientBiomeGet` samples biome name, temperature, rainfall, water color, fog color, and sky color at `(x, y, z)`.
- `ClientLightSample` reads block and sky light levels at `(x, y, z)`.

Read-only queries require no extra permission.

## Camera paths and procedural shake

- `CameraPathPlay` plays a keyframed cinematic camera path with per-keyframe position, yaw/pitch/roll, FOV, and easing curve. Set `loop` to repeat or `relative` to offset from the player.
- `CameraPathStop` cancels a running camera path by handle.
- `CameraShake` triggers a decaying procedural camera shake.

Requires `Control` permission.

## Real-time audio DSP

- `AudioDspSet` applies low-pass/high-pass filters, reverb, echo, and pitch shift to any `AudioCategory` bus.
- `AudioDspClear` resets the DSP chain on that category.

Requires `Control` permission.

## Particle bursts and world decals

- `ParticleBurstSpawn` spawns colored, scaled particle bursts with velocity, spread, count, and lifetime.
- `WorldDecalSet` / `WorldDecalRemove` project textured decals onto block faces with rotation, alpha, and optional lifetime.

Requires `Gpu` permission.

## Mod-to-mod event bus

- `PluginBusPublish` broadcasts a namespaced binary message (`topic`, `payload`) to all subscribed plugins on the same host and returns the delivery count.
- `PluginBusSubscribe` opts in or out of a topic.
- `PluginBusMessage` (event `119`) delivers `{ sender, topic, payload }` to subscribers.
