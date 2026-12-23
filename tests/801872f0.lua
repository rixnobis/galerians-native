math.randomseed(707)
return function(case, gpr, memory)
    if case > 30 then return end
    memory.u32(0x801eb558)[0], gpr[4] = 0x80010000, 0x80010100
    for i = 0, 7 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
