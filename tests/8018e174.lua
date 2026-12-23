math.randomseed(719)
return function(case, gpr, memory)
    if case > 10 then return end
    memory.u32(tonumber(gpr[4]))[26] = math.random(0, 20)
    gpr[5], gpr[6] = 0x80010000, math.random(1, 6)
    return 'any'
end, nil, { drive = true }
