math.randomseed(262)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[7] = case % 2
    gpr[6] = math.random(1, 1000)
    for i = 0, gpr[5] % 65536 - 1 do
        local part = gpr[4] + i * 244
        for k = 0, 8 do memory.s16(part + 0x88)[k] = math.random(-4096, 4096) end
        for k = 0, 2 do memory.s32(part + 0x9c)[k] = math.random(-4000, 4000) end
    end
    return case % 2 == 1 and 'each its own matrix' or 'all the first one\'s'
end
