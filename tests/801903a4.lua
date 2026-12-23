math.randomseed(791)
return function(case, gpr, memory)
    if case > 60 then return end
    -- Where the file is: lui $t0, 0x8001; lw $t1, 0($t0); addiu $v0, $zero, 1; jr $ra; sw $t1, 0($a0).
    for i, word in ipairs { 0x3c088001, 0x8d090000, 0x24020001, 0x03e00008, 0xac890000 } do memory.u32(0x80174dc0)[i - 1] = word end
    for i = 0, 2 do memory.u8(0x80010000)[i] = math.random(0, 5) * 16 + math.random(0, 9) end
    local reader, data, count = 0x80010100, 0x80010200, math.random(0, 9)
    memory.u32(reader)[1], memory.u32(reader)[8] = case % 4, data
    data = data + case % 4
    local function byte(value) memory.u8(data)[0] = bit.band(value, 255); data = data + 1 end
    local mark = case % 6 == 0 and math.random(0, 0xffff) or 0x8941
    byte(mark) byte(bit.rshift(mark, 8)) byte(count) byte(0)
    for _ = 1, count * 12 do byte(math.random(0, 255)) end
    for i, c in ipairs { 92, 77, 46, 88, 65, 59, 49, 0 } do memory.u8(0x80010800)[i - 1] = c end
    gpr[4], gpr[5] = reader, 0x80010800
    return case % 6 == 0 and 'something else' or 'any'
end
