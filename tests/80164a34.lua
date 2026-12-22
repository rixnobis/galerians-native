math.randomseed(181)
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(0x80193e08)[0] = case % 2
    return case % 2 == 0 and 'asks' or 'without a disc'
end, nil, { drive = true }
