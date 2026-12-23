math.randomseed(718)
return function(case, gpr, memory)
    if case > 4 then return end
    for i = 22, 26 do memory.u32(tonumber(gpr[4]))[i] = math.random(0, 0x7fffffff) end
    return 'any'
end, nil, { drive = true }
