math.randomseed(34)
return function(case, _, memory)
    if case > 100 then return end
    for i = 0, 11 do memory.u16(0x801c00f0)[i] = math.random(0, 0xffff) end
    memory.s16(0x801c0108)[0] = math.random(-1, 2)
    return 'random'
end
