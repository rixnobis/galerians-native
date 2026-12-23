math.randomseed(936)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 60 then return end
    local file, at, count = 0x80010000, 0x80010002, case % 10 == 0 and math.random(-1, 0) or math.random(1, 4)
    memory.s16(file)[0] = count
    for _ = 1, count do
        memory.u16(at)[0] = math.random(0, 5) * 256 + math.random(0, 255)
        at = at + 2
        for kind = 0, 3 do
            local shapes = kind < 2 and math.random(0, 3) or 0
            memory.u16(at)[0] = shapes
            at = at + 2
            for i = 0, shapes * (kind == 0 and 16 or 12) - 1 do memory.u16(at)[i] = math.random(0, 0xffff) end
            at = at + shapes * (kind == 0 and 32 or 24)
        end
    end
    for i = 0, 5 do memory.u16(0x80011000)[i], memory.u16(0x80011100)[i] = math.random(0, 0xffff), math.random(0, 0xffff) end
    gpr[4], gpr[5], gpr[6], gpr[7] = file, 0x80013000, 0x80012000, 0x80011000
    memory.u32(tonumber(gpr[29]))[4], memory.u32(tonumber(gpr[29]))[5] = 0x80011100, 0x80011200
    return 'any'
end
