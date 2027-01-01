# Client API revision 19

[Schema](../../api/services/64_runtime_layers.papi) · [Limits](../CLIENT-COVERAGE.md) · [Revision 18](REVISION18.md)

| Operation | Permission | Behavior |
| --- | --- | --- |
| GameRuntimeGet | No extra permission | Read the client phase and latest Android game and power information. |
| FramePolicyGet | No extra permission | Read the configured FPS, effective real-frame ceiling, VSync setting, reported display Hz and Android battery policy flag. Zero FPS means uncapped. VSync and external display limits still apply. |
| BenchmarkPresets | No extra permission | Discover the built-in names and default distances and actor counts for BenchmarkStart. Check supported before starting. |
| GpuLayerVisibility | Gpu | Hide or show 1–16 distinct owned layers atomically. Hidden layers retain their commands and budget. Hidden one-shot layers wait until visible. |
| GpuHiddenLayers | Gpu | Enumerate the caller's hidden layer names. GpuLayersGet still lists all owned layers. |
| GpuLayerMove | Gpu | Change the stage and z of an existing layer without resending commands. Choose a stage compatible with your stream and its depth inputs. |
| PackStackGet | Files | Read the configured pack names in order. Use PackStackSet for replacement. InstalledPacks lists available files separately. |

## GameRuntimeGet

Phase values are 0 menu or inactive, 1 loading, 2 local play, 3 online play and 4 replay. Phase is available on all platforms. Android SDK is zero elsewhere. Android game mode values are 0 unsupported or unavailable, 1 standard, 2 performance, 3 battery and 4 custom. Game mode is distinct from the player's survival or creative mode.

Battery saver reports system power saving separately from game mode. Thermal status is the Android thermal status code or -1 when unavailable. Android telemetry is sampled on phase changes and roughly every two seconds during play. The activity refreshes the selected mode on resume. A true stateReported means the framework call returned successfully for the sampled phase. It cannot confirm Samsung Game Booster recognition.

## Checks

The SDK tests cover the revision 19 wire operations. Isolated tests used substitute Android services, SDL, JNI and shader reflection to check lifecycle, status propagation, throttling, invalid batches, one-shot visibility and movement. Physical Samsung recognition and full Android builds still need device testing.
