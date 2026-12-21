math.randomseed(17)
return function(case, gpr, memory)
    if case > 5000 then return end
    local side = math.random(0, 19) > 0 and math.random(0, 3) or ({ -1, 4 })[math.random(1, 2)]
    local range = case <= 4500 and 4 or 0x3ffffff
    local function any() return math.random(-range, range) end
    gpr[4], gpr[5], gpr[6], gpr[7] = side % 0x100000000, any() % 0x100000000, any() % 0x100000000, any() % 0x100000000
    local stack = memory.s32(tonumber(gpr[29]) + 16)
    for i = 0, 4 do stack[i] = any() end
    stack[5], stack[6] = 0x80010000, 0x80010010
    return (side < 0 or side > 3) and 'no such side' or range == 4 and 'small grid' or 'large'
end
