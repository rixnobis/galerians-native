math.randomseed(285)
return function(case, gpr, memory)
    if case > 600 then return end
    memory.u16(0x801ac8dc)[0] = case % 2 == 0 and 2 ^ math.random(0, 15) or math.random(0, 0xffff)
    memory.s16(tonumber(gpr[4]) + 0x56)[0] = 7
    return case % 2 == 0 and 'one button' or 'any buttons'
end
