-- Begins with a state of 801471f4.
math.randomseed(588)
return function(case, gpr, memory)
    if case > 100 then return end
    -- Four sequences that aren't being played, for the library to find.
    for i = 0, 3 do memory.u32(0x801ccbf8)[i] = 0x80010000 + i * 0x200 end
    for i = 0, 511 do memory.u32(0x80010000)[i] = 0 end
    for i = 0, 3 do memory.u32(0x80010000 + i * 0x200)[22] = math.random(1, 0x7fffffff) end
    local banks, which = 0x80012000, math.random(0, 3)
    for i = 0, 3 do memory.s16(banks + i * 28)[10] = (i + case) % 4 end
    gpr[4], gpr[5] = banks, which + math.random(0, 9) * 0x10000
    gpr[6] = math.random(0, 127) + math.random(0, 9) * 0x10000
    return 'any'
end
