-- Begins with a state of 801471f4.
math.randomseed(548)
return function(case, gpr, memory)
    if case > 30 then return end
    memory.u16(0x80193e30)[0], memory.u16(0x80193e34)[0] = math.random(1, 640), math.random(1, 480)
    for i = 0, 23 do memory.u32(0x801acbd0)[i] = math.random(0, 0x7fffffff) end
    return 'any size'
end
