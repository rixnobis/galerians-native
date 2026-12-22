math.randomseed(541)
return function(case, gpr, memory)
    if case > 100 then return end
    local by = math.random(0, 3)
    gpr[4], gpr[5], gpr[6] = 0x801c1778 + by * 6336, 0x801c1778 + (by + math.random(1, 3)) % 4 * 6336, math.random(0, 0x7fffffff)
    memory.u16(tonumber(gpr[4]) + 0x1814)[0], memory.u16(tonumber(gpr[4]) + 0x72)[0] = math.random(0, 4095), math.random(0, 99)
    return 'any'
end
