math.randomseed(330)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor = tonumber(gpr[5])
    local value = 0x100000
    for _, bits in ipairs { 0x200, 0x8000, 0x20000, 0x80000, 0x200000, 0x2000000 } do
        if math.random(0, 7) == 0 then value = value + bits end
    end
    memory.u32(actor + 0x1858)[0] = value
    -- Drawing takes what belongs to the kind, so only the ones that aren't drawn get another.
    local hidden = math.random(0, 3) > 0
    memory.s16(0x80191324)[0] = hidden and 1 or 0
    if hidden then memory.s16(actor + 4)[0] = math.random(0, 3) == 0 and 38 or math.random(0, 1) * 36 + math.random(0, 1) end
    for i = 0, 1 do
        local marks = memory.u16(memory.u32(actor + 0x7c)[0] + i * 100 + 0x62)
        marks[0] = bit.bor(bit.band(marks[0], 0xfffc), math.random(0, 3))
    end
    memory.u16(actor + 0x1854)[0] = math.random(0, 1)
    for i = 0, 3 do
        local note = 0x80010000 + i * 8
        memory.u32(actor + 0x1844)[i] = note
        memory.u8(note)[0], memory.u8(note)[1], memory.u8(note)[2] = 0, math.random(0, 9), math.random(40, 80)
        memory.s16(note + 4)[0] = math.random(0, 127)
    end
    memory.s16(actor + 0x1818)[0], memory.s16(actor + 0x181a)[0] = math.random(-200, 200), math.random(1, 128)
    memory.u16(actor + 0x1814)[0] = math.random(0, 4095)
    memory.s32(actor + 0x1804)[0], memory.s32(actor + 0x1808)[0] = math.random(0, 1) * math.random(1, 90000), math.random(0, 1) * math.random(1, 90000)
    memory.s32(0x801c1760)[0], memory.s32(0x801c1764)[0] = math.random(0, 60000), math.random(0, 60000)
    memory.u16(actor + 0x185c)[0] = ({ 0, 0, 0, 16, 20, 21, 24 })[math.random(1, 7)]
    for i = 1, 3 do
        local other = 0x801c1778 + i * 6336
        memory.s32(actor + 0x1794 + i * 8)[0] = math.random(0, 280) ^ 2
        memory.s16(actor + 0x1792 + i * 8)[0] = math.random(0, 4095)
        if other ~= actor and hidden then
            memory.s16(other + 4)[0] = math.random(0, 4) == 0 and -1 or 5
            memory.u16(other + 0x185c)[0] = math.random(0, 4) == 0 and 24 or 0
            memory.u32(other + 0x1858)[0] = ({ 0, 0, 0, 0x8000, 0x2000000 })[math.random(1, 5)]
        end
    end
    for i = 0, 2 do
        memory.s32(actor + 0x17ec)[i], memory.s32(actor + 0x17f8)[i] = math.random(-90000, 90000), math.random(-90000, 90000)
    end
    return hidden and 'not drawn' or 'drawn'
end
