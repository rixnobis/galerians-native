math.randomseed(79)
return function(case, gpr, memory)
    if case > 1000 then return end
    local actor, divisor, other = 0x80012000, math.random(1, 20), math.random(0, 3)
    gpr[4] = actor
    gpr[5] = divisor + math.random(0, 0xffff) * 0x10000
    gpr[6] = other + math.random(0, 0xffff) * 0x10000
    for i = 0, 4 do memory.u16(actor + 0x1792 + i * 8)[0] = math.random(0, 0xffff) end
    memory.u16(actor + 0x1814)[0] = math.random(0, 9) == 0 and memory.u16(actor + 0x1792 + other * 8)[0] or math.random(0, 0xffff)
    return 'actor ' .. other
end
