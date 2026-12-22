math.randomseed(201)
return function(case, gpr, memory)
    if case > 1500 then return end
    local scene, player = 0x801af308, 0x801c1778
    local actor = player + math.random(0, 3) * 6336
    gpr[4], gpr[5] = actor, math.random(0, 3) + math.random(0, 1) * 0x50000
    memory.u16(0x801af994)[0] = math.random(0, 4)
    memory.u16(actor + 0x182e)[0] = math.random(0, 9) == 0 and math.random(0, 65535) or math.random(0, 820)
    memory.u16(scene + 0x664)[0], memory.u16(scene + 0x666)[0] = math.random(0, 100), math.random(0, 998)
    memory.u16(scene + 0x668)[0] = math.random(0, 4) == 0 and 1 or 0
    memory.s16(player + 0x1824)[0] = math.random(0, 5)
    return 'rate ' .. gpr[5] % 0x10000
end
