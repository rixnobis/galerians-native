math.randomseed(876)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 3000 then return end
    local pad, data = 0x801ac900 + case % 2 * 64, 0x80010000
    gpr[4], gpr[5] = data, pad
    for i = 0, 5 do memory.u8(data)[i] = math.random(0, 255) end
    for i = 4, 5 do if math.random(0, 2) == 0 then memory.u8(data)[i] = ({ 63, 64, 128, 192, 193 })[math.random(1, 5)] end end
    if math.random(0, 3) == 0 then memory.u16(data)[0] = 0xffff end
    memory.u16(tonumber(memory.u32(pad)[0]))[0], memory.u16(tonumber(memory.u32(pad)[11]))[0] = math.random(0, 0xffff), math.random(0, 15) * 0x1000
    memory.u16(pad)[7] = math.random(0, 0xffff)
    memory.u8(pad)[16], memory.u8(pad)[17], memory.u8(pad)[59] = math.random(0, 3), math.random(0, 4), math.random(0, 3)
    for _, i in ipairs { 18, 19, 57, 58 } do memory.u8(pad)[i] = math.random(0, 5) end
    return 'any'
end
