math.randomseed(86)
return function(case, gpr, memory)
    if case > 500 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80012000
    local over = math.random(-1, 3)
    memory.s32(0x80010688)[0] = over
    memory.u16(0x8001068c)[0] = case % 10 == 0 and math.random(0x7fff, 0xffff) or math.random(0, 4)
    memory.s16(0x80013824)[0] = math.random(98, 103) * (case % 7 == 0 and -1 or 1)
    return over > 0 and 'running' or 'over'
end
