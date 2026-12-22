-- The registers are in RAM here, as in the tests of setDiscVolume (8016536c).
math.randomseed(443)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(0x80194078)[0] = 0x80011000
    local drive = memory.u32(0x80195fbc)
    drive[0], drive[1], drive[2], drive[3] = 0x80012000, 0x80012004, 0x80012110, 0x80195fc4
    memory.s16(0x801afdf6)[0], memory.u32(0x80193df8)[0] = math.random(1, 10), 1
    gpr[4] = case <= 40 and math.random(0, 127 * 255) or math.random(0, 0x7fffffff) * (case % 2 == 0 and -1 or 1) % 0x100000000
    return case <= 40 and 'as loud as can be' or 'any number'
end
