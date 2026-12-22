math.randomseed(292)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80191e88)[0] = math.random(0, 3)
    local same = case % 3 == 0 and 16 or math.random(1, 16)
    for i = 0, 16 do memory.s16(0x80010000 + i * 28)[0] = i < same and 5 or math.random(0, 5) end
    return same == 16 and 'all the same' or 'any'
end
