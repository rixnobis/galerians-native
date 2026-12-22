math.randomseed(61)
return function(case, gpr, memory)
    if case > 2000 then return end
    local count = math.random(-1, 4)
    gpr[4], gpr[5] = 0x80010000, 0x80010008
    memory.s32(0x80010000)[0], memory.s32(0x80010008)[0] = math.random(-4, 4), math.random(-4, 4)
    memory.s32(0x801adb64)[0], memory.u32(0x801adb60)[0] = count, 0x80010010
    memory.s32(0x80191264)[0] = math.random(0, 5)
    for i = 0, 3 do
        local shape, data = 0x80010010 + i * 12, memory.s32(0x80010100 + i * 32)
        memory.s32(shape)[0], memory.u32(shape)[1] = math.random(0, 3), 0x80010100 + i * 32
        for j = 0, 7 do data[j] = math.random(-4, 4) end
        -- Boxes to stay in that are large enough to be in.
        if memory.s32(shape)[0] == 0 then data[0], data[1], data[2], data[3] = -4, -4, math.random(4, 8), math.random(4, 8) end
    end
    return count <= 0 and 'no shape' or count .. ' shapes'
end
