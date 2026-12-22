math.randomseed(256)
return function(case, gpr, memory)
    if case > 300 then return end
    local list, shape = 0x80010000, 0x80010010
    gpr[5], gpr[6] = list, shape
    memory.u32(list)[0], memory.u32(list)[1] = math.random(0, 9) + math.random(0, 1) * 0x10000, 0x80010100
    memory.s32(shape)[0], memory.u32(shape)[1] = math.random(-2, 6), math.random(0, 0x7fffffff)
    return 'any'
end
