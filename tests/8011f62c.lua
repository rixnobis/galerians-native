return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(0x801acbb8)[0] = ({ 0, 1, 2, 0x80000000 })[case]
    return 'any'
end
