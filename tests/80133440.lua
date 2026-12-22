-- Begins with a state of 801321dc.
math.randomseed(592)
return function(case, gpr, memory)
    if case > 100 then return end
    local part, matrix = tonumber(gpr[4]) + 0x88 + math.random(1, 17) * 244, 0x80010000
    memory.u32(0x801e258c)[0] = case % 2
    for k = 0, 9 do memory.s16(matrix)[k] = math.random(-4096, 4096) end
    for k = 0, 2 do memory.s32(matrix + 20)[k] = math.random(-4000, 4000) end
    gpr[4], gpr[5], gpr[6] = matrix, part + 4, math.random(1, 1000)
    return 'set ' .. case % 2
end
