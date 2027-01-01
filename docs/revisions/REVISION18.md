# Revision 18 client operations

Use the matching [schema](../../api/interface/63_forms_books_benchmarks.papi) and [generated call reference](../README.md#reference). Read [what plugins cannot do](../CLIENT-COVERAGE.md) for the limits.

| Operation | ID | Additional permission |
| --- | --- | --- |
| `TouchLayoutGet` | 0x9500 | None |
| `TouchLayoutSet` | 0x9501 | Control |
| `InventoryReceipts` | 0x9502 | None |
| `RecipeInspect` | 0x9503 | None |
| `FormValues` | 0x9504 | Control |
| `FormEditField` | 0x9505 | Control |
| `FormSubmit` | 0x9506 | Control |
| `FormPress` | 0x9507 | Control |
| `BookEditState` | 0x9508 | Control |
| `BookPageSet` | 0x9509 | Control |
| `BookSave` | 0x950A | Control |
| `BookStep` | 0x950B | Control |
| `FrameTraceRead` | 0x950C | None |
| `BenchmarkStart` | 0x950D | Control |
| `BenchmarkGet` | 0x950E | None |
| `LocalWorldStatus` | 0x950F | None |
| `LocalWorldPause` | 0x9510 | Control |
| `LocalWorldCommand` | 0x9511 | Control |
| `InstalledPacks` | 0x9512 | Files |
| `PackStackSet` | 0x9513 | Files, Control |
| `ActorClips` | 0x9514 | None |
| `ActorClipPlay` | 0x9515 | Control |
| `AudioDeviceGet` | 0x9516 | None |
| `AudioPlaying` | 0x9517 | None |
| `AudioVoiceFade` | 0x9518 | None |
| `AudioVoicePause` | 0x9519 | None |
| `WidgetTreeGet` | 0x951A | Control |
| `MolangEvaluate` | 0x951B | Control |
| `GpuLayerOrder` | 0x951C | Gpu |

## Calling conventions

- Use the native index from ClientRecipes for RecipeInspect. Empty cells have no choices. Bedrock reports one unit per occupied recipe cell. InventoryReceipts reads up to 128 server replies after a sequence number. Start at zero on each connection. A sequence gap indicates overwritten replies.
- Fetch a current ClientFormGet token. FormValues indexes the native element list, including headings. FormEditField uses text for input, enabled for toggles, number for sliders and index for choices. Submit regular custom forms with FormSubmit. DDUI changes send immediately. FormPress activates a visible enabled DDUI button.
- BookEditState identifies the open editable draft. Set pages by zero-based index, append at the current count, step by +1 or -1, then queue BookSave. Saving uses the usual client flow. Signing remains manual.
- WidgetTreeGet returns up to 512 nodes per call in depth-first order. Parent indices count from the beginning of the whole tree. Use a single frame when paging dynamic scenes.
- TouchLayoutSet replaces the override set. Coordinates are normalized from 0 to 1, with -1 for automatic placement. Scale ranges from 0.4 to 2.5. Valid names are jump, sneak, attack, use, sprint, pause, chat, f5, f3, tab, f1, inventory and stick.
- InstalledPacks lists local directories and zip or mcpack files. PackStackSet replaces the ordered stack with up to 128 unique installed names. Pass an empty list to clear it.
- ActorClips reads the server animation list for a runtime ID. ActorClipPlay uses that playback path locally. MolangEvaluate creates a fresh seeded numeric scope. For example, pass input x with value 3, expression `v.y = v.x * 2; return v.y;` and output name y. Both results should be 6.
- GpuLayerOrder assigns consecutive z values starting at firstZ for up to 16 distinct layers in one stage. All layers must belong to the caller. Voice pause and fade also require ownership. Fade targets range from 0 to 1 over up to 600 seconds.
- Call FrameTraceRead with after zero and limit 1–256 to arm sampling, then poll with the last sequence. Each read renews capture for 256 frames. Unmeasured stages have no valid timings. Stage arrays follow the returned names.
- BenchmarkStart queues a named scene at the menu on singleplayer builds. Recording lasts 1–300 seconds with 0–120 seconds of warmup, distance 2–128 and up to 10,000 actors. BenchmarkGet phases are idle (0), joining (1), warmup (2), recording (3) and done (4). Read FPS and percentile statistics at completion.
- LocalWorldPause uses a temporary pause of 0–200 ticks at 50 ms each. Zero releases the plugin pause. The pause menu still applies. LocalWorldCommand submits one command under the local player's permissions. Acceptance of a request does not establish server success.
