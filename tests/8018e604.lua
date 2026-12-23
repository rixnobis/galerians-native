math.randomseed(903)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[21] = math.random(0, 1), 0x80010100
    for i = 0, 200 do memory.u16(0x80010100)[i] = math.random(0, 0xffff) end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 40)
    return 'any'
end
