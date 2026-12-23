math.randomseed(878)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[4] = math.random(0, 1) + math.random(0, 1) * 256
    local pad = 0x801ac900 + tonumber(gpr[4]) % 256 * 64
    memory.u8(tonumber(memory.u32(pad)[9]))[0], memory.u8(tonumber(memory.u32(pad)[10]))[0] = math.random(0, 255), math.random(0, 255)
    return 'any'
end
