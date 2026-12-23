math.randomseed(772)
return function(case, gpr, memory)
    if case > 200 then return end
    -- settlePad has a test of its own. Here it writes down what it is given: lui $t0, 0x8001; sw $a0, 256($t0); jr $ra; sw $a1, 260($t0).
    for i, word in ipairs { 0x3c088001, 0xad040100, 0x03e00008, 0xad050104 } do memory.u32(0x8018635c)[i - 1] = word end
    local data, kind = 0x80010000, ({ 4, 7, 4, 7, 1, 15 })[case % 6 + 1]
    for i = 0, 7 do memory.u8(data)[i] = math.random(0, 255) end
    memory.u8(data)[0] = math.random(0, 4) == 0 and 255 or 0
    memory.u8(data)[1] = kind * 16 + math.random(0, 15)
    gpr[4], gpr[5], gpr[6] = data, math.random(0, 1), math.random(0, 3) * 32
    return memory.u8(data)[0] == 0 and 'sent ' .. kind or 'nothing'
end
