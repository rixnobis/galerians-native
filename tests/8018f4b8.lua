math.randomseed(849)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(0x801acb80)[0] = case % 6
    return 'any'
end
