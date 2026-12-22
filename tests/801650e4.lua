math.randomseed(281)
return function(case, gpr, memory)
    if case > 1000 then return end
    local range = case <= 800 and 900 or 20000
    local function any() return math.random(-range, range) end
    local line = memory.s32(0x801ccb10)
    line[0], line[1], line[2], line[3] = any(), any(), any(), any()
    if line[0] == line[1] then line[1] = line[1] + 1 end
    line[4], line[5] = line[1] - line[0], line[3] - line[2]
    line[6] = line[4] * line[4] + line[5] * line[5]
    gpr[4], gpr[5], gpr[6], gpr[7] = any() % 0x100000000, any() % 0x100000000, 0x80010000, 0x80010004
    return range == 900 and 'near' or 'far enough to wrap'
end
