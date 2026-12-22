-- Begins with a state of 801471f4.
math.randomseed(185)
return function(case, gpr, memory)
    if case > 3 then return end
    memory.u32(0x80193e04)[0] = case % 2
    return 'as it is'
end, nil, { drive = true }
