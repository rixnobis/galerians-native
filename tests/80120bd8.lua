-- Begins with a state of 80120a28.
math.randomseed(553)
return function(case, gpr, memory)
    if case > 1500 then return end
    local cx, cy, radius = math.random(-500, 500), math.random(-500, 500), math.random(1, 100)
    local function near(c) return c + math.random(-110, 110) end
    gpr[4], gpr[5], gpr[6], gpr[7] = near(cx) % 0x100000000, near(cy) % 0x100000000, 0x80010000, 0x80010004
    local x, y = near(cx), near(cy)
    if x == cx and y == cy then x = x + 1 end
    memory.s32(0x80010000)[0], memory.s32(0x80010000)[1] = x, y
    memory.u32(tonumber(gpr[29]) + 16)[0] = 0x80010010
    memory.u32(0x80010010)[0], memory.u32(0x80010010)[1] = 3, 0x80010020
    memory.s32(0x80010020)[0], memory.s32(0x80010020)[1], memory.s32(0x80010020)[2] = cx, cy, radius
    return (x - cx) ^ 2 + (y - cy) ^ 2 < radius ^ 2 and 'inside' or 'outside'
end
