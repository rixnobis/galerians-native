math.randomseed(279)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 600 then return end
    gpr[4], gpr[5], gpr[6] = 0x80010000, case <= 10 and 128 or math.random(0, 191), math.random(0, 3)
    for i = 0, 23 do memory.u32(0x80010698)[i] = bit.band(word(), word()) % 0x100000000 end
    return gpr[5] < 64 and 'first set' or gpr[5] < 128 and 'second set' or 'third set'
end
