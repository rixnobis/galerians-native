math.randomseed(18)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4] = 0x80010000
    memory.u32(0x8001003c)[0] = math.random(0, 0xff)
    memory.s16(0x801af28c)[0] = math.random(-2, 33)
    memory.u16(0x801acb64)[0] = math.random(0, 0xffff)
    return 'random'
end
