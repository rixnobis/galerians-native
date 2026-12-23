math.randomseed(888)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 150 then return end
    local at = 0x80010000
    for kind = 0, 1 do
        local count = math.random(0, 5)
        memory.u16(at)[0] = count
        at = at + 2
        for i = 0, count * (kind == 0 and 16 or 12) - 1 do memory.u16(at)[i] = math.random(0, 0xffff) end
        at = at + count * (kind == 0 and 32 or 24)
    end
    memory.u16(at)[0], memory.u16(at)[1] = math.random(0, 9), math.random(0, 9)
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80012000, 0x80011000, math.random(0, 0xffff)
    memory.u32(tonumber(gpr[29]))[4] = math.random(0, 0xffff)
    return 'any'
end
