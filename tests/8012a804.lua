math.randomseed(305)
return function(case, gpr, memory)
    if case > 200 then return end
    memory.s16(tonumber(gpr[4]) + 0x56)[0] = math.random(0, 1)
    memory.u16(0x801ac8dc)[0] = math.random(0, 0xffff)
    if case % 4 == 0 then memory.u32(tonumber(gpr[4]) + 0x5c)[0] = 0 end
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    gpr[5], gpr[6] = math.random(0, 300), math.random(0, 220)
    return case % 4 == 0 and 'no text' or 'text'
end
