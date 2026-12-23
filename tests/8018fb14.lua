math.randomseed(731)
return function(case, gpr, memory)
    if case > 60 then return end
    local group = 0x801eb6e8 + math.random(0, 15) * 112
    memory.u32(0x801acb84)[0], memory.u32(group)[0] = group, math.random(0, 7)
    memory.u32(0x80010000)[0] = math.random(0, 0x7fffffff)
    gpr[4], gpr[5], gpr[6] = math.random(0, 27), math.random(0, 1) * 0x80010000, math.random(0, 0x7fffffff)
    return 'any'
end
