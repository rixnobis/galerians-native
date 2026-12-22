math.randomseed(153)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(0x801af308)[0] = case % 5
    gpr[4] = math.random(0, 5)
    for i = 0, 11 do memory.u8(0x80191eac)[i] = math.random(0, 255) end
    return 'room ' .. case % 5
end
