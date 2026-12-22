math.randomseed(40)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80010000)[0] = math.random(0, 11)
    memory.s16(0x80010004)[0] = math.random(-2, 1)
    for i = 0, 11 do memory.u32(0x801c1768)[i] = math.random(1, 0xffff) end
    return 'random'
end
