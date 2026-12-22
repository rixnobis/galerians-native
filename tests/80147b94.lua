math.randomseed(76)
return function(case, gpr, memory)
    if case > 500 then return end
    local which = math.random(0, 3)
    gpr[4], gpr[5] = 0x80010000, which + math.random(0, 0xffff) * 0x10000
    memory.u32(0x8001002c)[0] = 0x80011000
    for i = 0, 3 do
        memory.s16(0x801c1778 + i * 6336)[2] = math.random(-1, 2)
        memory.s16(0x80011024 + i * 16)[0] = math.random(-5, 40)
    end
    for i = -10, 100 do memory.u16(0x80010868)[i] = math.random(0, 0xffff) end
    return 'actor ' .. which
end
