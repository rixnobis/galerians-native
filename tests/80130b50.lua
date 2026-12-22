-- Begins with a state of 80130c68.
math.randomseed(584)
-- The bank is the one of that state: the library needs its samples loaded.
return function(case, gpr, memory)
    if case > 200 then return end
    local actor, player, number = 0x801c1778 + 6336, 0x801c1778, math.random(0, 2) * math.random(0, 3)
    local record, from = memory.u32(0x801bfc98 + number * 20), math.random(0, 3)
    record[0] = tonumber(gpr[4])
    for i = 0, 3 do record[1 + i] = (from + i) % 4 end
    gpr[4] = actor
    memory.s16(actor)[0] = number
    memory.s32(actor + 0x17c8)[0] = (memory.s32(player + 0x218)[0] + math.random(-3000, 3000)) * 4096 + math.random(0, 4095)
    memory.s32(actor + 0x17d0)[0] = (memory.s32(player + 0x220)[0] + math.random(-3000, 3000)) * 4096 + math.random(0, 4095)
    memory.u16(0x801bf7e8)[0] = math.random(15, 24)
    return number == 0 and 'everywhere' or 'at a place'
end
