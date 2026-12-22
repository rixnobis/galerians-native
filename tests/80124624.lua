return function(case, gpr, memory)
    if case > 8 then return end
    memory.u16(0x801adc8a)[0] = case % 2
    gpr[4] = case
    return case % 2 == 0 and 'not running' or 'running'
end
