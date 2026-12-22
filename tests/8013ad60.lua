-- Begins with a state of 801471f4.
math.randomseed(596)
return function(case, gpr, memory)
    if case > 60 then return end
    for i = 0, 100 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    for i = 0, 61 * 29 - 1 do memory.u32(0x801c15f0)[i] = math.random(0, 0x7fffffff) end
    gpr[5], gpr[6] = 0x80010000, case % 4 == 0 and math.random(-1, 2) % 0x100000000 or 29
    return case % 4 == 0 and 'few' or 'all'
end
