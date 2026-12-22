return function(case, _, memory)
    if case > 20 then return end
    memory.u32(0x801939e8)[0] = case % 5 == 0 and 0 or 0x80010000
    memory.u32(0x80010014)[0] = case
    return case % 5 == 0 and 'nothing' or 'something'
end
