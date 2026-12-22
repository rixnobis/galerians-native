return function(case, gpr, memory)
    if case > 1 then return end
    memory.u32(tonumber(gpr[4]) + 8)[0] = 0
    return 'has none'
end
