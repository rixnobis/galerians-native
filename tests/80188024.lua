math.randomseed(922)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 12 then return end
    for i = 0, 7 do memory.s32(0x80193e20)[i] = math.random(0, 512) end
    for i = 0, 59 do memory.u32(0x801ac9b8)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
