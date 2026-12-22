math.randomseed(150)
return function(case, _, memory)
    if case > 300 then return end
    local count = math.random(-1, 5)
    memory.u32(0x801bf7c0)[0] = 0x80010000
    memory.s16(0x800131ac)[0] = count
    local size = case % 10 == 0 and 0 or 6000
    for i = 0, 19 do memory.s32(0x800131b0)[i] = math.random(-size, size) end
    return count < 1 and 'no boxes' or 'boxes'
end
