-- Begins with a state of 801471f4.
math.randomseed(569)
return function(case, gpr, memory)
    if case > 600 then return end
    local bits = 0x80010000
    gpr[4], gpr[5], gpr[6] = bits, math.random(0, 191) + math.random(0, 1) * 0x10000, math.random(0, 3) + math.random(0, 1) * 0x10000
    for i = 0, 23 do memory.u32(bits + 0x698)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    return 'list ' .. math.floor(gpr[5] % 0x10000 / 64)
end
