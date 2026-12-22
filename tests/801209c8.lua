math.randomseed(227)
return function(case, gpr, memory)
    if case > 1500 then return end
    local shape, data, x = 0x80010000, 0x80010020, 0x80010040
    memory.u32(gpr[29] + 16)[0] = shape
    memory.u32(shape)[0], memory.u32(shape)[1] = 3, data
    local limit = math.random(100, 600)
    memory.s32(0x80191264)[0] = limit
    memory.s32(data)[0], memory.s32(data)[1] = math.random(-1000, 1000), math.random(-1000, 1000)
    memory.s32(data)[2] = limit + math.random(-3, 3) * math.random(0, 30)
    gpr[4], gpr[5] = (memory.s32(data)[0] + math.random(-700, 700)) % 0x100000000, (memory.s32(data)[1] + math.random(-700, 700)) % 0x100000000
    gpr[6], gpr[7] = x, x + 4
    memory.s32(x)[0], memory.s32(x)[1] = memory.s32(data)[0] + math.random(-500, 500), memory.s32(data)[1] + math.random(-500, 500)
    return memory.s32(data)[2] < limit and 'small' or 'large'
end
