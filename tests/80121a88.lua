math.randomseed(135)
return function(case, gpr, memory)
    if case > 3000 then return end
    local size = case <= 1500 and 10 or 3000
    local function some() return math.random(-size, size) end
    local x0, y0, x1, y1 = some(), some(), some(), some()
    if case % 2 == 0 then x1 = x0 else y1 = y0; if x1 == x0 then x1 = x0 + 1 end end
    gpr[4], gpr[5], gpr[6], gpr[7] = x0 % 0x100000000, y0 % 0x100000000, x1 % 0x100000000, y1 % 0x100000000
    local stack = memory.s32(gpr[29] + 16)
    for i = 0, 3 do stack[i] = some() end
    memory.u32(gpr[29] + 32)[0], memory.u32(gpr[29] + 36)[0] = 0x80010000, 0x80010002
    return (case % 2 == 0 and 'along y' or 'along x') .. (size == 10 and ', small' or ', large')
end
