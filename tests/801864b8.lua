math.randomseed(879)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4] = math.random(0, 1) + math.random(0, 1) * 256
    local pad = 0x801ac900 + tonumber(gpr[4]) % 256 * 64
    memory.u8(pad)[59], gpr[5] = math.random(0, 255), math.random(0, 2)
    return 'any'
end
