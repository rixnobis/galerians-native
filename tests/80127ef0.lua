-- Begins with a state of 801471f4.
math.randomseed(568)
return function(case, gpr, memory)
    if case > 60 then return end
    local bits = 0x80010000
    gpr[4], gpr[5] = bits, math.random(0, 3)
    for i = 0, 23 do memory.u32(bits + 0x698)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    return 'any'
end
