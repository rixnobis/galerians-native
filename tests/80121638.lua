-- Begins with a state of 801471f4.
math.randomseed(555)
return function(case, gpr, memory)
    if case > 3000 then return end
    local function any() return math.random(-60, 60) end
    local upright, stack = math.random(0, 1) == 0, memory.s32(tonumber(gpr[29]) + 16)
    local ax, ay, bx, by = any(), any(), any(), any()
    if upright then bx = ax else by = ay end
    gpr[4], gpr[5], gpr[6], gpr[7] = ax % 0x100000000, ay % 0x100000000, bx % 0x100000000, by % 0x100000000
    for i = 0, 3 do stack[i] = any() end
    memory.u32(tonumber(gpr[29]) + 16)[4], memory.u32(tonumber(gpr[29]) + 16)[5] = 0x80010000, 0x80010004
    return upright and 'along y' or 'along x'
end
