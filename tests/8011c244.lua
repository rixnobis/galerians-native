return function(case, gpr, memory)
    if case > 2 then return end
    memory.u32(0x801acbb8)[0] = case - 1
    return 'any'
end
