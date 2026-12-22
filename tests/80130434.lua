math.randomseed(212)
return function(case, gpr, memory)
    if case > 500 then return end
    -- Four sequences that aren't being played, for the library to find.
    for i = 0, 3 do memory.u32(0x801cbbf8)[i] = 0x80010000 + i * 0x200 end
    for i = 0, 511 do memory.u32(0x80010000)[i] = 0 end
    for i = 0, 3 do memory.u32(0x80010000 + i * 0x200)[22] = math.random(1, 0x7fffffff) end
    for i = 0, 3 do
        memory.u32(0x801bfa30 + i * 28)[4] = math.random(0, 1) * 0x80012000
        memory.s16(0x801bfa30 + i * 28)[10] = i
    end
    for i = 0, 6 do
        local record = memory.s16(0x801bfbe8 + i * 24)
        record[2], record[4] = math.random(-1, 3), math.random(0, 23)
        record[9], record[10] = math.random(0, 127), math.random(0, 127)
    end
    return 'any'
end
