math.randomseed(31)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4] = 0x80010000
    local level, step = math.random(-10, 270), math.random(-40, 40)
    if case > 800 then level, step = math.random(-0x8000, 0x7fff), math.random(-0x8000, 0x7fff) end
    gpr[5] = step % 0x100000000
    memory.s16(0x801cb3c4)[0] = level
    for i = 0, 9 do memory.u32(0x80010000)[i] = 0 end
    return case > 800 and 'whole range' or 'small'
end
