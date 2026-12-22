math.randomseed(302)
return function(case, gpr, memory)
    if case > 60 then return end
    local shade, pack = 0x80010000, 0x80012000
    gpr[4] = shade
    memory.u32(0x80191318)[0] = pack
    local which = math.random(0, 3)
    memory.u32(shade)[0] = which
    for i = 4, 7 do memory.u16(shade)[i] = case % 3 == 0 and 0 or math.random(-1500, 1500) % 65536 end
    for i = 0, 3 do memory.u32(pack)[i * 2 + 1] = 0x100 end
    local file = pack + 0x100
    for i = 0, 2000 do memory.u32(file)[i] = math.random(0, 0x7fffffff) end
    memory.u32(file)[1], memory.u32(file)[2] = 9, 12 + 512
    memory.u16(file)[6], memory.u16(file)[7] = case % 2 == 0 and math.random(320, 600) or math.random(0, 319), math.random(0, 239)
    local pixels = file + 8 + 524
    memory.s16(pixels)[2], memory.s16(pixels)[3] = math.random(320, 800), math.random(0, 400)
    memory.s16(pixels)[4], memory.s16(pixels)[5] = ({ 128, 129, 160, 20 })[math.random(1, 4)], math.random(1, 32)
    memory.s16(0x801ae20e)[0], memory.s16(0x801ae20c)[0] = case % 10 == 0 and 18 or math.random(0, 16), math.random(0, 7)
    memory.u16(0x801adc84)[0], memory.u16(0x801adc84)[1] = math.random(0, 50), math.random(0, 50)
    return case % 10 == 0 and 'full' or case % 2 == 0 and 'blended' or 'not blended'
end
