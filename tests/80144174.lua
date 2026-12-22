math.randomseed(143)
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4] = 0x801c1778 + (case % 4) * 6336
    for i = 0, 0x10f do memory.u8(gpr[4])[i] = math.random(0, 255) end
    for i = 0, 63 do memory.u8(gpr[4] + 0x1880)[i] = math.random(0, 255) end
    return 'random actor'
end
