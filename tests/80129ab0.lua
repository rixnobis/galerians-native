math.randomseed(101)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4], gpr[5] = math.random(0, 0xffff), math.random(0, 0xffff)
    memory.u16(0x801acb64)[0] = case % 10 == 0 and 0xffff or math.random(0, 0xffff)
    return case % 10 == 0 and 'no slot free' or 'a slot free'
end
