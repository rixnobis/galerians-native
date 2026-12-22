return function(case, gpr, memory)
    if case > 8 then return end
    memory.u8(gpr[5] + 0x1758)[0] = case % 4
    return 'kind ' .. case % 4
end
