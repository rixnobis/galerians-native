-- Begins with a state of 801471f4.
math.randomseed(657)
return function(case, gpr, memory)
    if case > 6 then return end
    memory.u32(0x801912fc)[0] = 0
    memory.u32(0x80193e08)[0] = case % 2
    return case % 2 == 0 and 'ten' or 'seven'
end, nil, { drive = true }
