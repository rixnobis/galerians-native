math.randomseed(237)
return function(case, gpr, memory)
    if case > 60 then return end
    local actor = tonumber(gpr[4])
    gpr[6] = case % 2
    gpr[5] = math.random(1, 1000)
    for i = 1, memory.s16(actor + 0x1398)[0] - 1 do
        local part = actor + 0x88 + i * 244
        for k = 0, 8 do memory.s16(part + 0x88)[k] = math.random(-4096, 4096) end
        for k = 0, 2 do memory.s32(part + 0x9c)[k] = math.random(-4000, 4000) end
    end
    return case % 2 == 1 and 'lit' or 'not lit'
end
