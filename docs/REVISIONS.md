# What each revision added

Generated from `api/*.papi` by `codegen/generate.py`. Edit the schema, not this file.

Every revision only adds, so a plugin built for one keeps working on all later ones. See [Versioning](versioning.md).

## Revision 28

Guide: [Performance control](REVISION28.md)

6 operations: `ChunkWorkGet`, `ChunkTuneSet`, `ChunkRebuild`, `ActorRatesSet`, `ActorWorkGet`, `MemoryTrim`

## Revision 27

Guide: [Culling](REVISION27.md)

9 operations: `CullViewGet`, `CullActorsGet`, `CullBoxesTest`, `CullActorsSet`, `CullBlockEntitiesGet`, `CullBlockEntitiesSet`, `CullSectionsGet`, `CullSectionsSet`, `CullStatsGet`

## Revision 26

Guide: [Gaps found by mod ports](REVISION26.md)

155 operations: `PacketInterceptSet`, `PacketInterceptReplace`, `PacketInterceptAppend`, `PacketRuleSet`, `PacketRuleRemove`, `PacketRuleList`, `PacketHeldList`, `PacketHeldRead`, `PacketHeldReplace`, `PacketHeldRelease`, `PacketHeldFlush`, `PacketDecode`, `PacketEncode`, `PacketFieldsSet`, `PacketTypes`, `PacketSendMany`, `LocalFormShow`, `LocalFormClose`, `FormButtonsGet`, `FormTextSet`, `GamepadList`, `GamepadRumble`, `GamepadLight`, `MotionSensorGet`, `TouchPointsGet`, `KeyboardShow`, `KeyboardStateGet`, `ActionConsume`, `ActionPress`, `MoveInputSet`, `MoveInputGet`, `ScreenMovementSet`, `CursorSet`, `PointerMove`, `PointerSlotGet`, `SlotRectsGet`, `ItemDetailsGet`, `ItemNbtGet`, `ActorItemDetails`, `ItemTraitsGet`, `BlockEntityDetailsGet`, `LastContainerGet`, `SlotMoveMany`, `SlotLockSet`, `RecipeBookSet`, `RecipeBookGet`, `TooltipStyleSet`, `TooltipReplace`, `TooltipItems`, `TooltipImageAdd`, `TooltipRectGet`, `ChatShow`, `ChatLinesGet`, `ChatLineEdit`, `ChatLineRemove`, `ChatLineStylesSet`, `ChatInputGet`, `ChatInputSet`, `ChatViewGet`, `ChatScrollSet`, `ChatSuggestionsSet`, `CommandArguments`, `CommandSuggestReply`, `HudControlsSet`, `HudControlsGet`, `HotbarViewSet`, `HudBarSet`, `HudTextSet`, `ScoreboardStyleSet`, `ActionBarSet`, `BossbarAdd`, `BossbarDrop`, `LayerBlendSet`, `LayerClipSet`, `LayerTransformSet`, `LayerBlurSet`, `GameTextDraw`, `GameTextMeasure`, `FontLoad`, `FontGlyphsGet`, `PackTextureUse`, `ItemIconsDraw`, `DollSet`, `DollClear`, `NativeDollSet`, `FrameCapture`, `ScreenTransitionSet`, `ScreenViewSet`, `ScreenWidgetsGet`, `ScreenWidgetPress`, `ScreenClose`, `ScreenRouteOpen`, `ScreenRoutes`, `WindowDrag`, `WindowDragGet`, `JsonUiPatch`, `JsonUiBindingSet`, `SkyStyleSet`, `LiquidStyleSet`, `FoliageStyleSet`, `AmbientDustSet`, `FogStateGet`, `FogDensitySet`, `ColorGradeSet`, `BlockTintSet`, `LightmapSet`, `RenderSwitchesSet`, `RenderLimitsSet`, `ParticleFilterSet`, `ActorFilterSet`, `HandAxesSet`, `HandUsePoseSet`, `GlintStyleSet`, `ActorMaterialSet`, `ActorMaterialClear`, `NameTagSet`, `WorldTextSet`, `WorldItemSet`, `WorldPieceClear`, `GhostBlocksSet`, `BlockHighlightSet`, `ItemPhysicsTune`, `ActorCapeSet`, `ActorArmorSet`, `ActorDetailsGet`, `ActorHistoryGet`, `ActorHurtShow`, `ActorCritShow`, `HurtFlashTune`, `SoundStartingEdit`, `MovementRulesGet`, `MovementRulesSet`, `MovementPredict`, `TrajectoryPredict`, `InteractionStateGet`, `ItemCooldownGet`, `PackDetailsGet`, `PackIconGet`, `PackFileRead`, `PackScreenOpen`, `OptionInfoGet`, `OptionOverride`, `ServerListGet`, `ServerListSet`, `SkinDetailsGet`, `SkinImageGet`, `TabListStyleSet`, `SystemInfoGet`, `MediaStateGet`, `MediaCoverGet`, `MediaControl`, `NarratorSay`, `NotificationShow`, `MusicControl`, `MusicStateGet`

32 events: `PacketIntercept`, `PacketRuleHit`, `LocalFormAnswer`, `FormShown`, `ActionPressed`, `WheelInput`, `ScreenKey`, `GamepadInput`, `TouchInput`, `ContainerContent`, `ChatLineAdded`, `ChatClicked`, `ChatInputChanged`, `CommandSuggest`, `FrameCaptured`, `ScreenTransitioned`, `ActorHurt`, `ActorEffectStart`, `SoundStarting`, `LocalAttack`, `PotionChanged`, `TotemUsed`, `LocalBlockBroken`, `LocalBlockPlaced`, `EquipmentChanged`, `PlayerListed`, `BossbarChanged`, `ScoreboardChanged`, `ServerCorrection`, `KnockbackReceived`, `OptionChanged`, `MediaChanged`

## Revision 25

- `ClientPrecipitation`: Override client-side precipitation type and intensity regardless of biome. Existing ClientWeather remains unchanged.

## Revision 24

- `GlintOverride`: Override item and armor enchantment glint tint, opacity, scroll speed, UV scale, and optional custom texture. Released when ticks is 0, expired, or on plugin unload.

## Revision 23

Guide: [Rigging, world edits and emitters](REVISION23.md)

17 operations: `ActorBoneOverrideSet`, `ActorBoneOverrideClear`, `ActorTintSet`, `ActorScaleSet`, `ServerCustomProjectileSpawn`, `ServerCustomProjectileRemove`, `ServerVolumeFill`, `ServerVolumeCopy`, `ServerVolumePaste`, `ServerVolumeUndo`, `ClientAtmosphereSet`, `ClientAtmosphereClear`, `AudioEmitterSet`, `AudioEmitterRemove`, `ClientWaypointSet`, `ClientWaypointRemove`, `ClientWaypointClear`

1 event: `ProjectileHit`

## Revision 22

Guide: [Post effects, lights and camera paths](REVISION22.md)

19 operations: `PostEffectSet`, `PostEffectRemove`, `PostEffectList`, `DynamicLightSet`, `DynamicLightRemove`, `DynamicLightClear`, `ClientRaycast`, `ClientBiomeGet`, `ClientLightSample`, `CameraPathPlay`, `CameraPathStop`, `CameraShake`, `AudioDspSet`, `AudioDspClear`, `ParticleBurstSpawn`, `WorldDecalSet`, `WorldDecalRemove`, `PluginBusPublish`, `PluginBusSubscribe`

1 event: `PluginBusMessage`

## Revision 21

Guide: [Alternate bindings, maps and actor state](REVISION21.md)

12 operations: `ClientAlternatesGet`, `ClientAlternatesSet`, `ClientMapList`, `ClientMapRegion`, `ActorWatchSet`, `ActorWatchGet`, `MixerMonitorRead`, `ClientEventTrace`, `FormFocus`, `FormFieldText`, `BookDraftReplace`, `ClientPackExport`

## Revision 20

Guide: [Shared bindings and runtime assets](REVISION20.md)

20 operations: `ClientBindMany`, `ClientBoundActions`, `WidgetStylesSet`, `WidgetThemeGet`, `BookDraftRead`, `BookSign`, `FormFieldOptions`, `ActorVariablesSet`, `ActorVariablesGet`, `ActorClipStop`, `AudioVoiceInspect`, `AudioListenerGet`, `RecipeInventoryMatch`, `UpdateStatusGet`, `UpdateChoicesGet`, `GpuFrameTrace`, `SceneStateGet`, `RuntimeAssetsPatch`, `RuntimeAssetRead`, `WorldClockGet`

## Revision 19

Guide: [Game state and GPU layers](REVISION19.md)

7 operations: `GameRuntimeGet`, `FramePolicyGet`, `BenchmarkPresets`, `GpuLayerVisibility`, `GpuHiddenLayers`, `GpuLayerMove`, `PackStackGet`

## Revision 18

Guide: [Forms, books and benchmarks](REVISION18.md)

29 operations: `TouchLayoutGet`, `TouchLayoutSet`, `InventoryReceipts`, `RecipeInspect`, `FormValues`, `FormEditField`, `FormSubmit`, `FormPress`, `BookEditState`, `BookPageSet`, `BookSave`, `BookStep`, `FrameTraceRead`, `BenchmarkStart`, `BenchmarkGet`, `LocalWorldStatus`, `LocalWorldPause`, `LocalWorldCommand`, `InstalledPacks`, `PackStackSet`, `ActorClips`, `ActorClipPlay`, `AudioDeviceGet`, `AudioPlaying`, `AudioVoiceFade`, `AudioVoicePause`, `WidgetTreeGet`, `MolangEvaluate`, `GpuLayerOrder`

## Revision 17

Guide: [Client access](REVISION17.md)

39 operations: `ClientSessionGet`, `ClientWaypoints`, `ClientCommandResult`, `ClientMapRead`, `ClientMapRequest`, `ClientChunkStatus`, `ClientHeldState`, `ClientContainerGet`, `ClientRecipes`, `ClientCreativeList`, `ClientFillRecipe`, `ClientHotbarKey`, `ClientSwapOffhand`, `ClientSpread`, `ClientDropSlot`, `ClientDropCursor`, `ClientOpenMount`, `ClientCreativeClone`, `ClientCreativeTake`, `ClientReleaseItem`, `ClientLeaveVehicle`, `ClientStopSleeping`, `ClientPickBlock`, `ClientPickEntity`, `ClientOpenHeldBook`, `ClientSignWrite`, `ClientBindings`, `ClientBind`, `ClientEmotes`, `ClientEmotePlay`, `ClientEmoteAssign`, `ClientAnimationGet`, `ClientPackOptionsGet`, `ClientSubpackSet`, `ClientPackFieldSet`, `ClientPackReset`, `ClientFormGet`, `ClientFormChoose`, `ClientBookGet`

## Revision 16

Guide: [Packet control](PACKETS.md)

3 operations: `PacketCapture`, `PacketPeek`, `PacketResolve`

## Revision 15

- `DiscordPresenceSet`: Custom Discord Rich Presence override via the host IPC client. Clears when disabled or expired.

## Revision 14

- `HudElementTransform`: Per-element HUD transform: visibility, offset, scale and alpha for vanilla HUD elements and HotbarSelection. Cleared when the plugin unloads.
- `HotbarSelectionOverride`: Smooth hotbar selection frame override: continuous slot position, offset, scale and alpha. Replaces the vanilla selection highlight while active.

## Revision 13

- `HurtColorOverride`: Global hurt/damage flash colour override for entities, with separate body/skin and armor layer selection and optional armor tint. When disabled, the vanilla hurt colour is used.

## Revision 12

- `ItemPhysicsOverride`: Render-only dropped-item physics: lie flat on the ground, spin and wobble with motion, settle when still. Replaces the vanilla bob/spin for the lifetime of the override.

## Revision 11

Guide: [HUD layout](REVISION11.md)

1 operation: `HudLayoutGet`

## Revision 10

Guide: [Content, dependencies and background work](REVISION10.md)

10 operations: `AsyncFramesSet`, `AsyncTaskSubmit`, `AsyncTaskCancel`, `TerrainMaterialsSet`, `ClientMovementTune`, `WidgetPatchesSet`, `MachineRead`, `MachineWrite`, `ChunkFeatureRegister`, `ContentDimensionRegister`

5 events: `AsyncTask`, `BeforeHandTick`, `AfterHandTick`, `ItemUse`, `ContentActors`

## Revision 9

Guide: [Timers, data jobs and snapshots](REVISION9.md)

18 operations: `TimerSet`, `TimerList`, `TimerAcknowledge`, `TimerCancel`, `DataJobSubmit`, `DataJobList`, `DataJobGet`, `DataJobCancel`, `DataJobRelease`, `ClientRegionSnapshot`, `ServerRegionSnapshotFull`, `ServerActorNavigate`, `ServerActorNavigationGet`, `ServerActorHeldItemSet`, `ServerActorHeldItemGet`, `ServerActorEffectsGet`, `ServerActorEffectSet`, `ServerActorEffectsClear`

## Revision 8

Guide: [GPU, jobs and world tools](REVISION8.md)

19 operations: `GpuBufferWriteBatch`, `GpuResourcesGet`, `GpuLayersGet`, `GpuProfileEnable`, `GpuProfileGet`, `ReplayJobCancel`, `ReplayJobsGet`, `CustomScreenGet`, `CustomScreenButtonsReplace`, `ServerRegionRead`, `ServerBlocksApply`, `ServerActorTraitsGet`, `ServerActorTraitsSet`, `ServerRecipeRegister`, `ServerRecipeList`, `ServerRecipeRemove`, `ServerContentOwned`, `RemoteApiGet`, `ServerClientApiGet`

## Revision 7

Guide: [Lighting and server actors](REVISION7.md)

16 operations: `ClientFullbrightSet`, `ClientLightingGet`, `ClientBlockLightingReplace`, `ClientLightSampleAt`, `ClientPointLightsReplace`, `ClientPointLightsGet`, `ServerActorSpawn`, `ServerActorQuery`, `ServerActorGet`, `ServerActorPoseSet`, `ServerActorAppearanceSet`, `ServerActorVitalsSet`, `ServerProjectileSpawn`, `ServerFallingBlockSpawn`, `ServerCrystalSpawn`, `ServerActorTypes`

## Revision 6

- `ClientPerformanceGet`: Read effective FPS cap and renderer plus configured graphics and pacing policy. Frame time is estimated from sampled FPS, not an individual GPU timestamp
- `MomentsStatus`: Inspect opt-in status and bounded replay history without exposing raw packets
- `MomentsSave`: Queue a moment save on the main thread. Requires user opt-in and a live buffer; does not enable capture or change settings. Success means queued, not written
- `ServerTickMetricsGet`: Read recent server tick processing durations and target rate. Zero samples means no timing data yet

## Revision 5

Guide: [Retained graphics](REVISION5.md)

13 operations: `GfxLayerConfigure`, `GfxLayerGet`, `GfxLayerList`, `GfxUsageGet`, `GfxLayerPatchVertices`, `GfxLayerPatchCommands`, `BatchRead`, `BatchApply`, `BatchSupported`, `ResourceLayerList`, `ResourceLayerRead`, `ResourceLayerFiles`, `ClientExit`

## Revision 4

Guide: [Client automation](AUTOMATION.md)

36 operations: `ReplaySubmit`, `ReplayResult`, `ReplayStatus`, `ReplayTimelineGet`, `LocalActorSpawn`, `LocalActorUpdate`, `LocalActorGet`, `LocalActorRemove`, `LocalActorList`, `ClientHeadless`, `ServicePublish`, `ServiceRemove`, `ServiceList`, `PluginProfileGet`, `PluginProfileReset`, `PluginReloadSelf`, `PluginProfileEnable`, `RuntimeAssetsReplace`, `RuntimeAssetsList`, `AudioVoiceStart`, `AudioVoiceUpdate`, `AudioVoiceSeek`, `AudioVoiceStop`, `AudioVoiceList`, `AudioMixerGet`, `AudioMixerSet`, `ScreenReplace`, `ScreenReplaceList`, `ScreenCloseCustom`, `VirtualSectionSet`, `VirtualChunkRemove`, `LocalActorMove`, `LocalActorVariableSet`, `LocalActorVariableRemove`, `PostEffectGet`, `PostEffectAvailable`

1 event: `ScreenReplaceFrame`

## Revision 3

Guide: [Content mods](content-mods.md)

7 operations: `ContentEntityRegister`, `ContentItemRegister`, `ContentBlockRegister`, `ContentBiomeRegister`, `ContentUnregister`, `ContentList`, `ModChannelSend`

3 events: `ChunkGenerated`, `ModChannel`, `ContentAnnounced`

## Revision 2

Guide: [Camera, block rendering and animation](camera-blocks-animation.md)

9 operations: `CameraDetach`, `CameraDetachGet`, `BlockRemapSet`, `BlockRemapClear`, `BlockRemapState`, `EntityBonePose`, `EntityBonePoseClear`, `AnimationStyleSet`, `HandState`

## Revision 1

The first release: 241 operations and 76 events. See [Operations by area](OPERATIONS.md).
