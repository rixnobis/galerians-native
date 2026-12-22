math.randomseed(144)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[5], gpr[6] = math.random(0, 1) * math.random(1, 100000), math.random(0, 100000)
    for i = 0, 3 do memory.u32(0x801af298)[i] = math.random(1, 1000) end
    memory.u32(0x801af308 + 0xae8)[0] = math.random(0, 0x7fffffff)
    return gpr[5] == 0 and 'none' or 'some'
end
