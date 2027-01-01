# Manifest and permissions

## Manifest

The manifest is `manifest.json` in the folder of the mod, or `name.json` next to a loose `name.wasm`, `name.lua` or `name.luau`. It is optional and also holds the `settings`, see [Settings](settings.md):

```json
{
  "name": "Speedometer",
  "description": "Shows your speed.",
  "version": "1.0.0",
  "author": "You",
  "website": "https://example.com",
  "target": ["client"],
  "permissions": ["network", "files", "packets", "control", "native", "sockets", "microphone", "clipboard", "window", "gpu"],
  "update_url": "https://api.github.com/repos/owner/repo/releases/latest"
}
```

`pack_icon.png` or `icon.png` in the folder, or `name.png` next to a loose `.wasm`, is the icon in the Mods screen. `main` names the `.wasm` when there are several. `dependencies` lists mods that must load first, see [Revision 10](revisions/REVISION10.md#load-dependencies).

### Auto-update (`update_url` / `update`)

Mods never get direct write access to `mods/`. Instead, a mod may opt into host-managed updates using either the
shorthand `update_url` string or an `update` object:

```json
{
  "update": {
    "url": "https://api.github.com/repos/owner/repo/releases/latest",
    "asset": "my-mod.perlinmod"
  }
}
```

- **`url` / `update_url`**: Must be a valid `https://` URL (no whitespace, control characters, userinfo, or
  loopback/private IP hosts). GitHub Releases JSON endpoints (`/repos/<owner>/<repo>/releases/latest`) are supported
  natively.
- **`asset`** *(optional)*: Exact release asset filename to download. When omitted, the host matches
  `<id>.perlinmod`, `<id>-*.perlinmod`, or `<id>_*.perlinmod`.
- **Verification**: The host compares the release `tag_name` (semver, optional leading `v`) against the manifest
  `version`, verifies the downloaded file is a valid `.perlinmod` archive (and checks `digest` when provided as
  `sha256:<hex>`), stages it, and atomically replaces it in `mods/` (or swaps on next restart if locked).
- **Backwards compatibility**: Both `update_url` and `update` are optional. Existing manifests without them load and
  run unchanged.

### Target

`target` says which programs the mod is for: `["client"]` (the game), `["server"]` (a server such as Perlite) or
`["client", "server"]` (one `.wasm` that runs on both, checking `game::meta()` for where it is). A host refuses to load a
mod whose target does not name it, and says so in its log and Mods screen, so a server mod dropped into the game's mods
folder (or a client mod into a server's) never runs half-working against operations its host does not have.

A manifest without `target`, or a mod without a manifest, is taken as both (that is how every mod before revision 3
behaved). Content mods ship as a pair: a server mod that registers the content (`target: ["server"]`) and a client mod
that draws it (`target: ["client"]`), see [Content mods](content-mods.md).

## Permissions

The API exposes everything the game knows and can do. Only the dangerous operations are gated: those that act on your behalf or leave your machine have to be declared in the manifest and are shown in the Mods screen. Everything else (reading state, drawing, local messages, settings, storage in the plugin's own folder) is always allowed.

| Permission | Allows |
| --- | --- |
| *(always)* | player, inventory, world, blocks, entities, player list, options (read), screen and input state, translations, HUD drawing, local messages, toasts, titles, sounds, commands, key binds, storage |
| `control` | sending chat and commands, hotbar and inventory actions, swinging, using items, attacking, interacting, breaking blocks, looking, driving movement inputs, jumping, respawning, leaving the game, changing options, plugin-owned lighting and fullbright (rev 7) |
| `network` | HTTPS requests, `act::open_url`, downloads |
| `files` | `fs::copy`, `fs::move` and (with `network`) `net::download` between the mod's own folder and the game's screenshot, resource-pack and shader-pack folders; never overwrites a game file |
| `packets` | sending raw protocol packets (any id), dropping incoming or outgoing packets by id, injecting packets as if the server had sent them |
| `native` | `gfx::native_handles()`: the window and graphics-device handles |
| `sockets` | `live::open_tcp` and `live::open_websocket`: raw TCP, TLS and WebSocket connections to addresses on the internet |
| `microphone` | `live::mic_start`: recording from the microphone |
| `clipboard` | `live::clipboard()`: reading the system clipboard |
| `window` | `live::window` and `live::window_title`: fullscreen and the window title |
| `gpu` | The `gpu::` calls: running your own shaders on the game's graphics device and drawing under or over the HUD, see [Drawing with the GPU](gpu.md) |
| `storage` | always granted; reads and writes under `<data dir>/mods/<name>.data/` only |

An operation without its permission returns `Error::denied()` instead of running.

**Approval.** A mod that asks for `network`, `files`, `control`, `packets`, `native`, `sockets`, `microphone`, `clipboard`, `window` or `gpu` is never enabled just because it was dropped into the folder. It shows as *Needs approval* in the Mods screen, with a plain-language list of what it asks to do, and starts only after you press **Allow & Enable**. The approval covers exactly the permissions it asked for; a later update that asks for more switches it off again until you approve it. Mods that only use the always-allowed operations start right away.

## Sandbox

* Plugins have no file, socket or process access of their own; of WASI only stdout/stderr (to the log), clocks and random numbers work. Everything goes through the host calls in `perlin/*.hpp`.
* Storage paths are relative to the plugin's own folder; `..`, absolute paths, backslashes and colons are rejected.
* Sockets (`sockets` permission) are TCP, TLS and WebSocket only, at most 8 per plugin, 4 MiB per message and 16 MiB queued; TLS and `wss` verify the server certificate against the system store.
* HTTP is HTTPS only, never follows redirects, blocks loopback, private and link-local addresses, caps responses at 4 MiB and allows six requests at a time.
* The account file (`auth.json`) and its tokens are never reachable. `game::options_json()` lists only a fixed set of settings, and `playerName`, `server`, `texturePack` and `shaderPack` are read-only.
* A plugin handles one event at a time. An event that computes for more than 250 ms (less for some events) or has not finished after 2 seconds stops the plugin: its commands, keys and layers are removed, and the Mods screen shows it as unresponsive until you reload it. Time spent waiting for a busy processor does not count. Where plugins are interpreted, one that is stuck in a loop cannot be interrupted and keeps one thread busy until the game closes. See [Speed and platforms](performance.md#time-limits).
