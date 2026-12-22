math.randomseed(127)
return function(case, gpr, memory)
    if case > 100 then return end
    local which = math.random(0, 3)
    gpr[4], gpr[5] = 0x801c1778 + which * 6336, math.random(0, 200)
    memory.s16(gpr[4])[0], memory.s16(gpr[4])[1] = which, math.random(0, 40)
    memory.s16(0x801cad40)[0] = math.random(0, 1)
    return which == 0 and 'player' or 'other'
end
