math.randomseed(354)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 15 do memory.u32(0x801c7a88)[i] = math.random(0, 0xffffffff) end
    memory.u32(tonumber(gpr[4]) + 0x1858)[0] = math.random(0, 0xffff)
    return 'any'
end
