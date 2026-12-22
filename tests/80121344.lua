math.randomseed(47)
return function(case, gpr, memory)
    if case > 4000 then return end
    local range = case <= 3500 and 4 or 0x3ffffff
    local function any() return math.random(-range, range) end
    local count = math.random(-1, 3)
    gpr[4], gpr[5], gpr[6], gpr[7] = any() % 0x100000000, any() % 0x100000000, count % 0x100000000, 0x80010000
    memory.s32(0x80191264)[0] = math.random(0, 5)
    for i = 0, 3 do
        local shape, data = memory.u32(0x80010000 + i * 12), memory.s32(0x80010100 + i * 32)
        memory.s32(0x80010000 + i * 12)[0] = math.random(-1, 4)
        shape[1], shape[2] = 0x80010100 + i * 32, 0xffffffff
        for j = 0, 7 do data[j] = any() end
        -- Mostly boxes with a size.
        if range == 4 and math.random(0, 7) > 0 then data[2], data[3] = math.abs(data[2]), math.abs(data[3]) end
    end
    return count <= 0 and 'no shape' or range == 4 and 'small grid' or 'large'
end
