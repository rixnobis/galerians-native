math.randomseed(297)
return function(case, gpr, memory)
    if case > 50 then return end
    for i = 0, 5 do memory.u8(0x801ccb34)[i] = math.random(0, 255) end
    gpr[4], gpr[5] = math.random(0, 1), math.random(0, 1)
    return 'any'
end
