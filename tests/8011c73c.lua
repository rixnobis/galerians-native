math.randomseed(223)
return function(case, gpr, memory)
    if case > 60 then return end
    local which = math.random(0, 1)
    gpr[4] = math.random(0, 0x7fffffff)
    memory.u32(0x801eb578)[0] = 0x801ac9b8 + which * 120
    memory.u32(0x801e258c)[0] = math.random(0, 4) == 0 and 2 or which
    return 'any'
end
