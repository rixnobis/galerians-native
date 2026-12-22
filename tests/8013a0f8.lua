math.randomseed(258)
return function(case, gpr, memory)
    if case > 100 then return end
    memory.s16(0x801c16e4)[0] = math.random(-1, 6)
    for i = 0, 20 do memory.u32(0x801c16e8)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
