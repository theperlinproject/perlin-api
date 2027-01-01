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
