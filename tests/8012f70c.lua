math.randomseed(312)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80191e88)[0] = math.random(0, 5)
    memory.u32(0x80191e8c)[0] = 100000
    local same = math.random(1, 5)
    for i = 0, 16 do
        local bank = 0x80010000 + i * 28
        for k = 0, 6 do memory.u32(bank)[k] = math.random(0, 5000) end
        memory.s16(bank)[0], memory.s16(bank)[1] = i < same and 5 or 6, -1
    end
    return 'no samples'
end
