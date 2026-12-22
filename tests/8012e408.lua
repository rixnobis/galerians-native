math.randomseed(534)
return function(case, gpr, memory)
    if case > 300 then return end
    local marks = math.random(0, 1)
    gpr[4] = 0x801c1778 + math.random(0, 3) * 6336
    gpr[5], gpr[6], gpr[7] = math.random(0, 3) + math.random(0, 1) * 0x10000, math.random(0, 0x1ffff), marks * 0x10000
    memory.u32(tonumber(gpr[4]) + 0x1858)[0] = math.random(0, 0x7fffffff)
    return marks == 0 and 'cleared' or 'set'
end
