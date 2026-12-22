-- Begins with a state of 801471f4.
math.randomseed(623)
return function(case, gpr, memory)
    if case > 300 then return end
    local wide = case % 3 == 0 and 40000 or 3000
    for i = 0, 5 do memory.s32(0x80010000)[i] = math.random(-wide, wide) end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x8001000c, 0x80010020, 0x80010024
    return wide == 3000 and 'near' or 'far'
end
