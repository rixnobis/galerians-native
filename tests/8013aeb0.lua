-- Begins with a state of 8013a704.
math.randomseed(597)
return function(case, gpr, memory)
    if case > 40 then return end
    local actor = 0x80010000
    gpr[4], gpr[6] = actor, gpr[6] + 1
    memory.u16(actor + 0x6c)[0], memory.u16(actor + 0x64)[0], memory.u16(actor + 0x68)[0] = case % 8 + math.random(0, 100) * 8, math.random(0, 511), math.random(0, 65535)
    if case > 30 then gpr[6] = 1 end
    return case > 30 and 'no parts' or 'any page and palette'
end
