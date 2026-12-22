math.randomseed(267)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
local parts = { 3, 3, 5, 8, 2, 4, 1 }
return function(case, gpr, memory)
    if case > 1500 then return end
    local scene = tonumber(gpr[4])
    local part = parts[case % 7 + 1]
    memory.s16(scene + 4)[0] = part
    memory.s16(scene + 12)[0] = part == 3 and math.random(0, 2) == 0 and 7 or math.random(0, 31)
    for i = 0, 17 do memory.u32(scene + 0x820)[i] = math.random(0, 4) == 0 and 0 or word() end
    for i = 0, 23 do memory.u32(scene + 0x698)[i] = word() end
    memory.u32(scene + 0xae8)[0] = word()
    memory.s16(0x80193994)[0] = math.random(-1, 26)
    memory.s16(0x80193994)[1] = math.random(-2, 2)
    memory.u32(0x8019399c)[0] = math.random(0, 1) * 0x1000000
    memory.u32(0x801939a0)[0] = math.random(0, 3)
    memory.u8(0x801cc120)[0] = math.random(0, 1) == 0 and 10 or math.random(0, 9)
    for i = 0, 3 do
        memory.s16(0x801cbff0)[i] = math.random(-1100, 1100)
        memory.s16(0x801cc128)[i] = math.random(-400, 400)
    end
    return 'part ' .. part
end
