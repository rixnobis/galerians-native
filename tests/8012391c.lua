math.randomseed(231)
return function(case, gpr, memory)
    if case > 300 then return end
    memory.u32(0x801af308 + 0x14)[0] = 0x80010000
    memory.u8(0x801af308)[17] = math.random(0, 9)
    for i = 0, 199 do
        for k = 1, 9 do memory.s16(0x80010000 + i * 20)[k] = math.random(-4000, 4000) end
        memory.u16(0x80010000 + i * 20)[0] = math.random(100, 2000)
    end
    return 'any'
end
