math.randomseed(52)
return function(case, gpr, memory)
    if case > 4000 then return end
    -- 3000 is enough for the products to wrap and not enough for the length to wrap to zero.
    local range = case <= 2000 and 5 or case <= 3000 and 100 or 3000
    local function any() return math.random(-range, range) end
    gpr[4], gpr[5], gpr[6], gpr[7] = any() % 0x100000000, any() % 0x100000000, 0x80010000, 0x80010004
    memory.s32(0x80010000)[0], memory.s32(0x80010000)[1] = math.random(-1, 1), math.random(-1, 1)
    memory.u32(tonumber(gpr[29]) + 16)[0] = 0x80010010
    memory.u32(0x80010010)[0], memory.u32(0x80010010)[1] = 2, 0x80010020
    local points = memory.s32(0x80010020)
    for i = 0, 5 do points[i] = any() end
    -- The original divides by the length of this edge.
    if points[2] == points[4] and points[3] == points[5] then points[4] = points[4] + 1 end
    return string.format('up to %d', range)
end
