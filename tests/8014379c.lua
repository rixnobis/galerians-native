math.randomseed(526)
return function(case, gpr, memory)
    if case > 400 then return end
    local which = math.random(0, 3)
    gpr[4] = 0x801c1778 + which * 6336
    for i = 1, 2 do memory.s16(0x801c1778 + i * 6336 + 0x72)[0] = ({ 17, 18, 3, 16 })[math.random(1, 4)] end
    return 'actor ' .. which
end
