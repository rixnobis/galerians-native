math.randomseed(885)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 10 then return end
    for i = 0, 7 do memory.u32(0x801e2574)[i] = math.random(0, 0x7fffffff) end
    memory.s32(0x80193e30)[0], memory.s32(0x80193e34)[0] = math.random(-640, 640), math.random(-480, 480)
    return 'any'
end
