math.randomseed(36)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80010006)[0] = math.random(-1, 7)
    memory.u32(0x80010010)[0] = 0x80010100
    memory.u32(0x80010014)[0] = 0x1234
    memory.u32(0x8001010c)[0] = 0x80010218
    memory.u32(0x80010110)[0] = 0x80011000
    for i = 0, 8 do
        local step = memory.s16(0x80010200 + i * 24)
        step[2], step[3] = math.random(-3, 100), math.random(0, 3) - 1
    end
    return 'random'
end
