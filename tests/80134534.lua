-- Begins with a state of 801471f4.
math.randomseed(593)
return function(case, gpr, memory)
    if case > 3000 then return end
    local wide = case % 2 == 0 and 8 or 200
    local function any() return math.random(-wide, wide) end
    local side, stack = math.random(-1, 9) , memory.s32(tonumber(gpr[29]) + 16)
    if side > 4 then side = side % 4 end
    gpr[4], gpr[5], gpr[6], gpr[7] = side % 0x100000000, any() % 0x100000000, any() % 0x100000000, any() % 0x100000000
    for i = 0, 4 do stack[i] = any() end
    memory.u32(tonumber(gpr[29]) + 16)[5], memory.u32(tonumber(gpr[29]) + 16)[6] = 0x80010000, 0x80010004
    return 'side ' .. side
end
