math.randomseed(11)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, _, memory)
    if case > 300 then return end
    local on, which, count = math.random(0, 9) > 0, math.random(0, 1), math.random(0, 300)
    if case % 10 == 0 then count = 0 end
    memory.u16(0x8019182c)[0] = on and math.random(1, 0xffff) or 0
    memory.s16(0x8019182e)[0] = which
    memory.u32(0x801bc8dc)[0] = 0x801bc8e0 + which * 6000 + count * 20
    memory.u32(0x801eb578)[0] = 0x80011000
    memory.u32(0x80011070)[0] = 0x80012000
    for i = 0, 7 do memory.u32(0x80012000)[i] = word() end
    for i = 0, 5 do memory.u32(0x80191830)[i] = word() end
    for i = 0, 599 do memory.u32(0x801bc8e0 + i * 20)[0] = word() end
    return not on and 'off' or count == 0 and 'empty' or 'some'
end
