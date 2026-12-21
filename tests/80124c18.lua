math.randomseed(7)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 500 then return end
    local enabled, count = math.random(0, 9) > 0, math.random(0, 18)
    gpr[4] = 0x80010000
    memory.u8(0x80010011)[0] = math.random(0, 10)
    memory.s16(0x801adc80)[0] = enabled and math.random(1, 0x7fff) or 0
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.s16(0x801ae20e)[0] = count
    memory.u32(0x801eb578)[0] = 0x80011000
    memory.u32(0x80011070)[0] = 0x80012000
    for i = 0, 10 do memory.u16(0x801ae1f8)[i] = math.random(0, 0xffff) end
    for i = 0, 287 do memory.u32(0x801adc98)[i] = word() end
    for i = 0, 17 do
        memory.s16(0x801ae118)[i] = math.random(0, 40)
        memory.s32(0x801ae13c)[i] = math.random(0, 7)
    end
    for i = 0, 7 do memory.u32(0x80012000)[i] = word() end
    return not enabled and 'off' or count == 0 and 'none' or 'some'
end
