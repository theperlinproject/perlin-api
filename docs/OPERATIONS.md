# Operations by area

Generated from `api/*.papi` by `codegen/generate.py`. Edit the schema, not this file.

Revision 28 has 697 operations and 119 events: 594 operations and 91 events on the client, 137 operations and 41 events on the server. Some are on both. The [reference](API.md) has the request and response of each one.

`Since` is the revision that added the operation. A game with an older revision answers `UnknownOp`, see [Versioning](versioning.md).

## Client

### Client: action (17)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `AttackEntity` | 1 | Control | Attack an entity |
| `BreakBlock` | 1 | Control | Break a block, or start mining it in survival |
| `ClientLeaveVehicle` | 17 | Control | Leave the vehicle |
| `ClientOpenHeldBook` | 17 | Control | Open the held book |
| `ClientPickBlock` | 17 | Control | Pick a block, like the middle mouse button |
| `ClientPickEntity` | 17 | Control | Pick an entity, like the middle mouse button |
| `ClientReleaseItem` | 17 | Control | Let go of the item in use, such as a drawn bow |
| `ClientSignWrite` | 17 | Control | Write a side of a sign |
| `ClientStopSleeping` | 17 | Control | Leave the bed |
| `Disconnect` | 1 | Control | Leave the world or server |
| `InteractEntity` | 1 | Control | Interact with an entity |
| `Jump` | 1 | Control | Jump once |
| `Look` | 1 | Control | Turn the player to a yaw and pitch |
| `Respawn` | 1 | Control | Respawn after death |
| `SwingArm` | 1 | Control | Swing the main hand |
| `UseItem` | 1 | Control | Use the held item |
| `UseOnBlock` | 1 | Control | Use the held item on a block face |

### Client: actors (20)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ActorBoneOverrideClear` | 23 | Control | Clear bone transform overrides on an actor |
| `ActorBoneOverrideSet` | 23 | Control | Override local bone transforms on a rendered actor |
| `ActorClipPlay` | 18 | Control | Play an animation on an actor, on this client |
| `ActorClipStop` | 20 | Control | Stop an animation on an actor, on this client |
| `ActorClips` | 18 | - | Animations the server plays on an actor |
| `ActorScaleSet` | 23 | Control | Set non-uniform visual scale on an actor |
| `ActorTintSet` | 23 | Control | Set RGBA multiply tint and emissive strength on an actor |
| `ActorVariablesGet` | 20 | Control | Overrides of an actor |
| `ActorVariablesSet` | 20 | Control | Override numeric animation variables of an actor for some ticks |
| `ActorWatchGet` | 21 | Control | Latest values of the watched variables |
| `ActorWatchSet` | 21 | Control | Choose an actor and the animation variables to watch |
| `LocalActorGet` | 4 | Control | State of a local actor |
| `LocalActorList` | 4 | Control | Local actors of the plugin |
| `LocalActorMove` | 4 | Control | Move a local actor |
| `LocalActorRemove` | 4 | Control | Remove a local actor |
| `LocalActorSpawn` | 4 | Control | Spawn an actor that exists on this client only |
| `LocalActorUpdate` | 4 | Control | Replace the state of a local actor |
| `LocalActorVariableRemove` | 4 | Control | Remove an animation variable of a local actor |
| `LocalActorVariableSet` | 4 | Control | Set an animation variable of a local actor |
| `MolangEvaluate` | 18 | Control | Evaluate a numeric expression in a fresh scope and return named variable values. |

### Client: audio (36)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `AmbientSound` | 1 | - | Start or stop a looping sound |
| `AudioDeviceGet` | 18 | - | State, sample rate and channels of the audio device |
| `AudioDspClear` | 22 | Control | Clear real-time DSP effects from an audio category bus |
| `AudioDspSet` | 22 | Control | Apply real-time DSP effects to an audio category bus |
| `AudioEmitterRemove` | 23 | Control | Remove a persistent 3D spatial audio emitter |
| `AudioEmitterSet` | 23 | Control | Create or update a persistent 3D spatial audio emitter |
| `AudioListenerGet` | 20 | - | Position and yaw of the listener |
| `AudioMixerGet` | 4 | - | Effective gains in AudioCategory order; includes plugin mixer multipliers |
| `AudioMixerSet` | 4 | Control | Ten per-category gain multipliers from 0 to 1, multiplied with user settings and other plugins; empty clears own contribution |
| `AudioPlaying` | 18 | - | Whether a sound plays |
| `AudioStreamClose` | 1 | - | Close a stream |
| `AudioStreamOpen` | 1 | - | Open a stream of 16-bit PCM |
| `AudioStreamUpdate` | 1 | - | Change the volume or position of a stream |
| `AudioStreamWrite` | 1 | - | Add samples to a stream |
| `AudioVoiceFade` | 18 | - | Fade one voice owned by the calling plugin |
| `AudioVoiceInspect` | 20 | - | Position, duration and settings of a voice |
| `AudioVoiceList` | 4 | - | Voices of the plugin |
| `AudioVoicePause` | 18 | - | Pause or resume one voice owned by the calling plugin |
| `AudioVoiceSeek` | 4 | - | Jump to a time of a voice |
| `AudioVoiceStart` | 4 | - | Start owned, finite PCM16LE sample, up to 2 MiB. Supports looping, spatialization and category mixer routing |
| `AudioVoiceStop` | 4 | - | Stop a voice |
| `AudioVoiceUpdate` | 4 | - | Change volume, pitch, pause and position of a voice |
| `MediaControl` | 26 | Control | Play, pause, skip or seek the music of the system |
| `MediaCoverGet` | 26 | Control | Cover of the music playing on the system |
| `MediaStateGet` | 26 | Control | Player of the operating system. Needs Control because it tells what the user listens to |
| `MicList` | 1 | Microphone | Input devices |
| `MicStart` | 1 | Microphone | Start recording from the microphone |
| `MicState` | 1 | Microphone | Whether the microphone records, and from which device |
| `MicStop` | 1 | Microphone | Stop recording |
| `MixerMonitorRead` | 21 | Control | Recent mixed stereo output |
| `MusicControl` | 26 | Control | Play a music definition of the game. Empty stops the music; hold keeps the game from starting its own |
| `MusicStateGet` | 26 | - | Music of the game playing now |
| `NarratorSay` | 26 | - | Say a text with the narrator |
| `PlaySound` | 1 | - | Play a sound, in the world or without a position |
| `SoundStartingEdit` | 26 | - | Inside SoundStarting: change this one sound. An empty name keeps it |
| `SoundStop` | 1 | - | Stop a sound by name |

### Client: camera (11)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `CameraControl` | 1 | Control | Roll, shift and turn the picture or change the field of view for some ticks |
| `CameraDetach` | 2 | Control | freelook and freecam |
| `CameraDetachGet` | 2 | - | the detach in effect, mode Attached when none |
| `CameraPathPlay` | 22 | Control | Play a keyframed cinematic camera path |
| `CameraPathStop` | 22 | Control | Stop an active camera path |
| `CameraShake` | 22 | Control | Trigger a procedural decaying camera shake |
| `CameraState` | 1 | - | Eye position, angles, field of view and matrices of the camera |
| `CyclePerspective` | 1 | - | Go to the next perspective |
| `PerspectiveGet` | 1 | - | First person, third person back or front |
| `PerspectiveSet` | 1 | - | Change the perspective |
| `WorldToScreen` | 1 | - | GUI position of a point in the world |

### Client: chat (19)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `Chat` | 1 | Control | Send a chat message |
| `ChatHistory` | 1 | - | Latest chat lines |
| `ChatInputGet` | 26 | Control | Text, caret and selection of the chat input |
| `ChatInputSet` | 26 | Control | With open the chat screen opens. The text is not sent. caret counts bytes |
| `ChatLineEdit` | 26 | Control | Change a shown line in place |
| `ChatLineRemove` | 26 | Control | Empty clears the chat |
| `ChatLineStylesSet` | 26 | - | Move, fade and scale single lines, for entrance animations. Replaces the previous list |
| `ChatLinesGet` | 26 | - | Newest first, with stable ids |
| `ChatScrollSet` | 26 | - | Scroll the chat |
| `ChatShow` | 26 | - | Local line of up to 64 parts that can be clicked and hovered |
| `ChatSuggestionsSet` | 26 | - | Offer completions for the text after replaceFrom while the chat is open |
| `ChatViewGet` | 26 | - | Position, size and scroll of the chat |
| `Command` | 1 | Control | Run a command as the player |
| `CommandArguments` | 26 | - | Arguments of a command this plugin registered, for highlighting and completion |
| `CommandRegister` | 1 | - | Add a command of the plugin |
| `CommandSuggestReply` | 26 | - | Answer a CommandSuggest event |
| `CommandUnregister` | 1 | - | Remove a command of the plugin |
| `LocalMessage` | 1 | - | Show a chat line on this client only |
| `ServerCommands` | 1 | - | Names of the commands of the server |

### Client: content (1)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ContentList` | 3 | - | server: everything registered; client: what the server announced |

### Client: core (23)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ApiInfo` | 1 | - | Major version, revision and oldest revision of the host, and the revision the plugin was built with |
| `BatchApply` | 5 | - | At most 64 allowlisted void operations, 8 MiB request. Ordered, non-transactional, each retains its permission and status. No side effects if output buffer is too small |
| `BatchRead` | 5 | - | At most 64 allowlisted read-only calls, 1 MiB request, 4 MiB response; each retains its own permission and status |
| `BatchSupported` | 5 | - | Operations BatchRead and BatchApply accept |
| `BenchmarkGet` | 18 | - | Progress and frame rates of the benchmark |
| `BenchmarkPresets` | 19 | - | Scenes BenchmarkStart accepts |
| `BenchmarkStart` | 18 | Control | Start a benchmark scene |
| `Capabilities` | 1 | - | Ids of every operation this host serves |
| `ClientEventTrace` | 21 | Control | Recent events the plugin received |
| `ClientExit` | 5 | Control | Request orderly process shutdown on the main thread, including headless sessions |
| `ClientHeadless` | 4 | - | Whether the client runs without a window |
| `ClientPerformanceGet` | 6 | - | Read effective FPS cap and renderer plus configured graphics and pacing policy. Frame time is estimated from sampled FPS, not an individual GPU timestamp |
| `Clock` | 1 | - | Wall clock in milliseconds since 1970 |
| `FrameTraceRead` | 18 | - | Last 256 completed frames with exclusive stage timings when available |
| `GameRuntimeGet` | 19 | - | Phase of the client and Android power information |
| `Log` | 1 | - | Write a line to the log of the game or server |
| `MemoryTrim` | 28 | Control | Return free memory to the system. Takes some milliseconds, so use it on a loading screen. At most once in 10 seconds, else Unavailable |
| `Meta` | 1 | - | Game version, platform, the plugin's name and permissions, and the current tick |
| `PluginBusPublish` | 22 | - | Broadcast a namespaced message to subscribed plugins |
| `PluginBusSubscribe` | 22 | - | Subscribe or unsubscribe from a namespaced mod-to-mod bus topic |
| `SystemInfoGet` | 26 | - | System, processor, memory and graphics load |
| `UpdateChoicesGet` | 20 | - | Releases the updater offers |
| `UpdateStatusGet` | 20 | - | State of the updater of the game |

### Client: entity (10)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ActorCritShow` | 26 | - | Particles of a critical or enchanted hit |
| `ActorDetailsGet` | 26 | - | Health, effects, size, vehicle and state of an actor |
| `ActorHistoryGet` | 26 | - | Positions the server sent, newest first, before interpolation |
| `ActorHurtShow` | 26 | - | Play the hurt flash. Nothing is sent and health stays |
| `ActorItemDetails` | 26 | - | Everything known about an item an actor wears or holds |
| `Entities` | 1 | - | Entities around the player, nearest first |
| `EntityById` | 1 | - | Everything known about one entity |
| `PlayerList` | 1 | - | Players of the tab list |
| `SkinDetailsGet` | 26 | - | Model, cape and size of a player's skin |
| `SkinImageGet` | 26 | - | Pixels of a skin or cape |

### Client: gfx (25)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `FontGlyphsGet` | 26 | - | Glyphs and line height of a font |
| `FontLoad` | 26 | - | TrueType font of the plugin's folder for GameTextRun; fonts with PostScript outlines (.otf) are refused |
| `FrameCapture` | 26 | Gpu | Copy a coming frame; the FrameCaptured event brings it. Zero size keeps the framebuffer size |
| `GameTextDraw` | 26 | - | Text with formatting codes in the font of the game, in GUI pixels. An empty list clears it |
| `GameTextMeasure` | 26 | - | Size of texts in the font of the game |
| `GfxClear` | 1 | - | Remove a layer |
| `GfxDisplay` | 1 | - | Framebuffer size, GUI scale and mouse |
| `GfxImageLoad` | 1 | - | Pixels of an image of the active resource packs |
| `GfxLayerConfigure` | 5 | - | Change existing layer visibility, order, positive scale and translation without resending geometry; streaming opts into frame-ring meshes |
| `GfxLayerGet` | 5 | - | Settings and size of a gfx layer |
| `GfxLayerList` | 5 | - | Gfx layers of the plugin |
| `GfxLayerPatchCommands` | 5 | - | Replace some commands of a layer |
| `GfxLayerPatchVertices` | 5 | - | Replace some vertices of a layer |
| `GfxSubmit` | 1 | - | Replace a layer of textured triangles |
| `GfxTextureCreate` | 1 | - | Create a texture from RGBA pixels |
| `GfxTextureDestroy` | 1 | - | Free a texture |
| `GfxTextureUpdate` | 1 | - | Replace a rectangle of a texture |
| `GfxUsageGet` | 5 | - | Layers, textures and memory the plugin uses |
| `ItemIconsDraw` | 26 | - | Items as the game draws them, 3D blocks and glint included, in GUI pixels. An empty list clears them |
| `LayerBlendSet` | 26 | - | Choose how a layer mixes with the picture |
| `LayerBlurSet` | 26 | - | Blur what lies below the layer inside these rectangles, before the layer is drawn. Regions are framebuffer pixels, also for a ui layer |
| `LayerClipSet` | 26 | - | Rounded clip of a gfx or ui layer. Zero width removes it |
| `LayerTransformSet` | 26 | - | Move, scale, turn or fade a retained layer without sending it again |
| `NativeInfo` | 1 | Native | Graphics API, adapter, window and device handles as numbers |
| `PackTextureUse` | 26 | - | Texture of the active packs as a gfx texture. It follows pack changes |

### Client: gpu (23)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `GpuBufferCreate` | 1 | Gpu | Create a buffer |
| `GpuBufferRead` | 1 | Gpu | the contents arrive as a GpuReadback event |
| `GpuBufferWrite` | 1 | Gpu | Write to a buffer |
| `GpuBufferWriteBatch` | 8 | Gpu | Validate every range and handle before queuing any writes in order. At most 256 writes and 8 MiB per call |
| `GpuComputePipelineCreate` | 1 | Gpu | Create a compute pipeline |
| `GpuDestroy` | 1 | Gpu | Free a resource |
| `GpuErrors` | 1 | Gpu | problems the renderer found in this plugin's resources and streams, oldest first; reading clears them |
| `GpuHiddenLayers` | 19 | Gpu | Hidden GPU layers of the plugin |
| `GpuInfo` | 1 | - | Graphics API, adapter, formats and limits |
| `GpuLayerClear` | 1 | Gpu | Remove a layer |
| `GpuLayerMove` | 19 | Gpu | Change the stage and order of a GPU layer |
| `GpuLayerOrder` | 18 | Gpu | Atomically reorder up to 16 of the caller's layers in a single render stage. |
| `GpuLayerVisibility` | 19 | Gpu | Show or hide GPU layers without sending them again |
| `GpuLayersGet` | 8 | Gpu | GPU layers of the plugin |
| `GpuPackLoad` | 1 | Gpu | Load a pack of compiled shaders |
| `GpuPipelineCreate` | 1 | Gpu | Create a graphics pipeline |
| `GpuProfileEnable` | 8 | Gpu | Enable or disable own layer CPU recording and supported GPU timestamp profiling. Resets counters; opt-in |
| `GpuProfileGet` | 8 | Gpu | Counters and timings of the plugin's GPU layers |
| `GpuResourcesGet` | 8 | Gpu | Resources and estimated memory of the plugin |
| `GpuSamplerCreate` | 1 | Gpu | Create a sampler |
| `GpuSubmit` | 1 | Gpu | Replace a layer with a stream of commands |
| `GpuTextureCreate` | 1 | Gpu | Create a texture or a target that follows the window size |
| `GpuTextureWrite` | 1 | Gpu | Write a rectangle of a texture |

### Client: hud (4)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `BossbarList` | 1 | - | Visible boss bars |
| `ScoreboardGet` | 1 | - | Sidebar title, order and rows |
| `SlotOverlay` | 1 | - | Draw a text, a tint and a bar over a hotbar slot |
| `SlotOverlayClear` | 1 | - | Remove a slot overlay |

### Client: input (29)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ActionConsume` | 26 | Control | Keep an action from the game while the lease lasts, in play and in screens; 0 ends it |
| `ActionPress` | 26 | Control | Hold a native action by name for a number of ticks |
| `ClientAlternatesGet` | 21 | Control | Extra bindings of an action |
| `ClientAlternatesSet` | 21 | Control | Replace the extra bindings of an action |
| `ClientBind` | 17 | Control | Persist a native binding. Empty clears the selected device slot |
| `ClientBindMany` | 20 | Control | Bind one input to several actions |
| `ClientBindings` | 17 | - | Every action with its bindings |
| `ClientBoundActions` | 20 | Control | Actions an input is bound to |
| `CursorSet` | 26 | Control | arrow, text, hand, move, resize_h, resize_v, wait; empty gives it back to the game |
| `GamepadLight` | 26 | - | The default colour returns when the plugin stops |
| `GamepadList` | 26 | - | Connected gamepads |
| `GamepadRumble` | 26 | - | Rumble a gamepad |
| `InputActions` | 1 | - | Names of the actions of the game |
| `InputDown` | 1 | - | Whether an action or key is held |
| `InputGrab` | 1 | Control | Take the mouse or keyboard from the game |
| `InputOverride` | 1 | Control | Hold movement and use inputs for a number of ticks |
| `KeyRegister` | 1 | - | Add a key bind the player can change |
| `KeyRegisterEx` | 1 | - | Add a key bind with modifiers and a context |
| `KeyboardShow` | 26 | - | On-screen keyboard and text input for a field of the plugin at this framebuffer rectangle. The plugin must hold the keyboard, and text arrives as its text input |
| `KeyboardStateGet` | 26 | - | State and height of the on-screen keyboard |
| `MotionSensorGet` | 26 | - | Radians per second and metres per second squared, from the gamepad in use or the device |
| `MousePosition` | 1 | - | Cursor in GUI pixels and whether the game holds it |
| `MoveInputGet` | 26 | - | What the devices ask for, before MoveInputSet |
| `MoveInputSet` | 26 | Control | Replace the movement input before the movement step. Collision and speed rules stay those of the server |
| `PointerMove` | 26 | Control | Framebuffer pixels, while a screen is open |
| `ScreenMovementSet` | 26 | Control | Movement keys keep working while one of these screens is open and no text field has the focus |
| `TouchLayoutGet` | 18 | - | Position and size of the touch controls |
| `TouchLayoutSet` | 18 | Control | Replace layout atomically. Empty restores defaults |
| `TouchPointsGet` | 26 | - | Fingers on the screen |

### Client: inventory (34)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ClientContainerGet` | 17 | - | Craft slots start at 41, output 45, workbench 47, horse 56, chest 73 |
| `ClientCreativeClone` | 17 | Control | Copy a stack to the cursor in creative mode |
| `ClientCreativeList` | 17 | - | Page size 1 to 256 |
| `ClientCreativeTake` | 17 | Control | Take an entry of the creative inventory |
| `ClientDropCursor` | 17 | Control | Drop one item or the whole stack of the cursor |
| `ClientDropSlot` | 17 | Control | Drop one item or the whole stack of a slot |
| `ClientFillRecipe` | 17 | Control | Lay out a recipe in the crafting grid |
| `ClientHotbarKey` | 17 | Control | Swap a slot with a hotbar slot, like a number key |
| `ClientOpenMount` | 17 | Control | Open the inventory of the ridden animal |
| `ClientRecipes` | 17 | - | Crafting side 2 or 3 |
| `ClientSpread` | 17 | Control | Spread the cursor stack over slots, like dragging |
| `ClientSwapOffhand` | 17 | Control | Uses native inventory actions. Slot -1 on SwapOffhand means the selected item |
| `Inventory` | 1 | - | Inventory slots, armor, offhand, cursor and the selected hotbar slot |
| `InventoryClick` | 1 | Control | Click a slot, with the right button or shift if asked |
| `InventoryClose` | 1 | Control | Close the open inventory or container |
| `InventoryDrop` | 1 | Control | Drop items of the held stack |
| `InventoryOpen` | 1 | Control | Open the inventory |
| `InventoryReceipts` | 18 | - | Up to 128 recent wire acknowledgements in this session |
| `InventorySelect` | 1 | Control | Select a hotbar slot |
| `InventorySwap` | 1 | Control | Swap two slots |
| `ItemDetailsGet` | 26 | - | Everything known about the item of a slot |
| `ItemInfo` | 1 | - | Display name, maximum stack size and durability of an item |
| `ItemNames` | 1 | - | Names of the items the connected server defines |
| `ItemNbtGet` | 26 | - | Raw tag as network little endian NBT, or as JSON text |
| `ItemTraitsGet` | 26 | - | Tool, armor, attack, use and food values of an item |
| `LastContainerGet` | 26 | - | Contents of the container, or of the ender chest, opened last in this session |
| `PointerSlotGet` | 26 | - | Slot under the pointer |
| `RecipeBookGet` | 26 | - | State of the recipe book |
| `RecipeBookSet` | 26 | Control | Open or filter the recipe book |
| `RecipeInspect` | 18 | - | Native recipe index from ClientRecipes |
| `RecipeInventoryMatch` | 20 | - | Inventory slots that fit a cell of a recipe |
| `SlotLockSet` | 26 | Control | The player cannot move, drop or swap these slots. Replaces the previous list |
| `SlotMoveMany` | 26 | Control | Queue swaps between slot addresses through native inventory actions |
| `SlotRectsGet` | 26 | - | Every item slot of the open screen |

### Client: mods (24)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `AsyncFramesSet` | 10 | - | Run Frame without waiting on the rendering thread. Snapshot reads and retained UI/gfx submissions only. Missed frames accumulate dt. |
| `AsyncTaskCancel` | 10 | - | Remove a queued AsyncTask before it starts. |
| `AsyncTaskSubmit` | 10 | - | Queue an AsyncTask callback for arbitrary guest computation. Up to 16 queued tasks per plugin, nonzero unique queued ID, 64 KiB input each. |
| `DataJobCancel` | 9 | - | Cancel queued work immediately or discard the result of an executing bounded codec operation |
| `DataJobGet` | 9 | - | Read own status or completed result without consuming it |
| `DataJobList` | 9 | - | Data jobs of the plugin |
| `DataJobRelease` | 9 | - | Discard own job and result; running work cannot publish into a reused ID |
| `DataJobSubmit` | 9 | - | Run bounded zlib compression/decompression or CRC32 on a host worker. 4 MiB input, 8 MiB output, four retained jobs per plugin. Caller supplies a nonzero ID |
| `IconSet` | 1 | - | Use an image as the icon of the plugin in the Mods screen |
| `ModChannelSend` | 3 | - | to the client mods of a player (server) or to the server mods (client), over the game connection |
| `ModList` | 1 | - | Installed mods with version, author, permissions and priority |
| `ModSend` | 1 | - | Send a message to another mod or to all of them |
| `PluginProfileEnable` | 4 | - | Enable opt-in profiling; disabled by default to minimize hot-path overhead |
| `PluginProfileGet` | 4 | - | This instance's completed event wall time and guest-to-host call counters, in nanoseconds |
| `PluginProfileReset` | 4 | - | Clear the counters of the profiler |
| `PluginReloadSelf` | 4 | Control | Queue own reload for the next manager scan; never unload inside a guest callback |
| `RemoteApiGet` | 8 | - | Advertised Perlite server capabilities for this connection. Not an authorization grant |
| `ServiceList` | 4 | - | Services other plugins offer |
| `ServicePublish` | 4 | - | Advertise a versioned local service; use directed ModSend on its channel. Registration is scoped to this loaded plugin instance |
| `ServiceRemove` | 4 | - | Stop offering a service |
| `TimerAcknowledge` | 9 | - | Consume due occurrences; one-shot is removed. Repeat timers keep their original phase |
| `TimerCancel` | 9 | - | Cancel a timer |
| `TimerList` | 9 | - | Read timer state and due occurrences without consuming them. Poll on Tick or Frame |
| `TimerSet` | 9 | - | Create or replace own monotonic timer. Delay at most 7 days, repeating period 10 ms to 7 days or 0 for one shot. No guest callback from a worker |

### Client: network (33)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ConnectionStats` | 1 | - | Server address, round trip time and traffic of the connection |
| `HttpRequest` | 1 | Network | the answer arrives as the HttpResponse event with the same id |
| `PacketCapture` | 16 | Packets, Control | Lease exclusive capture of listed play packets for 1 to 200 ticks. Zero clears this plugin's queue and rules. |
| `PacketCounters` | 1 | - | How many packets of each id have arrived |
| `PacketDecode` | 26 | Packets | Read a packet of the connected protocol version by field names |
| `PacketDrop` | 1 | Packets, Control | Drop packets by id for some ticks |
| `PacketEncode` | 26 | Packets | Build a packet of the connected protocol version. Fields left out keep their wire default |
| `PacketFieldsSet` | 26 | Packets | Change only the listed fields of an existing body |
| `PacketHeldFlush` | 26 | Packets, Control | Oldest first. count 0 means all; empty rule means every rule |
| `PacketHeldList` | 26 | Packets, Control | Packets a rule holds |
| `PacketHeldRead` | 26 | Packets, Control | Id and body of a held packet |
| `PacketHeldRelease` | 26 | Packets, Control | Deliver or discard held packets in the given order; any token of the queue is allowed |
| `PacketHeldReplace` | 26 | Packets, Control | Change a held packet. It stays in the queue |
| `PacketInject` | 1 | Packets, Control | Handle a packet as if the server had sent it |
| `PacketInterceptAppend` | 26 | Packets, Control | Inside PacketIntercept: deliver another packet of the same direction right before or after it |
| `PacketInterceptReplace` | 26 | Packets, Control | Inside PacketIntercept: deliver this in place of the original |
| `PacketInterceptSet` | 26 | Packets, Control | Choose the play packets that raise PacketIntercept. Empty lists stop it |
| `PacketName` | 1 | - | Name of a packet id |
| `PacketPeek` | 16 | Packets, Control | Inspect the oldest captured packet without removing it. Token zero means empty. |
| `PacketResolve` | 16 | Packets, Control | Consume the head token once. Action 0 discards, 1 releases unchanged, 2 replaces ID and body. Direction is preserved. |
| `PacketRuleList` | 26 | Packets | Packet rules of the plugin |
| `PacketRuleRemove` | 26 | Packets, Control | Empty id removes all of this plugin. flush delivers queued packets, otherwise they are discarded |
| `PacketRuleSet` | 26 | Packets, Control | Create or replace a rule that runs in the client without a call per packet. At most 64 per plugin |
| `PacketSend` | 1 | Packets | Send a raw packet to the server |
| `PacketSendMany` | 26 | Packets | Send or, with outgoing false and Control, inject up to 256 packets in one flush. The arguments of all are checked before the first is submitted |
| `PacketTypes` | 26 | - | Packets of the connected protocol version |
| `ServerConnect` | 1 | Control | Join a server |
| `ServerListGet` | 26 | Control | Saved servers |
| `ServerListSet` | 26 | Control | Add, change or remove a saved server |
| `ServerPing` | 1 | Network | request id; the answer arrives as the ServerPing event |
| `SocketClose` | 1 | Sockets | Close a socket |
| `SocketOpen` | 1 | Sockets | the result arrives as the SocketOpen or SocketClose event with the same id |
| `SocketSend` | 1 | Sockets | Send data on a socket |

### Client: options (9)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ClientPackFieldSet` | 17 | Control | Write the field matching the manifest kind |
| `ClientPackOptionsGet` | 17 | - | Active pack manifest options and selected subpacks |
| `ClientPackReset` | 17 | Control | Restore the selected pack defaults |
| `ClientSubpackSet` | 17 | Control | Select a declared subpack by folder |
| `OptionGet` | 1 | - | Read an option of the game |
| `OptionInfoGet` | 26 | - | Every option with its type, range and value |
| `OptionOverride` | 26 | Control | Use another value without saving it. Empty value ends it. Covers volumes, skins3d and FOV |
| `OptionSet` | 1 | Control | Change an option of the game |
| `Options` | 1 | - | every option as one JSON object |

### Client: player (17)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ClientEmoteAssign` | 17 | Control | Zero based wheel and slot. Empty clears the slot |
| `ClientEmotePlay` | 17 | Control | Start a catalog emote when supported |
| `ClientEmotes` | 17 | - | Emotes of the player and the emote wheel |
| `ClientHeldState` | 17 | - | Cooldown and charge of the held item, and its level of one enchantment |
| `ClientMovementTune` | 10 | Control | Bedrock local prediction only. Ground gravity, jump and movement multipliers 0..4; disabled removes override. Servers can correct movement. |
| `InteractionStateGet` | 26 | - | Cooldowns, reach and item use of the player |
| `ItemCooldownGet` | 26 | - | Cooldown of an item |
| `MovementPredict` | 26 | - | Simulate the coming steps without moving the player |
| `MovementRulesGet` | 26 | - | Speeds, gravity and other values of the movement prediction |
| `MovementRulesSet` | 26 | Control | Change values of the movement prediction for some ticks |
| `PlayerEffects` | 1 | - | Active status effects of the local player |
| `PlayerLook` | 1 | - | Yaw and pitch of the local player |
| `PlayerModelPose` | 1 | Control | Rotate the model of the local player for some ticks |
| `PlayerMotion` | 1 | Control | Set or add to the velocity of the local player |
| `PlayerSetLook` | 1 | Control | Turn the player toward a direction |
| `PlayerState` | 1 | - | Position, velocity, look, flags, health, hunger, experience and dimension of the local player |
| `PlayerTeleport` | 1 | Control | Move the local player |

### Client: render (95)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ActorArmorSet` | 26 | - | Hide or fade worn armor |
| `ActorCapeSet` | 26 | - | Show a cape or elytra texture on a player |
| `ActorFilterSet` | 26 | - | Not drawn; they still exist and can be hit |
| `ActorMaterialClear` | 26 | - | Remove an actor material |
| `ActorMaterialSet` | 26 | - | Outline, tint, retexture or fade an actor |
| `ActorRatesSet` | 28 | - | Build the poses of actors less often. They still move smoothly. The lowest matching rate counts, the local player is left alone. Replaces the previous list |
| `ActorWorkGet` | 28 | - | How many actor poses were built or kept |
| `AmbientDustSet` | 26 | - | Add drifting particles around the player |
| `AnimationStyleSet` | 2 | - | Choose the Java or Bedrock animations |
| `BlockHighlightSet` | 26 | - | Outline loaded blocks by name; the client keeps the list current. Empty names removes it |
| `BlockOutline` | 1 | - | Colour or hide the outline of the targeted block |
| `BlockRemapClear` | 2 | - | Remove a set of block rules |
| `BlockRemapSet` | 2 | - | Draw blocks as other blocks, or hide them |
| `BlockRemapState` | 2 | - | How many block states are hidden or replaced |
| `BlockTintSet` | 26 | - | Colour multiplied with blocks by name, custom blocks included. Replaces the previous list |
| `ChunkRebuild` | 28 | Control | Queue a new mesh for loaded columns in view distance; others are ignored. The old mesh stays until the new one is ready |
| `ChunkTuneSet` | 28 | Control | Pace of meshing and uploads. Shown columns around the player are never held back, so block changes there appear at once. The defaults clear it |
| `ChunkWorkGet` | 28 | - | Chunk columns waiting, being meshed and being uploaded |
| `ClientAnimationGet` | 17 | - | Animation set in use |
| `ClientAtmosphereClear` | 23 | Gpu | Clear client atmosphere overrides |
| `ClientAtmosphereSet` | 23 | Gpu | Override client sky, fog, sun, star, and cloud rendering |
| `ClientBlockLightingReplace` | 7 | Control | Replace your exact-name block light rules atomically, including real client light propagation. Empty restores defaults. At most 256 per plugin; conflicts resolved by lexically first plugin name per field |
| `ClientFullbrightSet` | 7 | Control | Force both light channels to 15 in terrain and actors and use a white lightmap; client visual only, not server lighting. Shadows and arbitrary shader-authored lighting remain independent. Released on plugin unload |
| `ClientLightingGet` | 7 | - | Fullbright state and light rules of the plugin |
| `ClientPointLightsGet` | 7 | - | Point lights of the plugin |
| `ClientPointLightsReplace` | 7 | Control | Replace own position-specific moving lights in the current world and dimension. Up to 32 per plugin, nearest lights share the renderer budget. Local visual only; cleared on unload or world change |
| `ClientPrecipitation` | 25 | - | Override client-side precipitation type and intensity regardless of biome. Existing ClientWeather remains unchanged. |
| `ClientTime` | 1 | - | Show another time of day on this client |
| `ClientWeather` | 1 | - | Show other weather on this client |
| `ColorGradeSet` | 26 | - | Grade the colours of the world |
| `CullActorsGet` | 27 | - | Nearest first, without the local player |
| `CullActorsSet` | 27 | - | Leave actors out of the picture, shadows included. They still move, are heard and can be hit. Replaces the previous list |
| `CullBlockEntitiesGet` | 27 | - | Chests, signs, heads and others with a renderer of their own, nearest first |
| `CullBlockEntitiesSet` | 27 | - | Replaces the previous list |
| `CullBoxesTest` | 27 | - | Occlusion asks whether full opaque blocks hide every tested point of the box from the camera. A box around the camera is visible |
| `CullSectionsGet` | 27 | - | Meshed terrain sections, nearest first |
| `CullSectionsSet` | 27 | - | Leave terrain sections out of the picture. Collision and actors stay. Replaces the previous list |
| `CullStatsGet` | 27 | - | How many actors, block entities and sections are drawn and hidden |
| `CullViewGet` | 27 | - | Camera position, frustum planes and render distance |
| `DollClear` | 26 | - | Remove a player doll |
| `DollSet` | 26 | - | Draw an actor into a rectangle of the screen. At most 16 per plugin |
| `DynamicLightClear` | 22 | Gpu | Clear all plugin-owned dynamic lights |
| `DynamicLightRemove` | 22 | Gpu | Remove a dynamic light by id |
| `DynamicLightSet` | 22 | Gpu | Create or update a plugin-owned dynamic colored point light |
| `EntityBonePose` | 2 | - | Rotate, move and scale bones of an entity for some ticks |
| `EntityBonePoseClear` | 2 | - | Remove a bone pose |
| `EntityMesh` | 1 | - | Attach triangles to an entity, such as a cape or a hat |
| `EntityMeshClear` | 1 | - | Remove a mesh from an entity |
| `EntityRenderOverride` | 1 | - | Hide, scale, tint, retexture or rename an entity or a type of entity |
| `FogDensitySet` | 26 | - | Multiply the fog of the game; height adds ground fog up to that level, 0 adds none |
| `FogSet` | 1 | - | Override the distance and colour of the fog |
| `FogStateGet` | 26 | - | Fog of the last frame before overrides of plugins |
| `FoliageStyleSet` | 26 | - | Style leaves and plants |
| `FrameLimit` | 1 | - | Limit the frame rate, also while the window is in the background |
| `FramePolicyGet` | 19 | - | Frame limit, VSync and display rate in effect |
| `GhostBlocksSet` | 26 | - | Translucent block models without collision, for schematics and placement previews. Empty removes them |
| `GlintOverride` | 24 | Control | Override item and armor enchantment glint tint, opacity, scroll speed, UV scale, and optional custom texture. Released when ticks is 0, expired, or on plugin unload. |
| `GlintStyleSet` | 26 | - | Separate glint colours for the world, the UI and armor |
| `GpuFrameTrace` | 20 | - | GPU time of recent frames |
| `HandAxesSet` | 26 | - | Move and rotate the hands axis by axis |
| `HandState` | 2 | - | Swing, raise and use progress of the hands and what they hold |
| `HandUsePoseSet` | 26 | - | Pose of a used item in first and third person. active holds the pose without using the item |
| `HotbarSelectionOverride` | 14 | - | Smooth hotbar selection frame override: continuous slot position, offset, scale and alpha. Replaces the vanilla selection highlight while active. |
| `HurtColorOverride` | 13 | - | Global hurt/damage flash colour override for entities, with separate body/skin and armor layer selection and optional armor tint. When disabled, the vanilla hurt colour is used. |
| `HurtFlashTune` | 26 | - | Zero duration restores the default |
| `ItemPhysicsOverride` | 12 | - | Render-only dropped-item physics: lie flat on the ground, spin and wobble with motion, settle when still. Replaces the vanilla bob/spin for the lifetime of the override. |
| `ItemPhysicsTune` | 26 | - | Added to ItemPhysicsOverride |
| `LightmapSet` | 26 | - | Replace the lightmap |
| `LiquidStyleSet` | 26 | - | Style water or lava |
| `NameTagSet` | 26 | - | Change or hide a name tag |
| `ParticleBurstSpawn` | 22 | Gpu | Spawn a colored and scaled particle burst |
| `ParticleFilterSet` | 26 | - | Particle effects by name; * is the default for the rest and for bursts without a name |
| `ParticleSpawn` | 1 | - | Spawn particles by name |
| `PostEffect` | 1 | - | Set brightness, contrast, saturation, tint, vignette, blur and similar effects of the picture |
| `PostEffectAvailable` | 4 | - | True if the active renderer and shader chain support the built-in effect |
| `PostEffectGet` | 4 | - | Read the calling plugin's active world post effect or disabled defaults |
| `PostEffectList` | 22 | - | List active post-processing shader passes |
| `PostEffectRemove` | 22 | Gpu | Remove a custom post-processing shader pass |
| `PostEffectSet` | 22 | Gpu | Register or update a custom post-processing shader pass |
| `RenderLimitsSet` | 26 | - | The defaults clear it |
| `RenderSwitchesSet` | 26 | - | Something is drawn only when no plugin turned it off. The defaults clear it |
| `ScreenTint` | 1 | - | Tint the world and darken its edges |
| `SkinOverride` | 1 | - | Show another skin on a player |
| `SkyStyleSet` | 26 | - | Only the chosen fields change |
| `TerrainMaterialsSet` | 10 | - | First match wins. Replace own material rules; empty clears. Opacity in [0,1] applies to chunk geometry after remapping. Triggers remeshing. |
| `ViewModel` | 1 | - | Move, scale and hide the hand and held item, and change swing and bobbing |
| `WorldBoxes` | 1 | - | Draw box outlines in the world for some ticks |
| `WorldDecalRemove` | 22 | Gpu | Remove a projected world decal by id |
| `WorldDecalSet` | 22 | Gpu | Place or update a projected decal on a block surface |
| `WorldItemSet` | 26 | - | Draw an item in the world |
| `WorldLines` | 1 | - | Draw lines in the world for some ticks |
| `WorldMesh` | 1 | - | Draw textured triangles in the world |
| `WorldMeshClear` | 1 | - | Remove a world mesh |
| `WorldPieceClear` | 26 | - | Remove a WorldText or WorldItem. Empty removes all of this plugin |
| `WorldTextSet` | 26 | - | Draw text in the world |

### Client: replay (8)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `MomentsSave` | 6 | Control, Files | Queue a moment save on the main thread. Requires user opt-in and a live buffer; does not enable capture or change settings. Success means queued, not written |
| `MomentsStatus` | 6 | - | Inspect opt-in status and bounded replay history without exposing raw packets |
| `ReplayJobCancel` | 8 | Control, Files | Cancel an owned queued replay action before execution. Use ExportCancel for running exports |
| `ReplayJobsGet` | 8 | Control, Files | Recent owned queued and completed replay commands |
| `ReplayResult` | 4 | Control, Files | Outcome of a replay action by ticket |
| `ReplayStatus` | 4 | Control, Files | Recording and playback state |
| `ReplaySubmit` | 4 | Control, Files | Queue a replay action, such as record, open, seek or export; returns a ticket |
| `ReplayTimelineGet` | 4 | Control, Files | Camera, speed and time keyframes |

### Client: resources (19)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ClientPackExport` | 21 | Files | Export the plugin's in-memory pack as a zip file |
| `InstalledPacks` | 18 | Files | Installed resource packs |
| `PackDetailsGet` | 26 | - | Active packs, highest first, or everything installed |
| `PackFileRead` | 26 | Files | File as resolved through the active stack |
| `PackIconGet` | 26 | - | Icon of a resource pack |
| `PackRegister` | 1 | Files | Stack a pack of the plugin's folder under the packs of the player |
| `PackScreenOpen` | 26 | - | Settings of a pack, also inside a world |
| `PackStackGet` | 19 | Files | Active packs in order |
| `PackStackSet` | 18 | Files, Control | Replace the ordered list of active packs |
| `ReloadResources` | 1 | Control | Load the resource packs again |
| `ResourceLayerFiles` | 5 | Files | List direct children of a directory in a mounted local texture pack, up to 4096 results |
| `ResourceLayerList` | 5 | Files | Mounted local texture pack stack, in mount order; generation guards against stale layer indexes |
| `ResourceLayerRead` | 5 | Files | Read up to 1 MiB from a mounted local texture pack, not arbitrary disk paths |
| `ResourcePacks` | 1 | - | Active resource packs |
| `RuntimeAssetRead` | 20 | Files | Read a file of the plugin's in-memory pack |
| `RuntimeAssetsList` | 4 | Files | Paths of the plugin's in-memory pack files |
| `RuntimeAssetsPatch` | 20 | Files | Add and remove single files of the plugin's in-memory pack |
| `RuntimeAssetsReplace` | 4 | Files | Atomically replace the caller's highest-priority in-memory Bedrock asset layer; up to 8 MiB and 256 files. Empty removes the layer. Resource caches refresh on the main thread |
| `ShaderPackSet` | 1 | Control | Switch the shader pack |

### Client: settings (3)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `SettingGet` | 1 | - | Read a setting of the plugin |
| `SettingList` | 1 | - | Settings the manifest declares |
| `SettingSet` | 1 | - | Change a setting of the plugin |

### Client: storage (9)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `CopyFile` | 1 | Files | Copy a file between the plugin's folder and the shared folders of the game |
| `DownloadFile` | 1 | Network, Files | Download a file over HTTPS |
| `MoveFile` | 1 | Files | Move a file between the plugin's folder and the shared folders of the game |
| `StorageExists` | 1 | Storage | Whether a file of the plugin's folder exists |
| `StorageList` | 1 | Storage | List a directory of the plugin's folder |
| `StorageMakeDir` | 1 | Storage | Create a directory in the plugin's folder |
| `StorageRead` | 1 | Storage | Read a file of the plugin's folder |
| `StorageRemove` | 1 | Storage | Delete a file of the plugin's folder |
| `StorageWrite` | 1 | Storage | Write a file of the plugin's folder |

### Client: ui (88)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ActionBarSet` | 26 | - | Show an action bar text on this client |
| `BookDraftRead` | 20 | Control | Pages and title of the book draft |
| `BookDraftReplace` | 21 | Control | Replace the pages of the book draft |
| `BookEditState` | 18 | Control | Open book draft, its page and page limit |
| `BookPageSet` | 18 | Control | Set or append one page in the visible editor. Saving is separate |
| `BookSave` | 18 | Control | Save the book draft |
| `BookSign` | 20 | Control | Sign the book draft |
| `BookStep` | 18 | Control | Turn a page of the book draft |
| `BossbarAdd` | 26 | - | Local boss bar. Create or replace. notches is 0, 6, 10, 12 or 20 |
| `BossbarDrop` | 26 | - | Remove a boss bar of the plugin |
| `ClientBookGet` | 17 | Control | Read the displayed published book. Editable drafts are unavailable. |
| `ClientFormChoose` | 17 | Control | Queue a selectable simple or modal row. Minus one closes a dismissible form. DDUI is read only. |
| `ClientFormGet` | 17 | Control | Inspect the active server form without reading typed input. Kind 0 simple, 1 modal, 2 custom. |
| `ClientWaypointClear` | 23 | Control | Clear all plugin-owned HUD waypoint markers |
| `ClientWaypointRemove` | 23 | Control | Remove an in-world HUD waypoint marker |
| `ClientWaypointSet` | 23 | Control | Create or update an in-world HUD waypoint marker |
| `ClipboardRead` | 1 | Clipboard | Read the clipboard |
| `CopyToClipboard` | 1 | - | Put text on the clipboard, while the game has the focus |
| `CustomScreenButtonsReplace` | 8 | Control | Atomically replace own Custom-screen native buttons; existing ScreenButton events. Empty clears; other screens unaffected |
| `CustomScreenGet` | 8 | - | Whether a custom screen is open and who owns it |
| `DebugLines` | 1 | - | Add lines to the F3 overlay |
| `DiscordPresenceSet` | 15 | - | Custom Discord Rich Presence override via the host IPC client. Clears when disabled or expired. |
| `FormButtonsGet` | 26 | Control | Buttons of the open server form with their pictures; press one with ClientFormChoose |
| `FormEditField` | 18 | Control | Change a field of the open form |
| `FormFieldOptions` | 20 | Control | Choices, visibility and placeholder of a form field |
| `FormFieldText` | 21 | Control | Text of a form field |
| `FormFocus` | 21 | Control | Focus a field of the open form |
| `FormPress` | 18 | Control | Press a button of the open form |
| `FormSubmit` | 18 | Control | Send the open form |
| `FormTextSet` | 26 | Control | Change what the open server form shows. An empty title, body or list keeps the current one. The answer keeps the original indices |
| `FormValues` | 18 | Control | Current values of the open form |
| `HotbarViewSet` | 26 | - | Presentation only; the selected slot of the game stays |
| `HudBarSet` | 26 | - | Style a bar of the HUD |
| `HudControlsGet` | 26 | - | The first call starts the collection and answers Unavailable; ask again some ticks later |
| `HudControlsSet` | 26 | - | Replaces this plugin's list. Covers boss bars, scoreboard, titles, and controls added by packs. Changing both boss_bars and its JSON control covers every boss bar |
| `HudElementSet` | 1 | - | Hide or move an element of the HUD |
| `HudElementTransform` | 14 | - | Per-element HUD transform: visibility, offset, scale and alpha for vanilla HUD elements and HotbarSelection. Cleared when the plugin unloads. |
| `HudLayoutGet` | 11 | - | Current frame vanilla HUD element rectangles and safe area in GUI coordinates. |
| `HudTextSet` | 26 | - | Replace the text of a HUD label. Empty restores it |
| `JsonUiBindingSet` | 26 | Control | Value for a binding name used by JsonUiPatch |
| `JsonUiPatch` | 26 | Control | Lay a JSON UI definition over the active packs, with the rules of pack UI files. Empty json removes it |
| `LoadingOverlay` | 1 | - | Hide the loading screen |
| `LocalFormClose` | 26 | - | Raises no LocalFormAnswer |
| `LocalFormShow` | 26 | - | Open or replace a form of this plugin in the same screen that shows forms of servers. Nothing is sent |
| `NativeDollSet` | 26 | - | The paper doll of the HUD |
| `NotificationShow` | 26 | Control | Desktop notification, only while the window is not focused |
| `OpenModSettings` | 1 | - | Open the settings page of a mod |
| `OpenScreen` | 1 | - | Open a screen of the game |
| `OpenUrl` | 1 | Network | Open a web page in the browser |
| `ScoreboardStyleSet` | 26 | - | Style the sidebar |
| `Screen` | 1 | - | GUI and framebuffer size, frame rate, the open screen, platform, server and language |
| `ScreenButtonAdd` | 1 | - | Put a button on a screen of the game |
| `ScreenButtonRemove` | 1 | - | Remove a button of the plugin |
| `ScreenClose` | 26 | Control | Close the open native screen the way Escape does |
| `ScreenCloseCustom` | 4 | - | Close only your own custom screen |
| `ScreenOpenCustom` | 1 | - | Open an empty screen of the plugin |
| `ScreenReplace` | 4 | Control | Register replacement for an open native screen. Owner must cancel ScreenReplaceFrame each frame to suppress native update/render; Escape always falls back to native UI |
| `ScreenReplaceList` | 4 | - | Screens the plugin replaces |
| `ScreenRouteOpen` | 26 | Control | servers, worlds, settings, settings/video, packs, skins, mods and other pages from ScreenRoutes |
| `ScreenRoutes` | 26 | - | Screens that are open |
| `ScreenTransitionSet` | 26 | Control | Entrance and exit animation of native screens. Zero times remove it |
| `ScreenViewSet` | 26 | Control | Opacity and placement of the open screen, player model and items included |
| `ScreenWidgetPress` | 26 | Control | Press a widget of the open screen |
| `ScreenWidgetsGet` | 26 | Control | Interactive widgets of the open screen; typed text is left out |
| `TabListStyleSet` | 26 | - | Empty text and 0 columns keep what the server sent. faces false hides the faces |
| `TakeScreenshot` | 1 | - | Save a screenshot |
| `Title` | 1 | - | Show a title and subtitle on this client |
| `TitleState` | 1 | - | Title, subtitle and action bar on screen now |
| `Toast` | 1 | - | Show a toast |
| `ToggleHud` | 1 | - | Show or hide the HUD |
| `TooltipAppend` | 1 | - | Add lines to the tooltip being built, inside a Tooltip handler |
| `TooltipImageAdd` | 26 | - | Inside the Tooltip event |
| `TooltipItems` | 26 | - | Inside the Tooltip event: draw a slot grid under the text, such as a shulker box preview |
| `TooltipRectGet` | 26 | - | Position and size of the tooltip on screen |
| `TooltipReplace` | 26 | - | Inside the Tooltip event: replace every line |
| `TooltipStyleSet` | 26 | - | Style the tooltips |
| `Translate` | 1 | - | Text of a translation key in the language of the game |
| `UiClear` | 1 | - | Remove a HUD layer |
| `UiMeasure` | 1 | - | Width of a text in the font of the game |
| `UiSubmit` | 1 | - | Replace a HUD layer of simple shapes, text, items and images |
| `WidgetPatchesSet` | 10 | Control | Replace own document and overlay widget patches. Target scene IDs. Empty clears. |
| `WidgetStylesSet` | 20 | Control | Style widgets of the game by theme and id |
| `WidgetThemeGet` | 20 | Control | Theme of the open screen or overlay |
| `WidgetTreeGet` | 18 | Control | Page the rendered scene hierarchy without reading text inputs. Parent is an absolute index or -1. |
| `WindowControl` | 1 | Window | Change fullscreen or the window title |
| `WindowDrag` | 26 | - | Area of a plugin screen that drags the window with this id; releases and touch are followed by the client. Zero width removes it |
| `WindowDragGet` | 26 | - | Movement of a window drag |
| `WindowState` | 1 | - | Focus, minimized state and size of the window |

### Client: world (37)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `Aim` | 1 | - | Block or entity under the crosshair |
| `Block` | 1 | - | Name, states, biome and liquid of the block at a position |
| `BlockEntityData` | 1 | - | Sign text, banner patterns and the whole tag of a block entity |
| `BlockEntityDetailsGet` | 26 | - | Contents, texts and state of a block entity |
| `BlockNames` | 1 | - | Every block name |
| `BlockProps` | 1 | - | Hardness, tool, harvest level, display name and properties of a block |
| `BreakProgress` | 1 | - | Block the player is mining and how far it is |
| `ChunkLoaded` | 1 | - | Whether a chunk is in memory |
| `ClientBiomeGet` | 22 | - | Sample biome properties at a world position |
| `ClientBlockGet` | 1 | - | Look up a block by name and states |
| `ClientBlockSet` | 1 | Control | Change blocks in the client's copy of the world |
| `ClientChunkStatus` | 17 | - | Chunk coordinates and global chunk work status |
| `ClientCommandResult` | 17 | - | Output of the last command |
| `ClientLightSample` | 22 | - | Query block and sky light levels at a world position |
| `ClientLightSampleAt` | 7 | - | Read propagated static light in a loaded cell; excludes moving point lights; may return Unavailable during contention |
| `ClientMapList` | 21 | - | Maps the client holds |
| `ClientMapRead` | 17 | - | Map item pixels in client storage order |
| `ClientMapRegion` | 21 | - | Pixels of a rectangle of a map |
| `ClientMapRequest` | 17 | Control | Request missing Bedrock map data |
| `ClientRaycast` | 22 | - | Cast an arbitrary ray through the client world |
| `ClientRegionSnapshot` | 9 | - | Consistent snapshot of loaded local cells in current dimension, exact primary and secondary states and biome IDs, YZX order. Unknown cells use 65535 indices. At most 4096 cells |
| `ClientSessionGet` | 17 | - | Active protocol, server, gameplay, world border and pack download status |
| `ClientWaypoints` | 17 | - | Waypoints the server sent |
| `DisplayName` | 1 | - | Translated name of an item, block or entity |
| `FindBlocks` | 1 | - | Nearest blocks of a name around a position |
| `LocalWorldCommand` | 18 | Control | Run through the connected local player with normal server permissions |
| `LocalWorldPause` | 18 | Control | Lease a pause for up to 200 ticks. Zero releases the lease |
| `LocalWorldStatus` | 18 | - | Whether a singleplayer world runs or starts |
| `MapChunk` | 1 | - | bool fresh, u64 version, then the column grid: see game::map_chunk in sdk/perlin/game.hpp |
| `Raycast` | 1 | - | First block on a ray |
| `Region` | 1 | - | Blocks of a box as a palette and cells |
| `SceneStateGet` | 20 | - | Serial, connection, replay and pause state of the world |
| `TrajectoryPredict` | 26 | - | Path of a projectile thrown now with this item |
| `VirtualChunkRemove` | 4 | Control | Remove a plugin-owned offline chunk only |
| `VirtualSectionSet` | 4 | Control | Populate a client-only offline chunk section. 4096 indices in YZX order, optional 4096 liquid indices and biome bytes; runtime IDs use the active local palette. Never modifies a remote server |
| `WorldClockGet` | 20 | - | Day, time, weather and transition state of the world |
| `WorldState` | 1 | - | Dimension, difficulty, game mode, time, weather and game rules |

### Client: events

`ActionPressed`, `ActorEffectStart`, `ActorHurt`, `AfterHandTick`, `AsyncTask`, `BeforeHandTick`, `BlockChanged`, `BossbarChanged`, `ChatClicked`, `ChatInputChanged`, `ChatLineAdded`, `ChatReceived`, `ChatSending`, `ChunkLoaded`, `ChunkUnloaded`, `ClientStopping`, `Command`, `CommandSuggest`, `Connected`, `ContainerContent`, `ContentAnnounced`, `Damage`, `Death`, `DimensionChanged`, `Disconnected`, `EntityAdded`, `EntityRemoved`, `EquipmentChanged`, `FormShown`, `Frame`, `FrameCaptured`, `GamepadInput`, `GpuReadback`, `GpuReset`, `HttpResponse`, `Interact`, `Key`, `KeyRaw`, `KnockbackReceived`, `LevelLoaded`, `LevelUnloaded`, `Load`, `LocalAttack`, `LocalBlockBroken`, `LocalBlockPlaced`, `LocalFormAnswer`, `Look`, `MediaChanged`, `MicData`, `ModChannel`, `ModMessage`, `ModsLoaded`, `MouseButton`, `MouseMove`, `MouseWheel`, `OptionChanged`, `Packet`, `PacketIntercept`, `PacketRuleHit`, `PlayerListed`, `PluginBusMessage`, `PotionChanged`, `ResourcesReloaded`, `Respawned`, `ScoreboardChanged`, `ScreenButton`, `ScreenChanged`, `ScreenKey`, `ScreenRender`, `ScreenReplaceFrame`, `ScreenTransitioned`, `ServerCorrection`, `ServerPing`, `SettingChanged`, `SlotChanged`, `SlotClick`, `SocketClose`, `SocketData`, `SocketOpen`, `Sound`, `SoundStarting`, `TextInput`, `Tick`, `Title`, `Toast`, `Tooltip`, `TotemUsed`, `TouchInput`, `Unload`, `WheelInput`, `WindowFocus`

## Server

### Server: chat (2)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `CommandRegister` | 1 | - | Add a command of the plugin |
| `CommandUnregister` | 1 | - | Remove a command of the plugin |

### Server: content (12)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ContentBiomeRegister` | 3 | World | Register a custom biome |
| `ContentBlockRegister` | 3 | World | Register a custom block |
| `ContentEntityRegister` | 3 | World | Register a custom entity |
| `ContentItemRegister` | 3 | World | Register a custom item |
| `ContentList` | 3 | - | server: everything registered; client: what the server announced |
| `ContentUnregister` | 3 | World | Remove a registration of the plugin |
| `MachineRead` | 10 | World | Read a loaded barrel-based block owned by this plugin. Slots expose name, count and damage only |
| `MachineWrite` | 10 | World | Store up to 4096 bytes of text and optionally replace one slot. Use slot -1 for data only. Empty stack clears the slot |
| `ServerContentOwned` | 8 | - | Content the plugin registered |
| `ServerRecipeList` | 8 | - | List the caller's plugin recipes |
| `ServerRecipeRegister` | 8 | World | Register a namespaced shaped (1..3 by 1..3) or shapeless (width and height zero) crafting recipe of existing items. Only before players join |
| `ServerRecipeRemove` | 8 | World | Remove an owned recipe when no players are online; remaining network IDs stay stable |

### Server: core (6)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `ApiInfo` | 1 | - | Major version, revision and oldest revision of the host, and the revision the plugin was built with |
| `Capabilities` | 1 | - | Ids of every operation this host serves |
| `Clock` | 1 | - | Wall clock in milliseconds since 1970 |
| `Log` | 1 | - | Write a line to the log of the game or server |
| `PluginBusPublish` | 22 | - | Broadcast a namespaced message to subscribed plugins |
| `PluginBusSubscribe` | 22 | - | Subscribe or unsubscribe from a namespaced mod-to-mod bus topic |

### Server: entity (27)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `EntityDamage` | 1 | World | Hurt an entity |
| `EntityInfo` | 1 | - | Type, position and health of an entity |
| `EntityList` | 1 | - | Entities around a position |
| `EntityRemove` | 1 | World | Remove an entity |
| `EntitySetHealth` | 1 | World | Set the health of an entity |
| `EntitySetVelocity` | 1 | World | Set the velocity of an entity |
| `EntitySpawn` | 1 | World | Spawn an entity in the overworld |
| `EntityTeleport` | 1 | World | Move an entity |
| `ServerActorAppearanceSet` | 7 | World | Set a living mob's custom name, age and persistence, with metadata broadcast; empty name clears it |
| `ServerActorEffectSet` | 9 | World | Set native simulated regeneration, poison or wither on a living mob; zero ticks removes. Does not introduce unsupported effect mechanics |
| `ServerActorEffectsClear` | 9 | World | Remove the status effects of a mob |
| `ServerActorEffectsGet` | 9 | - | Status effects of a mob |
| `ServerActorGet` | 7 | - | Pose, velocity, name, age and health of a mob |
| `ServerActorHeldItemGet` | 9 | - | Item in the main hand of a mob |
| `ServerActorHeldItemSet` | 9 | World | Set native mob main-hand item and synchronize viewers. Empty clears. Does not change its built-in attack behavior |
| `ServerActorNavigate` | 9 | World | Temporarily override native mob AI destination using normal pathfinding, collision and environmental physics. 1..1200 ticks, speed multiplier 0.1..3; zero ticks cancels |
| `ServerActorNavigationGet` | 9 | - | Destination a plugin gave to a mob |
| `ServerActorPoseSet` | 7 | World | Teleport and rotate an actor in its current dimension, clear old navigation, and synchronize motion. Target chunk must be loaded |
| `ServerActorQuery` | 7 | - | Dimension-filtered living actors, including special actor kinds. Radius 0 means unbounded; limit 1..1024 |
| `ServerActorSpawn` | 7 | World | Spawn a registered mob in a loaded chunk with initial pose and metadata before broadcasting; returns authoritative runtime ID. Spawn hooks can cancel |
| `ServerActorTraitsGet` | 8 | - | AI, attack damage and growth settings of a mob |
| `ServerActorTraitsSet` | 8 | World | Control native non-boss mob AI, attack damage and growth pause. Physics and environmental damage remain active; changes are live actor state |
| `ServerActorTypes` | 7 | - | Enumerate registered spawnable mob identifiers including server content mods |
| `ServerActorVitalsSet` | 7 | World | Set authoritative health and maximum health for a living mob; health 0 kills normally. Max health in 1..2048 |
| `ServerCrystalSpawn` | 7 | World | Spawn an end crystal |
| `ServerFallingBlockSpawn` | 7 | World | Spawn a falling block using the named default block state; can place the block on landing |
| `ServerProjectileSpawn` | 7 | World | Spawn a native simulated projectile, optionally owned by an actor or player in the same dimension |

### Server: events (1)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `EventAmend` | 1 | - | changes the event being handled: PlayerDamage amount, EntityDamage amount, PlayerChat message, Explosion power, ServerCommand line, PreLogin reason |

### Server: inventory (4)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `GiveItem` | 1 | Players | Give items to a player; returns what did not fit |
| `PlayerClearInventory` | 1 | Players | Empty the inventory of a player |
| `PlayerInventory` | 1 | - | Inventory, armor and offhand of a player |
| `PlayerSetSlot` | 1 | Players | Put an item into a slot of a player |

### Server: loot (2)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `LootTableGet` | 1 | - | Read a loot table as JSON |
| `LootTableOverride` | 1 | World | Replace a loot table |

### Server: mods (13)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `DataJobCancel` | 9 | - | Cancel queued work immediately or discard the result of an executing bounded codec operation |
| `DataJobGet` | 9 | - | Read own status or completed result without consuming it |
| `DataJobList` | 9 | - | Data jobs of the plugin |
| `DataJobRelease` | 9 | - | Discard own job and result; running work cannot publish into a reused ID |
| `DataJobSubmit` | 9 | - | Run bounded zlib compression/decompression or CRC32 on a host worker. 4 MiB input, 8 MiB output, four retained jobs per plugin. Caller supplies a nonzero ID |
| `ModChannelSend` | 3 | - | to the client mods of a player (server) or to the server mods (client), over the game connection |
| `ModList` | 1 | - | Installed mods with version, author, permissions and priority |
| `ModSend` | 1 | - | Send a message to another mod or to all of them |
| `ServerClientApiGet` | 8 | - | Client-advertised capabilities; do not trust for authorization |
| `TimerAcknowledge` | 9 | - | Consume due occurrences; one-shot is removed. Repeat timers keep their original phase |
| `TimerCancel` | 9 | - | Cancel a timer |
| `TimerList` | 9 | - | Read timer state and due occurrences without consuming them. Poll on Tick or Frame |
| `TimerSet` | 9 | - | Create or replace own monotonic timer. Delay at most 7 days, repeating period 10 ms to 7 days or 0 for one shot. No guest callback from a worker |

### Server: network (4)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `HttpRequest` | 1 | Network | the answer arrives as the HttpResponse event with the same id |
| `SocketClose` | 1 | Sockets | Close a socket |
| `SocketOpen` | 1 | Sockets | the result arrives as the SocketOpen or SocketClose event with the same id |
| `SocketSend` | 1 | Sockets | Send data on a socket |

### Server: players (20)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `PlayerActionBar` | 1 | - | Show an action bar text to a player |
| `PlayerAddExperience` | 1 | Players | Give experience points or levels |
| `PlayerByName` | 1 | - | Id of a player by name |
| `PlayerDamage` | 1 | Players | Hurt a player |
| `PlayerEffectAdd` | 1 | Players | Give a status effect |
| `PlayerEffectRemove` | 1 | Players | Remove a status effect |
| `PlayerInfo` | 1 | - | Identity, position, health and game mode of a player |
| `PlayerKill` | 1 | Players | Kill a player |
| `PlayerRunCommand` | 1 | Admin | Run a command as a player |
| `PlayerSetFood` | 1 | Players | Set hunger and saturation |
| `PlayerSetGameMode` | 1 | Players | Change the game mode of a player |
| `PlayerSetHealth` | 1 | Players | Set the health of a player |
| `PlayerSetOperator` | 1 | Admin | Make a player an operator or take it away |
| `PlayerSetSpawn` | 1 | Players | Set the spawn point of a player |
| `PlayerSetVelocity` | 1 | Players | Set the velocity of a player |
| `PlayerSound` | 1 | - | Play a sound for a player |
| `PlayerTitle` | 1 | - | Show a title to a player |
| `PlayerTransfer` | 1 | Admin | Send a player to another server |
| `PlayerTransferDimension` | 1 | Players | Move a player to another dimension |
| `Teleport` | 1 | Players | Move a player |

### Server: server (8)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `Broadcast` | 1 | - | Send a message to every player |
| `Kick` | 1 | Admin | Disconnect a player with a reason |
| `MotdSet` | 1 | Admin | Change the text in the server list |
| `OnlinePlayers` | 1 | - | Players that are online |
| `PlayerMessage` | 1 | - | Send a message to one player |
| `RunCommand` | 1 | Admin | Run a console command and return its output |
| `ServerInfo` | 1 | - | Name, players, player limit and tick of the server |
| `ServerTickMetricsGet` | 6 | - | Read recent server tick processing durations and target rate. Zero samples means no timing data yet |

### Server: settings (3)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `SettingGet` | 1 | - | Read a setting of the plugin |
| `SettingList` | 1 | - | Settings the manifest declares |
| `SettingSet` | 1 | - | Change a setting of the plugin |

### Server: storage (6)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `StorageExists` | 1 | Storage | Whether a file of the plugin's folder exists |
| `StorageList` | 1 | Storage | List a directory of the plugin's folder |
| `StorageMakeDir` | 1 | Storage | Create a directory in the plugin's folder |
| `StorageRead` | 1 | Storage | Read a file of the plugin's folder |
| `StorageRemove` | 1 | Storage | Delete a file of the plugin's folder |
| `StorageWrite` | 1 | Storage | Write a file of the plugin's folder |

### Server: ui (1)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `PlayerForm` | 1 | - | form id; the answer arrives as FormResponse |

### Server: world (28)

| Operation | Since | Permission | What it does |
|---|---|---|---|
| `BlockName` | 1 | - | Name of the block at a position |
| `BlockState` | 1 | - | Name, states, biome and liquid of the block at a position |
| `BlockStateSet` | 1 | World | Set a block by name and states |
| `ChunkFeatureRegister` | 10 | World | Place deterministic structures or veins in newly generated chunks. Up to 64 attempts and 256 blocks per feature. Empty replace matches any block |
| `ContentDimensionRegister` | 10 | World | Register the fourth world during startup. Layers stack from Y -64, up to 384 blocks, followed by air. One namespaced dimension per save |
| `DifficultySet` | 1 | Admin | Change the difficulty |
| `DropItem` | 1 | World | Drop an item in the world |
| `Explode` | 1 | World | Create an explosion |
| `Fill` | 1 | World | Fill a box with a block; returns how many changed |
| `GameRuleGet` | 1 | - | Read a game rule |
| `GameRuleSet` | 1 | Admin | Change a game rule |
| `HighestBlock` | 1 | - | Height of the highest block of a column |
| `ParticleAt` | 1 | - | Show a particle at a position |
| `ServerBlocksApply` | 8 | World | Prevalidate all edits, exact states, loaded chunks, unique coordinates and optional expected hashes before applying normal block updates. Up to 1024 edits; not a rollback transaction for neighbor side effects |
| `ServerCustomProjectileRemove` | 23 | World | Remove an active custom projectile by id |
| `ServerCustomProjectileSpawn` | 23 | World | Spawn a server-authoritative custom physics projectile |
| `ServerRegionRead` | 8 | - | Read a bounded palette-compressed region of loaded cells in YZX order; no chunk generation. At most 4096 cells |
| `ServerRegionSnapshotFull` | 9 | - | Exact primary and secondary states plus per-cell biome IDs in loaded server region. At most 4096 cells, no generation |
| `ServerVolumeCopy` | 23 | World | Copy a block volume into a reusable blueprint handle |
| `ServerVolumeFill` | 23 | World | Fill a block volume with a block id and return an undo handle |
| `ServerVolumePaste` | 23 | World | Paste a blueprint handle at an origin and return an undo handle |
| `ServerVolumeUndo` | 23 | World | Undo a previous volume fill or paste operation |
| `SetBlock` | 1 | World | Set a block in the overworld by name |
| `TimeGet` | 1 | - | World time and day |
| `TimeSet` | 1 | World | Set the world time |
| `WeatherSet` | 1 | World | Set the weather for some ticks |
| `WorldSpawnGet` | 1 | - | World spawn point |
| `WorldSpawnSet` | 1 | Admin | Move the world spawn point |

### Server: events

`BlockBreak`, `BlockChanged`, `BlockPlace`, `ChunkGenerated`, `Command`, `ContainerOpen`, `ContentActors`, `DimensionChange`, `EntityDamage`, `EntityDeath`, `EntitySpawn`, `Explosion`, `FormResponse`, `GameModeChange`, `HttpResponse`, `ItemConsume`, `ItemDrop`, `ItemPickup`, `ItemUse`, `Load`, `ModChannel`, `ModMessage`, `ModsLoaded`, `PlayerAttack`, `PlayerChat`, `PlayerDamage`, `PlayerDeath`, `PlayerJoin`, `PlayerMove`, `PlayerQuit`, `PlayerRespawn`, `PlayerUseBlock`, `PluginBusMessage`, `PreLogin`, `ProjectileHit`, `ServerCommand`, `SocketClose`, `SocketData`, `SocketOpen`, `Tick`, `Unload`
