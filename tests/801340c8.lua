math.randomseed(232)
return function(case, gpr, memory)
    if case > 6 then return end
    memory.u32(memory.u32(0x801c0018)[0] + 40)[0] = case % 2
    return 'any'
end
