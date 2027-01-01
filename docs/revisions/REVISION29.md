# Perlin API revision 29

[Wire contract](../../api/content/79_springs_npcs_targets.papi)

Revision 29 adds 20 new operations (`0x9E00`–`0x9E13`), 8 structs, and 2 events (`112`–`113`) across client rendering, secondary-motion physics, server AI, trigger volumes, offscreen GPU targets, holograms, beams, and player cooldowns.

## Secondary-motion spring attachments (`Control`)
- `ActorSpringSet` / `ActorSpringRemove` / `ActorSpringClear` attach physics-driven spring meshes (capes, tails, charms, scarves) to actor bones with configurable stiffness, damping, gravity scale, and max angle.

## Server NPC AI behaviors (`World`)
- `ServerNpcBehaviorSet`, `ServerNpcMoveTo`, and `ServerNpcLookAt` give server mods high-level pathfinding, targeting, wander, and look-at control over entities.

## Trigger volumes (`World`)
- `ServerTriggerSet` / `ServerTriggerRemove` manage axis-aligned trigger boxes for portals, dungeons, and zones.
- `TriggerVolumeChanged` (event `112`) fires when an entity enters or exits a trigger volume.

## Offscreen GPU render targets (`Gpu`)
- `GpuTargetCreate` / `GpuTargetDestroy` / `GpuTargetCapture` allow plugins to allocate offscreen render targets (with optional depth) and capture rendered pixels.

## Floating world holograms (`Control`)
- `ClientHologramSet` / `ClientHologramRemove` / `ClientHologramClear` render crisp world-space text billboards with custom scale, colors, shadow, and maximum viewing distance.

## Procedural 3D beams and ropes (`Gpu`)
- `ClientBeamSet` / `ClientBeamRemove` / `ClientBeamClear` draw emissive lasers, lightning arcs, and sagging rope ribbons between two world points.

## Server cooldowns and status text (`Players`)
- `ServerCooldownSet` / `ServerCooldownGet` and `CooldownExpired` (event `113`) provide named per-player cooldown timers.
- `ServerStatusTextSet` displays timed status slots for a player.

## Using the client operations

Wasm and [Luau](../luau.md) use the same handlers. Each plugin owns its own IDs. Setting an existing ID updates that effect. Removing a missing ID returns `NotFound`. Disabling or reloading the plugin releases its effects and GPU resources.

### Label a point and draw a rope

Request `control` for labels and springs, and `gpu` for beams and targets in the [manifest](../manifest.md). A script can issue these calls once on connection. Replace the coordinates with a location near your player.

```luau
papi.on("Connected", function()
    assert(papi.ClientHologramSet({hologram = {
        id = "goal", text = "Meeting point", x = 4, y = 68, z = 8,
        color = 0xffffffff, backgroundColor = 0x99000000,
        scale = 1.5, maxDistance = 64, billboard = true, shadow = true,
    }}))
    assert(papi.ClientBeamSet({beam = {
        id = 1, x1 = 0, y1 = 67, z1 = 8, x2 = 4, y2 = 67, z2 = 8,
        width = 0.05, color = 0xffffcc44, emissive = 1,
        segments = 16, sag = 0.5, lifetimeMs = 5000,
    }}))
end)

papi.on("Disconnected", function()
    papi.ClientHologramClear()
    papi.ClientBeamClear()
end)
```

Colors are ARGB. The label stays visible up to `maxDistance` blocks. Zero removes the distance limit. A beam's width and midpoint sag are in blocks. Use one segment for a straight line and up to 256 for curves. Emissive values run from ambient lighting at 0 to full brightness at 1. A lifetime of zero keeps the beam until cleared. Timed effects pause with the local world.

### Attach a mesh

Submit geometry with `EntityMesh` and use the same plugin's mesh ID in `ActorSpringSet`. Keep the mesh's tick lease renewed while it should be visible. A spring replaces the ordinary attachment transform while active. The actor's animated bone provides the pivot. Actor 0 refers to the local player. Offsets are in blocks in bone space.

```luau
papi.ActorSpringSet({spring = {
    id = 7, actor = 0, meshId = "charm", bone = "head",
    stiffness = 30, damping = 6, gravityScale = 1, maxAngleDeg = 25,
    offsetY = 0.1,
}})
```

Increase stiffness for a faster return to rest. Increase damping to reduce oscillation. Use `ActorSpringRemove({id = 7})` for one spring or `ActorSpringClear({actor = 0})` for all your springs on that actor. Clear the original mesh separately with `EntityMeshClear` to stop drawing it altogether.

### Capture a render target

`GpuTargetCreate` takes a target with a name in `id`, dimensions in pixels, a numeric `GpuFormat` and `withDepth`. Format 0 defaults to RGBA8. Use the returned handle as the color texture ID in a [GPU pass](../gpu.md). With depth enabled, use handle + 1 as the D32f depth texture ID and clear depth at the start of the first pass. The color texture starts transparent black. The target has its own contents and does not automatically mirror the screen.

```luau
local target = assert(papi.GpuTargetCreate({target = {
    id = "preview", width = 256, height = 144,
    format = papi.Enum.GpuFormat.Rgba8, withDepth = true,
}}))
-- Submit your drawing commands before requesting the capture.
local function pollCapture()
    local result, status = papi.GpuTargetCapture({handle = target.handle})
    if not result and status == papi.Enum.Status.Unavailable then
        return nil
    end
    assert(result, tostring(status))
    return result.pixels
end
```

Call `pollCapture()` once per frame until it returns pixels. Polling while pending reuses the request. The renderer copies the image after overlay passes and returns tightly packed rows in the selected format. For RGBA8 the byte count is width × height × 4. Reading a completed result consumes it. A subsequent call starts a fresh capture. Release both textures with `papi.GpuTargetDestroy({handle = target.handle})`. Recreate resources after a GPU reset.

Each plugin can hold 32 targets within its normal GPU budget. Each side is limited to 8192 pixels or the device limit, whichever is smaller. A capture including its four-byte length prefix must fit in 32 MiB.
