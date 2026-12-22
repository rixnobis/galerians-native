math.randomseed(449)
return function(case, gpr, memory)
    if case > 2000 then return end
    local actor, near = tonumber(gpr[4]), case % 4 > 0
    local function any(range) return math.random(-range, range) end
    local x, z = any(1000), any(1000)
    memory.s32(actor + 0x218)[0], memory.s32(actor + 0x220)[0] = x + any(1) * 0x10000, z + any(1) * 0x10000
    local range = near and 150 or 1500
    gpr[5], gpr[6], gpr[7] = (x + any(1200)) % 0x100000000, (z + any(1200)) % 0x100000000, 0x80010000
    memory.u32(tonumber(gpr[29]) + 16)[0], memory.u32(tonumber(gpr[29]) + 16)[1] = 0x80010002, 0x80010004
    memory.s16(0x80010000)[0], memory.s16(0x80010000)[1] = x + any(range), z + any(range)
    return near and 'on its way to it' or 'on its way anywhere'
end
