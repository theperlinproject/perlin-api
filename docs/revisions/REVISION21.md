# Perlin API revision 21

[Wire contract](../../api/gameplay/66_maps_actor_watch.papi) · [Limits](../CLIENT-COVERAGE.md) · [Shared bindings](REVISION20.md)

## Input

ClientBindMany assigns a single input to several actions. ClientAlternatesSet replaces up to eight extra bindings on one action without changing its primary bindings. Use canonical input names and pass an empty list to clear the extras. ClientAlternatesGet reads them back. ClientBoundActions includes alternate matches.

## Map and actor state

ClientMapList enumerates cached maps. ClientMapRegion reads row-major pixels and a revision for a rectangle of up to 262144 pixels. Compare revisions before combining tiles.

ActorWatchSet selects one actor and up to 64 numeric variable names per plugin. ActorWatchGet returns a sequence and available numeric values from pose evaluation. Sequence zero means no sample yet. An actor outside the render path may have no update. Clear the watch with an empty list.

## Diagnostics

MixerMonitorRead arms a short capture of the game mix. Poll for up to 4096 stereo frames, returned as interleaved floats with sample rate and sequence. Zero stops capture. ClientEventTrace returns up to 512 recent event records for the calling plugin. Pass the last sequence as after and use a zero limit to clear and stop tracing. Records include timing and size without payload contents.

## Forms, books and assets

Use the current form token with FormFocus and FormFieldText for editable form fields. Field −1 clears focus. BookDraftReplace validates a complete plain-text draft of one to 50 pages before replacing it. Signing is separate. ClientPackExport returns a ZIP of the calling plugin's overlay. Pass an empty name for a flat archive or a folder name to wrap it.

Map reads need no extra grant. Export requires Files. All other revision 21 calls require Control.
