-- Begins with a state of 8013ab8c.
math.randomseed(595)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5], gpr[6] = tonumber(gpr[4]) - 12, math.random(0, 1), math.random(0, 3)
    memory.s16(tonumber(gpr[4]) + 0x996)[0] = case % 10 == 0 and 0 or 1
    return case % 10 == 0 and 'no parts' or gpr[5] == 0 and 'off' or 'on'
end
