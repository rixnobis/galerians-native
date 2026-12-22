math.randomseed(514)
return function(case, gpr, memory)
    if case > 300 then return end
    local actor, which = tonumber(gpr[4]), math.random(0, 1) == 0 and 4 or 7
    gpr[5] = which + math.random(0, 1) * 0x10000
    memory.u16(actor + 0x1814)[0] = math.random(0, 4095)
    memory.s16(0x80193250)[0] = math.random(0, 7)
    return which == 4 and 'part 4' or 'another'
end
