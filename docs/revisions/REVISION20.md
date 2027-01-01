# Perlin API revision 20

[Schema](../../api/interface/65_bindings_widgets_assets.papi) · [Limits](../CLIENT-COVERAGE.md) · [Previous revision](REVISION19.md)

## Shared bindings

Select the same key on multiple rows in either controls screen. A ×2 badge means two rows share the input. Each action retains its own binding, so clearing or changing one row leaves the others in place. Shortcut modifiers and screen context still apply. Mutually exclusive actions can still take precedence within gameplay.

```cpp
#include <perlin/perlin.hpp>

bool bindJumpAndSprint() {
    return bool(perlin::api::client_bind_many(
        "key.keyboard.v", {"key.jump", "key.sprint"}));
}
```

ClientBindMany first validates the entire batch and then replaces only the listed device slots. ClientBoundActions returns the native action IDs sharing a canonical binding. Both require Control. Get canonical names from ClientBindings. ClientBind with an empty binding clears one slot. The host saves changes on the normal delay.

## Screens and actors

These calls require Control.

- WidgetThemeGet returns the emitted HUD or overlay theme. WidgetStylesSet replaces the caller's WidgetPatchesSet rules. Up to 128 rules target a theme or * and a nonempty widget ID. Empty strings and zero dimensions leave fields unchanged. Color accepts #RRGGBB or #RRGGBBAA. An empty list removes the caller's rules.
- FormFieldOptions reads choices, visibility, disabled state and placeholder for the zero-based native field index using the current form token.
- BookDraftRead returns the title and pages of the open editable book. BookSign validates the token and title and queues native signing. **Signing can permanently finalize a book.** Invoke it only when the user intends to publish. Successful queueing does not guarantee server acceptance.
- ActorVariablesSet replaces the caller's overrides for one runtime ID. Zero denotes the local player. Supply up to 64 unique lowercase numeric names without the v. prefix, for 1–200 host ticks. Zero ticks or an empty list clears the set. Entries expire on session or world changes and plugin unload. ActorVariablesGet reads the caller's overrides. Variables affect pose scripts that use them. ActorClipStop removes an exact animation and controller pair from local playback. A server can start it again.

## Assets and inventory

- RuntimeAssetsPatch and RuntimeAssetRead require Files. A patch contains writes and removes for the caller's in-memory layer. Duplicate paths, missing removals, traversal, overlapping operations or oversized layers fail without partial changes. The final layer is limited to 256 files and 8 MiB. Read at most 1 MiB per call with a byte offset. Other plugins' files remain private.
- RecipeInventoryMatch takes a ClientRecipes native index and zero-based ingredient cell. Results use hotbar slots 0–8 and main slots 9–35. A slot matching one cell does not establish that the complete recipe is craftable.

## Playback, world and services

- AudioVoiceInspect reports playback position and duration in seconds, volume, pitch, looping, pause, position, range and fade state for a voice owned by the caller. AudioListenerGet reads the current listener position and yaw.
- SceneStateGet reports the live world serial, local session, replay, initialization, embedded pause and in-game flags. WorldClockGet adds time availability, day, ticks, dimension transition, flat and hardcore flags, and weather targets. Check the timeKnown and totalKnown fields before using clock values.
- GpuFrameTrace shares the FrameTraceRead sequence and 256-frame history. Read with after zero and a limit from 1 to 256 to arm sampling, then poll after the newest sequence. GPU milliseconds are the latest available renderer measurement, which may lag. A negative value means unavailable.
- UpdateStatusGet reports support, current build, state, progress, latest version, manual status and pending installation. States in order from zero are disabled, checking, up to date, downloading, ready, available and failed. UpdateChoicesGet lists native choice IDs and labels. Neither call installs software.

## Test coverage

The isolated input test ran native InputManager and Input code with a test queue and stubbed options persistence. The full interface suite also contains a save and reload regression case. Separate harnesses used native handler code with substitute session, renderer, asset layer or logging dependencies. Full game builds, in-game book publication, live rendering, audio playback and device persistence were not verified here.
