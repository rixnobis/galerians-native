math.randomseed(733)
return function(case, gpr, memory)
    if case > 12 then return end
    gpr[4] = ({ 2, 5, 0, 0x105 })[case % 4 + 1]
    memory.u32(0x801acb2c)[0], memory.u32(0x801acb9c)[0] = 1, 9
    return 'any'
end, nil, { drive = true }
