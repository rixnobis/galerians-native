-- Begins with a state of 801471f4.
math.randomseed(571)
return function(case, gpr, memory)
    if case > 60 then return end
    local picture = 0x80010000
    for i = 0, 800 do memory.u32(picture)[i] = math.random(0, 0x7fffffff) end
    memory.u16(picture)[1], memory.u16(picture)[2], memory.u16(picture)[3] = math.random(0, 2), math.random(1, 20) * 4, math.random(1, 16)
    gpr[4], gpr[5], gpr[6] = picture, math.random(320, 900), math.random(0, 400)
    return 'mode ' .. memory.u16(picture)[1]
end
