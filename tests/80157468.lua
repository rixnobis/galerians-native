math.randomseed(537)
return function(case, gpr, memory)
    if case > 2000 then return end
    local player, heading, place = 0x801c1778, 0x80010000, 0x80010010
    gpr[4], gpr[7] = heading, place
    gpr[5], gpr[6] = math.random(0, 9) == 0 and 0 or math.random(1, 20), math.random(100, 2048)
    memory.u16(heading)[0] = math.random(0, 3) == 0 and math.random(0, 0xffff) or math.random(0, 4095)
    for i = 0, 2 do memory.s16(place)[i] = memory.s32(player + 0x218)[i] + math.random(-3000, 3000) end
    return gpr[5] == 0 and 'only looks' or 'turns'
end
