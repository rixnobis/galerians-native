return function(case, _, memory)
    if case > 6 then return end
    memory.u16(0x801ae214)[0] = case % 3
    memory.u16(0x801acb64)[0] = case * 6
    return case % 3 == 0 and 'not running' or 'running'
end
