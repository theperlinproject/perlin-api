# Client access in revision 17

Build the plugin against the included SDK and the game against the same schema. C++ imports use perlin::api from perlin/perlin.hpp. The generated [reference](../README.md#reference) has the C wire declarations. Existing packet controls remain available in [revision 16](../PACKETS.md). See [what plugins cannot do](../CLIENT-COVERAGE.md).

## Examples

```cpp
#include <perlin/perlin.hpp>

bool chooseFirstButton() {
    auto form = perlin::api::client_form_get();
    if (!form || form->ddui || form->rows.empty() || !form->rows.front().selectable)
        return false;
    return bool(perlin::api::client_form_choose(form->token, 0));
}

bool equipFirstChestItem() {
    auto window = perlin::api::client_container_get();
    if (!window || window->busy || window->chestItems.empty() || window->chestItems.front().Empty())
        return false;
    return bool(perlin::api::client_hotbar_key(73, 0));
}
```

## Conventions

- Slots 0–8 are the hotbar and 9–35 the main inventory. Armor starts at 36, offhand is 40, personal crafting starts at 41, output is 45, cursor is 46, workbench starts at 47, mount at 56 and chest at 73. Only address slots returned by the current view. Read again after a transaction. Success for queued actions means the native action was submitted. The server may reject it.
- Use recipe side 2 for personal crafting or 3 at a workbench. Pass a craftable recipe's index to fill. Creative take modes are 0 for stack, 1 for one and 2 for quick move. Requests require creative mode.
- Form rows are zero based, including any nonselectable rows. Use the returned token for a single choice while the same form is open. The UI processes it after its normal input delay. A replacement form clears pending input. Typed values and editable book drafts are excluded.
- Bind with the serialized name from client_bindings, such as key.keyboard.w. Empty clears a binding. Wheel pages are 0–19 with slots 0–7. Binding, emote wheel and option edits use the normal delayed save.
- Pack edits use the active manifest ID. Variant selection uses the folder string. Field kinds are 0 label, 1 slider, 2 toggle, 3 dropdown and 4 multiselect. Send the matching number, boolean or list of option names. Failed saves leave live choices unchanged. Reset applies to the entire named pack.
- Prefer polling large responses only when the relevant UI is active. Use the standard capabilities query to detect support. Session-specific operations can return Unavailable outside a world, during replay or on unsupported editions.

## New operations

| Operation | Wire ID | Permission |
| --- | --- | --- |
| ClientSessionGet | 0x9400 | None |
| ClientWaypoints | 0x9401 | None |
| ClientCommandResult | 0x9402 | None |
| ClientMapRead | 0x9403 | None |
| ClientMapRequest | 0x9404 | Control |
| ClientChunkStatus | 0x9405 | None |
| ClientHeldState | 0x9406 | None |
| ClientContainerGet | 0x9407 | None |
| ClientRecipes | 0x9408 | None |
| ClientCreativeList | 0x9409 | None |
| ClientFillRecipe | 0x940A | Control |
| ClientHotbarKey | 0x940B | Control |
| ClientSwapOffhand | 0x940C | Control |
| ClientSpread | 0x940D | Control |
| ClientDropSlot | 0x940E | Control |
| ClientDropCursor | 0x940F | Control |
| ClientOpenMount | 0x9410 | Control |
| ClientCreativeClone | 0x9411 | Control |
| ClientCreativeTake | 0x9412 | Control |
| ClientReleaseItem | 0x9413 | Control |
| ClientLeaveVehicle | 0x9414 | Control |
| ClientStopSleeping | 0x9415 | Control |
| ClientPickBlock | 0x9416 | Control |
| ClientPickEntity | 0x9417 | Control |
| ClientOpenHeldBook | 0x9418 | Control |
| ClientSignWrite | 0x9419 | Control |
| ClientBindings | 0x941A | None |
| ClientBind | 0x941B | Control |
| ClientEmotes | 0x941C | None |
| ClientEmotePlay | 0x941D | Control |
| ClientEmoteAssign | 0x941E | Control |
| ClientAnimationGet | 0x941F | None |
| ClientPackOptionsGet | 0x9420 | None |
| ClientSubpackSet | 0x9421 | Control |
| ClientPackFieldSet | 0x9422 | Control |
| ClientPackReset | 0x9423 | Control |
| ClientFormGet | 0x9424 | Control |
| ClientFormChoose | 0x9425 | Control |
| ClientBookGet | 0x9426 | Control |

## Added OptionGet and OptionSet keys

`centerCursor`, `mouseWheelHotbar`, `clouds`, `nametagBackground`, `nametagShadow`, `customSkies`, `bedrockAnimations`, `shadowEntities`, `jumpTilt`, `cullInnerLeaves`, `forceUnicode`, `packParticles`, `skins3d`, `paperDoll`, `paperDollAlways`, `padInvertY`, `padVibration`, `touchDpad`, `touchAutoSprint`, `touchFloatingStick`, `touchDebugButtons`, `touchLeftHanded`, `touchInvertY`, `touchCircle`, `hudPreferences.showFps`, `hudPreferences.highContrast`, `hudPreferences.textBackground`, `hudPreferences.reduceMotion`, `sound.directional`, `sound.subtitles`, `sound.muteUnfocused`, `chat.bottom`, `hand.show`, `hand.viewBobbing`, `hand.bobCamera`, `hand.bobHand`, `hand.swing`, `hand.equipAnimation`, `hand.sway`, `hand.leftHanded`, `hand.showOffhand`, `hand.bedrockRig`, `hand.attachables`, `zoom.resetOnPress`, `zoom.cinematic`, `zoom.scaleSensitivity`, `hudPreferences.notificationSeconds`, `hudPreferences.opacity`, `hudPreferences.backgroundOpacity`, `upscaleSharpness`, `renderResolution`, `backgroundFps`, `upscaleTargetFps`, `shadowDistance`, `shadowQuality`, `particleAmount`, `glintSpeed`, `glintStrength`, `bloom`, `chat.textOpacity`, `chat.backgroundOpacity`, `chat.lineSpacing`, `sound.master`, `sound.music`, `sound.record`, `sound.weather`, `sound.block`, `sound.hostile`, `sound.neutral`, `sound.player`, `sound.ambient`, `sound.voice`, `paperDollScale`, `chat.scale`, `chat.width`, `chat.focusedHeight`, `chat.unfocusedHeight`, `hand.bobStrength`, `hand.swingSpeed`, `hand.scale`, `hand.armScale`, `hand.itemScale`, `padSensitivity`, `touchSensitivity`, `zoom.inSeconds`, `zoom.outSeconds`, `zoom.smoothing`, `zoom.scrollStep`, `zoom.level`, `padDeadzone`, `touchScale`, `touchOpacity`, `touchCircleSize`, `touchHoldDelay`, `touchDpadGap`, `attackIndicator`
