-- Begins with a state of 801471f4.
math.randomseed(575)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4], gpr[5] = case % 23, math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff)
    if case % 2 == 0 then gpr[5] = math.random(-200, 200) % 0x100000000 end
    return case % 23 < 3 and 'one of the three' or 'behind them'
end
