math.randomseed(94)
return function(case, gpr, memory)
    if case > 1000 then return end
    local range = case <= 800 and 20000 or 0x3fffffff
    gpr[4], gpr[5], gpr[6] = 0x80010000, 0x80010010, 0x80010020
    memory.u32(0x801eb548)[0] = case % 2 == 0 and 0x80010030 or 0x1f800040
    for i = 0, 7 do memory.s32(0x80010000)[i] = math.random(-range, range) end
    if case % 50 == 0 then memory.s32(0x80010010)[0], memory.s32(0x80010010)[2] = memory.s32(0x80010000)[0], memory.s32(0x80010000)[2] end
    return range == 20000 and 'near' or 'far enough to wrap'
end
