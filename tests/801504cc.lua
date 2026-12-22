math.randomseed(35)
return function(case, gpr, memory)
    if case > 1000 then return end
    local range = case % 10 == 0 and 0 or case <= 800 and 4096 or 0x7fffffff
    gpr[4], gpr[5], gpr[6] = 0x80010000, 0x80010010, 0x80010020
    for i = 0, 2 do
        memory.s32(0x80010000)[i] = math.random(-range, range)
        memory.s32(0x80010010)[i] = math.random(-4096, 4096)
        memory.s32(0x80010020)[i] = 7
    end
    return range == 0 and 'no axis' or range == 4096 and 'around one' or 'large'
end
