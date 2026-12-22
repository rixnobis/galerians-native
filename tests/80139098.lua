math.randomseed(458)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5] = math.random(0, 500), math.random(0, 3)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    return gpr[5] == 2 and 'black' or 'nothing'
end
