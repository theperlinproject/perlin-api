# Roadmap

What is still open after revision 28. Nothing here is promised. [What each revision added](README.md#reference) lists what exists.

Most of the first roadmap is done: capabilities, background work, retained drawing, instancing and indirect draws, per-mod timings, region snapshots, replays with camera paths, mod channels, dependencies, host-managed updates and custom content.

## Open

| Area | Idea |
| --- | --- |
| Speed | Let the browser compile plugins in the web build, and find a faster engine for the consoles and phones that interpret them today. See [Speed and platforms](performance.md) |
| Rendering | More points in the frame for GPU layers |
| Content | Custom blocks with states and shapes, more than one custom dimension |
| Mobs | Goals and behaviours a plugin can define |
| Accessibility | Focus, navigation and spoken descriptions for interfaces drawn by plugins |
| Distribution | Finding and installing mods inside the game |
| Learning | More complete example mods |

## Rules for new operations

- Only add, never change. See [Versioning](versioning.md).
- Give every operation and event an `@doc` line, so the generated pages explain it.
- Limit sizes and counts, and check them in the host.
- Tie every override to the plugin that set it, and undo it when the plugin stops.
- Read from snapshots. Apply changes on the thread that owns them.
- Add the client or server side and a test together with the schema.
