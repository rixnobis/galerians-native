-- Begins with a state of 801471f4.
math.randomseed(610)
return function(case, gpr, memory)
    if case > 600 then return end
    for i = 0, 3 do
        local actor = 0x801c1778 + i * 6336
        memory.u16(actor + 0x185c)[0], memory.s16(actor + 4)[0], memory.s16(actor + 0x72)[0] = math.random(0, 3) == 0 and 24 or 1, math.random(-1, 3), math.random(3, 5)
    end
    gpr[4], gpr[5] = 0x801c1778 + math.random(0, 3) * 6336, math.random(3, 5) + math.random(0, 9) * 0x10000
    return 'any'
end
