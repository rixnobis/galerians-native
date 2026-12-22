math.randomseed(510)
return function(case, gpr, memory)
    if case > 200 then return end
    local which, shown = math.random(0, 9), ({ 0, 1, 0x10000, 0xffff })[math.random(1, 4)]
    gpr[4], gpr[5] = which + math.random(0, 1) * 0x10000, shown
    memory.u16(0x801c7ac0 + which * 2584 + 0xa0a)[0] = math.random(0, 0xffff)
    return shown % 0x10000 == 0 and 'hidden' or 'shown'
end
