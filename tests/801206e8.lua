math.randomseed(280)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 600 then return end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010100, 0x80010200, word()
    memory.u32(tonumber(gpr[29]) + 16)[0] = 0x80010300
    memory.u32(0x801e258c)[0] = case % 2
    for i = 0, 128 do memory.u32(0x80010000)[i] = word() end
    local picture = memory.s16(0x80010300)
    picture[0] = math.random(0, 511)
    picture[1], picture[2] = math.random(-100, 900), math.random(-10, 511)
    picture[3] = case <= 20 and 128 or math.random(1, 256)
    picture[4], picture[5], picture[6] = math.random(1, 256), math.random(-50, 300), math.random(-50, 240)
    return picture[3] > 128 and 'two' or 'one'
end
