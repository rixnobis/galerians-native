math.randomseed(259)
return function(case, gpr, memory)
    if case > 300 then return end
    memory.u32(gpr[4] + 0x14)[0] = 0x80010000
    memory.u8(gpr[4])[17] = math.random(0, 9)
    for i = 0, 9 do
        for k = 1, 9 do memory.s16(0x80010000 + i * 20)[k] = math.random(-4000, 4000) end
        local first = memory.u16(0x80010000 + i * 20)
        first[0], first[1], first[2] = math.random(100, 2000), math.random(0, 400), math.random(1000, 20000)
    end
    return 'any'
end
