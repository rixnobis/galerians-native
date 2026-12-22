math.randomseed(106)
return function(case, gpr, memory)
    if case > 10 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 0xffff) + math.random(0, 9) * 0x10000
    for i = 0, 4095 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    for i = 0, 199 do memory.u8(0x801c0fa0)[i] = math.random(0, 255) end
    return 'over anything'
end
