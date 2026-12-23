math.randomseed(722)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[1], memory.u32(0x80010000)[8] = math.random(0, 50), 0x80010100
    for i = 0, 20 do memory.u32(0x80010100)[i] = math.random(0, 0x7fffffff) * 2 end
    return 'any'
end
