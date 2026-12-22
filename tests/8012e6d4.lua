-- Begins with a state of 801471f4.
math.randomseed(578)
return function(case, gpr, memory)
    if case > 400 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    local on, which, count, length = math.random(0, 9) > 0, math.random(0, 1), math.random(0, 300), math.random(0, 30)
    if case % 4 == 0 then count = 300 - math.random(0, length) end
    memory.u16(0x8019182c)[0], memory.s16(0x8019182e)[0] = on and math.random(1, 0xffff) or 0, which
    memory.u32(0x801bc8dc)[0] = 0x801bc8e0 + which * 6000 + count * 20
    for i = 4, 7 do gpr[i] = word() end
    gpr[6] = 0x80010000
    for i = 0, length - 1 do memory.u8(0x80010000)[i] = math.random(1, 255) end
    memory.u8(0x80010000)[length] = 0
    return not on and 'off' or length == 0 and 'empty' or count + length > 300 and 'too long' or 'fits'
end
