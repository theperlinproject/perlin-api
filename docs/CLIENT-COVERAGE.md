# What plugins cannot do

The API covers nearly everything the client shows and does; [Operations by area](README.md#reference) lists it. This page lists what stays closed, so you do not search for it. Some limits exist for safety, some follow from the game, and some are simply not built.

## Closed on purpose

| Not possible | Why, and what to use |
| --- | --- |
| Reading or writing the memory of the game | Plugins run in a sandbox. Everything goes through operations |
| Files outside the plugin's folder and the shared folders | `fs::` reaches the plugin's own folder. With `files` it also copies to and from screenshots, resource packs and shader packs |
| The account, its tokens and typed passwords | Never reachable, with any permission |
| The graphics driver, barriers and synchronisation | One wrong call hangs the GPU for every program. The [GPU API](gpu.md) runs your own shaders and synchronises for you. `native` returns device handles as numbers, for identification only |
| Keyboard or mouse input for other programs | Input operations act on the game only |
| Installing updates of the game | `UpdateStatusGet` and `UpdateChoicesGet` read the updater; the player decides |
| Starting a mod without the player | A mod that asks for a dangerous permission waits for approval, see [Manifest](manifest.md#permissions) |

## Limits of the game

| Limit | Details |
| --- | --- |
| The server decides | Client operations change what this client shows and sends. They cannot change a world, inventory or position the server does not agree with |
| No answer without a reply | `InventoryReceipts` reads the replies the server sends. Where a protocol sends none, there is nothing to read |
| Recipes of Java servers | Discovery uses the data of Java 1.20.1 |
| Block entity contents | `BlockEntityDetailsGet` sets `itemsKnown` to false when the server has not sent them |
| Garbage collection | The client is native code and has none. `MemoryTrim` is the nearest thing |

## Not built

| Missing | Nearest thing today |
| --- | --- |
| Inserting passes at any point of the renderer | GPU layers at three stages, `PostEffectSet`, shader packs |
| Rewriting an installed pack archive | `RuntimeAssetsReplace` and `JsonUiPatch` lay files over the active packs; `ClientPackExport` saves them as a zip file |
| Editing animation controllers | Clips, bone poses and numeric variables |
| Custom blocks with states or their own collision shape | A custom block has one state and takes its shape from its base |
| More than one custom dimension in a save | One, see [Revision 10](revisions/REVISION10.md#actors-and-generation) |
| New goals for mob AI | Turn AI off with the traits and steer the mob from `Tick` |
| Threads inside a plugin | [Background tasks](background.md) and data jobs |
| A debugger for plugins | The log, `ClientEventTrace`, the [profiler](EXTENSIONS.md#services-and-development) and F3+M |

Every operation can still answer `Unavailable`, for example outside a world or on an edition without the feature. Check the result of each call.

Something else missing? Operations can be added at any time without breaking a plugin, see [Contributing](contributing.md).
