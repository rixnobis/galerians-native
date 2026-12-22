-- Begins with a state of 801471f4.
math.randomseed(567)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], memory.u32(0x801e258c)[0] = math.random(0, 0x1ff), math.random(0, 1)
    for i = 0, 31 do memory.u32(0x801afe20)[i] = math.random(0, 0x7fffffff) end
    return 'any page'
end
