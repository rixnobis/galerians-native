return function(case, _, memory)
    if case > 4 then return end
    memory.u32(0x8019179c)[0] = case % 2
    return case % 2 == 0 and 'not running' or 'running'
end
