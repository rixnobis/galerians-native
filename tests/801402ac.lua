-- Every state up to 99, then the ends of the range.
local more = { 255, 256, 0x7fff, 0x8000, 0xffff }
return function(case, gpr, memory)
    local state = case <= 100 and case - 1 or more[case - 100]
    if not state then return end
    gpr[4] = 0x80010000
    memory.u16(0x8001185c)[0] = state
    return case <= 100 and 'up to 99' or 'large'
end
