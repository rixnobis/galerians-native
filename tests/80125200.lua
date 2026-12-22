math.randomseed(179)
return function(case, gpr, memory)
    if case > 800 then return end
    local function some() return math.random(-3000, 3000) end
    gpr[4], gpr[5], gpr[6], gpr[7] = some() % 0x100000000, some() % 0x100000000, 0x80010000, 0x80010002
    memory.s16(0x80010000)[0], memory.s16(0x80010000)[1] = some(), some()
    memory.u32(0x801bf7c0)[0] = 0x80010100
    local count = math.random(0, 8)
    memory.s16(0x80010100 + 0x31ac)[0] = count
    for i = 0, count - 1 do
        local wall = memory.s32(0x80010100 + 0x31b0 + i * 16)
        wall[0], wall[1], wall[2], wall[3] = some(), some(), some(), some()
        if i % 2 == 0 then wall[2] = wall[0] else wall[3] = wall[1] end
    end
    return count .. ' walls'
end
