math.randomseed(410)
return function(case, gpr, memory)
    if case > 40 then return end
    local text, sprites = 0x80010000, 0x80010100
    gpr[4], gpr[5], gpr[6] = math.random(-50, 400) % 0x100000000, math.random(-50, 300) % 0x100000000, text
    local length = math.random(0, 9)
    for i = 0, length - 1 do memory.u8(text)[i] = case % 4 == 0 and math.random(1, 255) or math.random(48, 57) end
    memory.u8(text)[length] = 0
    memory.u32(0x801ad6d0)[0] = sprites
    return case % 4 == 0 and 'any text' or 'digits'
end
