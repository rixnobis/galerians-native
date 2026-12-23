math.randomseed(711)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x80010000
    for i = 0, 8 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
