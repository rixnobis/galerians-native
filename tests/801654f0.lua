-- Begins with a state of 801471f4.
math.randomseed(641)
return function(case, _, memory)
    if case > 6 then return end
    if case % 2 == 0 then memory.u32(0x801939e4)[0] = 0 end
    return case % 2 == 0 and 'no list' or 'a list'
end
