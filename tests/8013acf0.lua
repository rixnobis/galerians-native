math.randomseed(157)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4], gpr[5] = 0x801c1778 + case % 4 * 6336, 0x80010000
    for i = 0, 44 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    for i = 0, 975 do memory.u32(gpr[4] + 0x88)[i] = 0x55555555 end
    return 'random offsets'
end
