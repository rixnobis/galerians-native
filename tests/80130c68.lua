-- The bank is the one of the captured state, the rest is made up: the library needs its samples loaded.
math.randomseed(529)
return function(case, gpr, memory)
    if case > 300 then return end
    local voice, player = math.random(-1, 23), 0x801c1778
    gpr[5], gpr[6] = math.random(0, 3), voice % 0x100000000
    gpr[7] = (memory.s32(player + 0x218)[0] + math.random(-3000, 3000)) % 0x10000
    memory.u32(tonumber(gpr[29]) + 16)[0] = (memory.s32(player + 0x220)[0] + math.random(-3000, 3000)) % 0x10000
    memory.u16(0x801bf7e8)[0] = math.random(15, 24)
    return voice < 0 and 'next voice' or 'this voice'
end
