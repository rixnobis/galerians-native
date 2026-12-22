math.randomseed(481)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5] = 0x801af308, math.random(2, 10)
    for i = 0, 17 do memory.s16(0x801ae184)[i * 2], memory.s16(0x801ae184)[i * 2 + 1] = math.random(-10, 639), math.random(0, 240) end
    return 'anywhere'
end, function(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
end
