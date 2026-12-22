-- Begins with a state of 801471f4.
math.randomseed(644)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x801af308
    for i = 0, 139 do memory.u32(0x801af308 + 0x868)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
