-- Begins with a state of 801471f4.
math.randomseed(645)
return function(case, gpr, memory)
    if case > 2000 then return end
    local function any() return math.random(-60, 60) end
    local edge, ways, count, upright = memory.s32(0x80010000), memory.s32(0x80010100), math.random(-1, 6), math.random(0, 1) == 0
    for i = 0, 3 do edge[i] = any() end
    if upright then edge[2] = edge[0] else edge[3] = edge[1] end
    for i = 0, 23 do ways[i] = any() end
    if case % 3 == 0 then
        -- For the crossing at 1.
        for i = 0, 5 do ways[i * 4 + 1], ways[i * 4 + 3] = 1, 1 end
    end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, count % 0x100000000, 0x80010100, 0x80010200
    return (upright and 'along y' or 'along x') .. (count < 1 and ', no ways' or '')
end
