math.randomseed(782)
return function(case, gpr, memory)
    if case > 100 then return end
    memory.u16(0x801acaa8)[0] = case % 8 > 0 and 1 or math.random(0, 2)
    for i = 0, 8 do memory.u16(0x801e2560)[i] = math.random(0, 4096) end
    for i = 0, 8 do memory.u16(tonumber(memory.u32(0x801eb554)[0]))[i] = math.random(0, 4096) end
    gpr[4], gpr[5] = math.random(0, 2), math.random(0, 2)
    return gpr[5] == 0 and 'off' or 'on'
end
