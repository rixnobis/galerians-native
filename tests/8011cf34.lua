-- Begins with a state of 801471f4.
math.randomseed(650)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x80193e08)[0] = case % 2
    -- Some are closed already.
    for i = 0, 9 do
        if case > 10 and math.random(0, 3) == 0 then memory.u32(tonumber(memory.u32(0x80190e0c)[i * 2]) + 84)[0] = 0 end
    end
    if case % 5 == 0 then memory.u32(0x801939e4)[0] = 0 end
    return case % 2 == 0 and 'ten' or 'seven'
end
