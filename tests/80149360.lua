math.randomseed(190)
return function(case, gpr, memory)
    if case > 1500 then return end
    local scene, player = 0x801af308, 0x801c1778
    local full = case % 5 == 0
    gpr[4] = math.random(0, 1) == 0 and math.random(0, 1200) or math.random(0, 70000)
    memory.u16(scene + 0x664)[0], memory.u16(scene + 0x666)[0] = math.random(0, 100), math.random(0, 998)
    memory.u16(scene + 0x668)[0] = full and 1 or 0
    memory.u16(0x801e2282)[0] = math.random(0, 60000) * (math.random(0, 1) * 9 + 1) % 65530
    memory.s16(player + 0x1824)[0] = math.random(-1, 5)
    local flags = memory.u32(player + 0x1858)
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x800000)), math.random(0, 9) == 0 and 0x800000 or 0)
    return full and 'full' or 'filling'
end
