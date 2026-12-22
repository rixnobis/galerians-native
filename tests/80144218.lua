math.randomseed(158)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = case % 2 == 0 and 0 or 0x80010000
    memory.u32(0x801c7a7c)[0] = 0x80010010
    for i = 0, 31 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    for i = 0, 3 do memory.s16(0x801c1778 + i * 6336 + 4)[0] = math.random(-1, 1) end
    return case % 2 == 0 and 'null' or 'given'
end
