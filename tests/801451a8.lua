math.randomseed(26)
return function(case, gpr, memory)
    if case > 50 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010200
    for i = 0, 127 do
        memory.u8(0x80010000)[i] = math.random(0, 255)
        memory.u8(0x80010200)[i] = math.random(0, 255)
    end
    return 'random'
end
