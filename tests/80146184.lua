-- Begins with a state of 801471f4.
math.randomseed(616)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 8) + math.random(0, 9) * 0x10000
    memory.u16(0x8001182e)[0] = case % 2 == 0 and math.random(0, 200) or math.random(0, 0xffff)
    return 'number ' .. gpr[5] % 0x10000
end
