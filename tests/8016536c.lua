-- The library finds the registers of the sound chip and of the drive by pointers in RAM. Here those point at RAM, so what goes to the registers is compared too. Of the drive's
-- four, two get two of the volumes one after the other; the pointer to the last one points at the low byte of the pointer to the third, so that the second value goes somewhere else.
math.randomseed(214)
return function(case, gpr, memory)
    if case > 1500 then return end
    memory.u32(0x80194078)[0] = 0x80011000
    local drive = memory.u32(0x80195fbc)
    drive[0], drive[1], drive[2], drive[3] = 0x80012000, 0x80012004, 0x80012110, 0x80195fc4
    gpr[4], gpr[5] = math.random(0, 511), math.random(0, 255)
    memory.s16(0x801afdf6)[0] = math.random(0, 9) == 0 and math.random(-3, 14) or math.random(0, 10)
    memory.u32(0x80193df8)[0] = math.random(0, 9) == 0 and 0 or 1
    return 'any'
end
