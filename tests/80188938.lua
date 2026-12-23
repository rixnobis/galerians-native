math.randomseed(887)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 30 then return end
    memory.u16(0x801acaa8)[0], gpr[4] = math.random(0, 1), math.random(0, 2)
    for i = 0, 2 do memory.u32(0x801acaac)[i] = math.random(0, 1) end
    for i = 0, 8 do memory.u16(tonumber(memory.u32(0x801eb554)[0]))[i] = math.random(0, 4096) end
    return 'any'
end
