math.randomseed(29)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x80010000
    gpr[5], gpr[6] = math.random(-0x40000000, 0x40000000) % 0x100000000, math.random(-0x40000000, 0x40000000) % 0x100000000
    for i = 0, 0x61f do memory.u32(0x80010000)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    return 'random'
end
