-- Every point from 0 to 33, a hundred times each.
math.randomseed(92)
return function(case, gpr, memory)
    if case > 3400 then return end
    local actor, which = 0x80012000, (case - 1) % 34
    gpr[4], gpr[5], gpr[6] = actor, which, 0x80010000
    for i = 0, 15 do
        local part = actor + 0x88 + i * 244
        for j = 0, 8 do memory.s16(part + 0x88)[j] = math.random(-4096, 4096) end
        for j = 0, 2 do memory.s32(part + 0x9c)[j] = math.random(-20000, 20000) end
    end
    for i = 0, 3 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    return which < 15 and 'joints' or which == 15 and 'top' or which < 31 and 'between joints' or which == 31 and 'front' or 'no such point'
end
