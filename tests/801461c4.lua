math.randomseed(21)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4] = 0x80010000
    local gauge, amount = math.random(-5, 100), math.random(-5, 120)
    if case > 700 then gauge, amount = math.random(-0x8000, 0x7fff), math.random(-0x20000, 0x20000) end
    gpr[5] = amount % 0x100000000
    memory.s16(0x8001182e)[0] = gauge
    memory.u16(0x801af970)[0] = math.random(0, 9) == 0 and 1 or 0
    return case > 700 and 'whole range' or 'small'
end
