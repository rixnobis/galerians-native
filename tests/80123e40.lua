math.randomseed(68)
return function(case, gpr, memory)
    if case > 200 then return end
    local zone = math.random(-2, 10)
    if case > 150 then zone = math.random(-0x8000, 0x7fff) end
    gpr[4], gpr[5] = 0x80010000, zone % 0x10000 + math.random(0, 0xffff) * 0x10000
    memory.u8(0x80010000)[0x11] = math.random(0, 255)
    memory.u16(0x801af1f0)[0], memory.u16(0x801af2b0)[0] = math.random(0, 2), math.random(0, 0xffff)
    memory.u16(0x801912a0)[0], memory.u16(0x801912a0)[1] = math.random(0, 0xffff), math.random(0, 0xffff)
    return zone < 0 and 'the one kept' or 'given'
end
