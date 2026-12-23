math.randomseed(941)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 40 then return end
    local reader = 0x80010100
    memory.u32(reader)[8], memory.u32(reader)[1] = 0x80010200, math.random(0, 9)
    for i = 0, 31 do memory.u32(0x80010200)[i] = math.random(0, 0xffff) * 65536 + math.random(0, 0xffff) end
    gpr[4] = reader
    return 'any'
end
