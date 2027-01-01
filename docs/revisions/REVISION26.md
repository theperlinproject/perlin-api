# Perlin API revision 26

[Wire contract](../../api/) · [Revision 23](REVISION23.md)

Revision 26 fills the gaps that ports of existing Bedrock and Java mods ran into. It only adds; no earlier operation, event or type changes.

**A game that does not serve one of these operations yet answers `UnknownOp`, and never raises an event it does not have.** Check `game::capabilities()` or the result of the call, and keep a fallback.

## Shared rules

- Overrides belong to the plugin that set them and end when it stops.
- `ticks` is a lease. Renew it to hold the override; 0 keeps it until it is replaced or cleared, unless the operation says otherwise.
- `…Set` operations that take a list replace the previous list of the same plugin.
- GUI pixels are used for game UI, framebuffer pixels for gfx layers and pointers. Each field says which.
- Presentation overrides never change what the game or the server knows.

## Packets

| Need | Use |
| --- | --- |
| Decide about a packet before it is delivered | `PacketInterceptSet`, then the `PacketIntercept` event; cancel, `PacketInterceptReplace` or `PacketInterceptAppend` |
| Drop, delay, patch, duplicate or hold without a call per packet | `PacketRuleSet` |
| Work with a held queue in any order | `PacketHeldList`, `PacketHeldRead`, `PacketHeldReplace`, `PacketHeldRelease`, `PacketHeldFlush` |
| Read and build packets by field name | `PacketDecode`, `PacketEncode`, `PacketFieldsSet`, `PacketTypes` |
| Submit several packets at once | `PacketSendMany` |

Everything that changes traffic needs `Packets` and `Control`; reading and encoding need `Packets`. Unlike `PacketCapture`, tokens need not be resolved from the head, and rules run inside the client. Queues keep the limits of [packet control](../PACKETS.md): 2,048 packets and 8 MiB per plugin. A full queue passes packets through. Disconnecting discards every queue. When a rule or its plugin ends, what it still holds is delivered. Servers may reject changed or late traffic.

## Forms

`LocalFormShow` opens a plugin form in the screen that shows server forms: menu, message, custom or a chest grid. With `packLayout`, JSON UI of active packs lays it out. The answer arrives as `LocalFormAnswer`, and nothing is sent to the server. For forms of the server, `FormShown` announces them, `FormButtonsGet` adds button pictures to `ClientFormGet`, `FormTextSet` changes what is shown, and `ClientFormChoose` presses a button.

## Input

- `WheelInput`, `ScreenKey` and `ActionPressed` report input without grabbing the mouse or keyboard, and can be cancelled.
- `ActionConsume` keeps one native action from the game, such as drop for a locked slot.
- `MoveInputSet` replaces the movement input; `ScreenMovementSet` keeps movement keys alive in chosen screens.
- Gamepads, rumble, light bar, motion sensors, touch points and the on-screen keyboard have their own calls.

## Items and containers

`ItemDetailsGet` covers enchantments, contents, banner layers, bees, trims, book pages and tag counts; `ItemNbtGet` returns the raw tag. `PointerSlotGet` and `SlotRectsGet` locate slots. `BlockEntityDetailsGet` sets `itemsKnown` to false when the server has not sent the contents. `SlotLockSet` protects slots from the player. Tooltip calls style, replace and extend tooltips, including a slot grid for shulker previews.

## Chat and commands

Chat lines have stable ids. They can be edited, removed, clicked, and moved or faded one by one with `ChatLineStylesSet`, which is what an entrance animation needs. `ChatInputSet` never sends. `CommandArguments` and `CommandSuggest` complete arguments of commands registered by the plugin.

## HUD, drawing and screens

- `HudControlsSet` moves, scales, fades and hides controls by name, including those of server packs. `HudBarSet` and `HotbarViewSet` allow smooth bars and selection.
- `LayerBlurSet` blurs single rounded rectangles. `LayerBlendSet` adds invert, multiply and other modes. `LayerTransformSet` animates a retained layer without sending it again.
- `GameTextDraw` uses the font of the game, `ItemIconsDraw` its item renderer, and `DollSet` its player renderer.
- `ScreenTransitionSet` and `ScreenViewSet` animate native screens. `JsonUiPatch` lays JSON UI over the active packs.

## World rendering

Sky, liquids, foliage, ambient particles, fog density, colour grade and lightmap each have one call. `RenderSwitchesSet` leaves parts out of the picture; several plugins combine so that anything switched off stays off. `ActorMaterialSet`, `NameTagSet`, `WorldTextSet`, `WorldItemSet` and `GhostBlocksSet` add outlines, tags, holograms, items and block previews. `HandUsePoseSet` gives a sword its blocking pose.

## Actors, movement and feedback

`ActorHurt`, `ActorEffectStart` and `SoundStarting` run before the effect shows and can be cancelled. `ActorHistoryGet` returns positions as the server sent them. `MovementPredict` and `TrajectoryPredict` simulate without moving anything. `MovementRulesSet` changes client prediction; the edition of the connection cannot be overridden, and the server still decides.

## Packs, options and system

`OptionOverride` uses an option value without saving it, for example a volume multiplier. `ServerListSet`, `PackDetailsGet`, `PackFileRead`, `SkinImageGet`, `SystemInfoGet`, media control, narration and music complete the list.

## For host authors

Event ids are limited to 127 by the 128-bit subscription mask. After this revision 106 to 109 and 112 to 115 are free.
