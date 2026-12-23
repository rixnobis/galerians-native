math.randomseed(720)
return function(case, gpr, memory)
    if case > 10 then return end
    gpr[4] = 0x801eb588 + case % 8 * 40
    memory.u32(gpr[4])[0] = case
    return 'any'
end
