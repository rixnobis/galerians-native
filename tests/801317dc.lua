-- Begins with a state of 8013180c.
math.randomseed(586)
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u16(0x801bf7e8)[0] = math.random(15, 24)
    return 'any voice'
end
