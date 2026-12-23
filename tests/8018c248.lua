math.randomseed(766)
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010100
    for i = 0, 2 do memory.s16(0x80010000)[i] = math.random(-0x8000, 0x7fff) end
    for i = 0, 9 do memory.u16(0x80010100)[i] = math.random(0, 0xffff) end
    if case <= 8 then for i = 0, 2 do memory.s16(0x80010000)[i] = bit.band(bit.rshift(case, i), 1) * -0x8000 end end
    return 'any'
end
