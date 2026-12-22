math.randomseed(213)
return function(case, gpr, memory)
    if case > 200 then return end
    local movie = memory.u32(0x801c0018)[0]
    for i = 0, 11 do memory.u16(movie)[i] = math.random(0, 65535) end
    gpr[4], gpr[5] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
