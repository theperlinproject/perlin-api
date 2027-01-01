# Perlin API revision 23

[Wire contract](../../api/graphics/68_rigging_emitters_projectiles.papi) · [Revision 22](REVISION22.md)

Revision 23 adds actor rigging and tinting, server-authoritative custom projectiles, transactional world editing with undo handles, atmosphere overrides, persistent 3D audio emitters, and in-world HUD waypoints.

## Actor rigging, tinting and scaling

- `ActorBoneOverrideSet` / `ActorBoneOverrideClear` override local translation, rotation, and scale on named actor bones.
- `ActorTintSet` applies RGBA multiply tint and emissive strength.
- `ActorScaleSet` sets non-uniform visual scale `(sx, sy, sz)`.

Requires `Control` permission.

## Server custom projectiles

- `ServerCustomProjectileSpawn` spawns a physics projectile with velocity, gravity, radius, bounce count, owner, tag, trail particle, and lifetime.
- `ServerCustomProjectileRemove` despawns an active projectile.
- `ProjectileHit` (event `120`) fires when a custom projectile hits a block or entity.

Requires `World` permission.

## Transactional world editing and blueprints

- `ServerVolumeFill` fills a `BlockVolume` (optionally filtering by `replaceOnly`) and returns an `undoHandle`.
- `ServerVolumeCopy` captures a volume into a reusable `blueprint` handle.
- `ServerVolumePaste` places a blueprint at an origin with optional `rotation` and `skipAir`, returning an `undoHandle`.
- `ServerVolumeUndo` reverts a previous fill or paste operation.

Requires `World` permission.

## Sky, fog and atmosphere

- `ClientAtmosphereSet` / `ClientAtmosphereClear` override sky gradient colors, fog range/color, sun color/size, star brightness, and cloud height.

Requires `Gpu` permission.

## Spatial audio emitters

- `AudioEmitterSet` / `AudioEmitterRemove` manage persistent looping or positional 3D emitters anchored to coordinates or an entity.

Requires `Control` permission.

## In-world HUD waypoints

- `ClientWaypointSet` / `ClientWaypointRemove` / `ClientWaypointClear` manage labeled, colored world-space HUD markers with optional distance readout and fade range.

Requires `Control` permission.
