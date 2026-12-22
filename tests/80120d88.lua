math.randomseed(48)
return function(case, gpr, memory)
    if case > 4000 then return end
    local range = case <= 3500 and 5 or 0x3ffffff
    local function any() return math.random(-range, range) end
    gpr[4], gpr[5], gpr[6], gpr[7] = any() % 0x100000000, any() % 0x100000000, 0x80010000, 0x80010004
    memory.s32(0x80010000)[0], memory.s32(0x80010000)[1] = any(), any()
    memory.u32(tonumber(gpr[29]) + 16)[0] = 0x80010010
    local kind, box = math.random(0, 1), memory.s32(0x80010020)
    memory.u32(0x80010010)[0], memory.u32(0x80010010)[1] = kind, 0x80010020
    box[0], box[1], box[2], box[3] = any(), any(), any(), any()
    if range == 5 then box[2], box[3] = math.random(0, 6), math.random(0, 6) end
    box[4] = math.random(0, 3) == 0 and 15 or math.random(0, 31)
    return (kind == 0 and 'stay in' or 'stay out') .. (range == 5 and ', small grid' or ', large')
end
