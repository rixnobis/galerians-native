-- Begins with a state of 801471f4.
math.randomseed(558)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 20 do memory.u16(0x801ae1f8)[i] = math.random(0, 0xffff) end
    gpr[4] = math.random(0, 19) + math.random(0, 1) * 0x10000
    return 'any'
end
