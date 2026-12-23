math.randomseed(735)
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(0x801acb2c)[0], memory.u32(0x801acb9c)[0] = 1, 9
    return 'any'
end, nil, { drive = true }
