math.randomseed(400)
return function(case, gpr, memory)
    if case > 12 then return end
    gpr[5] = case % 4 + math.random(0, 3) * 0x10000
    memory.u16(tonumber(gpr[4]) + 0x6c)[0] = math.random(0, 7)
    return 'any place'
end
