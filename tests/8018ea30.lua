math.randomseed(788)
return function(case, gpr, memory)
    if case > 40 then return end
    for i = 0, 7 do memory.s32(0x801eb588 + i * 40)[0] = case % 8 > 0 and math.random(0, 2) == 0 and -3 or -2 end
    gpr[4], gpr[5] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return case % 8 > 0 and 'any' or 'none left'
end
