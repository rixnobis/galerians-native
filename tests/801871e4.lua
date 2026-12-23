math.randomseed(881)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = 0x80010000
    memory.u16(0x80010000)[115], memory.u8(0x80010000)[70] = math.random(0, 1) * math.random(1, 0xffff), math.random(253, 255)
    return 'any'
end
