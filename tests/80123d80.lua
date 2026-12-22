math.randomseed(273)
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[5] = math.random(memory.u8(tonumber(gpr[4]) + 16)[0], 40)
    return 'no such zone'
end
