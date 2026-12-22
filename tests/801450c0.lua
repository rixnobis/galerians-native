math.randomseed(42)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(-1, 8) % 0x100000000
    for i = -1, 8 do
        memory.u32(0x80011880 + i * 8)[0] = math.random(0, 2)
        memory.s16(0x80011884 + i * 8)[0] = i
    end
    return 'random'
end
