math.randomseed(942)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 5 then return end
    for i = 0, 7 do memory.u32(0x801eb588 + i * 40)[0] = math.random(0, 9) end
    return 'any'
end
