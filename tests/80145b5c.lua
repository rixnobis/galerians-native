math.randomseed(530)
return function(case, gpr, memory)
    if case > 500 then return end
    local actor, heading = tonumber(gpr[4]), math.random(0, 4095)
    local same = math.random(0, 3) == 0
    memory.s16(actor + 0x1814)[0], gpr[5] = heading, (same and heading or math.random(0, 4095)) + math.random(0, 1) * 0x10000
    memory.u16(actor + 0x1818)[0] = math.random(1, 0xffff)
    return same and 'nothing to turn' or 'any'
end
