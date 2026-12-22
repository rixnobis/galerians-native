-- Begins with a state of 801471f4.
math.randomseed(607)
return function(case, gpr, memory)
    if case > 40 then return end
    local actor = 0x801c1778 + math.random(0, 3) * 6336
    gpr[4], memory.u32(actor + 0x1858)[0], memory.u16(actor + 0x185c)[0] = actor, math.random(0, 0x7fffffff), math.random(1, 30)
    return bit.band(memory.u32(actor + 0x1858)[0], 2) == 0 and 'goes on' or 'over'
end
