math.randomseed(265)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u16(gpr[4] + 8)[0] = case % 8 + math.random(0, 100) * 8
    memory.u32(tonumber(gpr[29]) + 16)[0] = math.random(0, 65535)
    gpr[7] = math.random(0, 511)
    if case > 30 then gpr[6] = 0 end
    return case > 30 and 'no parts' or 'any page and palette'
end
