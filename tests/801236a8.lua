-- Random bytes are valid input: any stream decodes to something.
math.randomseed(6)
return function(case, gpr, memory)
    if case > 500 then return end
    local offset = math.random(0, 64)
    local out = 0x80012000 + math.random(0, 1) * 2
    gpr[4], gpr[5], gpr[6] = 0x80010000, out, offset
    for i = 0, 200 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    for i = 0, 99 do
        memory.u8(0x801adbc0)[i] = math.random(0, 255)
        memory.u8(out)[i] = math.random(0, 255)
    end
    memory.u32(0x8019128c)[0] = 0
    return out % 4 == 0 and 'aligned' or 'even only'
end
