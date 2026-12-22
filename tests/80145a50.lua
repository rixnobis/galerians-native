math.randomseed(532)
return function(case, gpr, memory)
    if case > 300 then return end
    local actor, heading = tonumber(gpr[4]), math.random(0, 4095)
    local same = math.random(0, 3) == 0
    memory.s16(actor + 0x1814)[0], gpr[5] = heading, (same and heading or math.random(0, 4095)) + math.random(0, 1) * 0x10000
    memory.u32(actor + 0x1858)[0] = math.random(0, 0x7fffffff)
    return same and 'nothing to turn' or 'any'
end
