math.randomseed(39)
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 31 do
        memory.u16(0x801c1468)[i] = math.random(0, 0xffff)
        memory.u16(0x801c00b0)[i] = math.random(0, 0xffff)
        memory.u16(0x801929f8)[i % 8] = math.random(0, 0xffff)
    end
    memory.u16(0x801c0108)[0] = 5
    return 'random'
end
