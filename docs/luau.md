# Lua scripting in Perlin

Perlin uses **Luau**, a language based on Lua. Both `.lua` and `.luau` run in the same client sandbox. You only need a text editor and a Perlin build with scripting enabled. No SDK, compiler or build command is required.

Still deciding? See [Lua or WebAssembly?](languages.md).

## Write your first script

1. Open **Mods → Open Mods Folder**. Create a plain text file named `Hello.lua`. Check that the editor did not append `.txt`.
2. Paste the code below and save. The client discovers the file automatically.
3. Join a world. You should see a short notification that says **Ready to play**.
4. Open **Mods → Hello → Edit Script**. Change the text or duration and press **Save**. Reconnect to trigger the notification again.

```luau
papi.on("Connected", function()
    papi.Toast({text = "Ready to play", ms = 3000})
end)
```

`papi.on` registers the function that runs when you connect. `papi.Toast` asks Perlin to show a notification. Its duration is in milliseconds, so 3000 means three seconds. Saving reloads the code. The callback waits for the next connection.

## Try a change without reconnecting

Copy [Coordinates.luau](../examples/luau/Coordinates.luau) into `mods/` or create it with the following code.

```luau
-- Change the key in Perlin's bindings, or edit this fallback before installing.
papi.on("Load", function()
    papi.KeyRegister({id = "where", label = "Show my coordinates", fallback = "key.keyboard.k"})
end)

papi.on("Key", function(key)
    if key.id ~= "where" or not key.down then return end
    local player = papi.PlayerState()
    if not player or not player.connected then return end
    local position = string.format("X %d   Y %d   Z %d",
        math.floor(player.x), math.floor(player.y), math.floor(player.z))
    papi.Toast({text = position, ms = 4500})
end)
```

Press **K** in a world with chat and menus closed. Change `4500` to `8000`, save and press **K** again. The notification now stays visible for eight seconds. The key can be rebound in Perlin. A saved binding overrides the fallback in the file.

The `Load` callback runs once each time the script starts. The `Key` callback ignores other bindings and key releases. Only then does the script read the player and display the three coordinates. It does no work on idle frames.

## Edit while playing

- Open **Mods**, select the script and choose **Edit Script**. If a settings panel is open, switch to **Details** first. Save with **Ctrl+S** or **Save**. The editor checks for external changes before replacing the file.
- An external editor can save directly in `mods/`. **Hot Reload On Save** checks for file changes about every half second. **Reload Mod** forces a reload. Disabling a mod unloads it and releases its registrations.
- Every reload starts a fresh VM. A syntax error stops the script and appears in the mod details. Correct it and save again. Save persistent data through the storage API.
- Both `.lua` and `.luau` use Luau. A loose script stays in place. Use unique filenames. For a folder, put the entry file in `manifest.json` under `main`. A loose `example.lua` can use `example.json` for the same [permissions and settings](manifest.md). Unpack archives before editing.

## Calls and events

```luau
papi.on("ChatSending", function(event)
    if event.text ~= "/whereami" then return false end
    local player, status = papi.PlayerState()
    if player then
        papi.Toast({text = string.format("%.1f, %.1f, %.1f", player.x, player.y, player.z), ms = 4000})
    end
    return true
end)
```

Use the names in the [reference](README.md#reference). Each operation takes a single request table or no argument. Missing fields use schema defaults. A successful call returns its response or `true` for a void operation. Failure returns `nil, status`. Compare with `papi.Enum.Status.Denied` or `papi.Enum.Status.UnknownOp`. Check `papi.Capabilities()` for host support. Server-only operations require a server host. The Luau integration runs on the client.

- `papi` and `perlin` refer to the same read-only table. Use `papi.Op`, `papi.Event`, `papi.Enum` and `papi.ApiRevision` for IDs, enums and version checks.
- Register one callback per event by name or numeric ID. Registering again replaces it. Use `papi.on("Frame", nil)` to unsubscribe. Return true to cancel a cancellable event. Register commands or keys during `Load`. Release script-specific state during `Unload`.
- Arrays and lists are one-based. Pairs use indices 1 and 2. Bytes are binary strings. Requests also accept buffers. For integers outside the exact Luau number range use decimal strings. Use bracket notation for reserved field names such as `value["end"]`.
- `papi.raw(papi.Op.Clock, "")` exchanges binary payloads directly. Ordinary scripts can use `papi.Clock()`.
- Load `sdk/luau/perlin.d.luau` as a global definition file in a Luau language server. The file is generated with the SDK.

## Performance and limits

The client compiles source once per load. Only subscribed events cross into the VM. The wire descriptors are shared, and each VM reuses its request and response buffers. Prefer key or tick callbacks over frame polling. The in-game editor handles up to 256 KiB. The runtime accepts up to 2 MiB of source, limits the VM allocator to 64 MiB and caps individual wire buffers at 32 MiB. The VM checks a two-second startup deadline and a 250 ms callback deadline at interruption points. The client's normal mod budgets also apply.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| The script is missing | Confirm the actual file extension and give the file a unique name. Check the Mods search and filters. |
| An edit has no effect | Save the installed file, enable **Hot Reload On Save** or choose **Reload Mod**. Trigger the event again. |
| The script stopped | Read the line number in Mods, fix the syntax or runtime error, then save again. |
| The editor detects a conflict | Copy your changes, reopen the updated file and merge them. Perlin preserves the newer disk contents. |
| An operation returns `nil` | Inspect the second return value. Check permissions, connection state and whether this host implements the operation. |
| A global such as `io` is missing | Use `papi.StorageRead` and `papi.StorageWrite` for files in the mod's storage directory. |

See [world labels, beams, springs and offscreen capture](revisions/REVISION29.md#using-the-client-operations) for client rendering examples.
