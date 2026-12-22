math.randomseed(161)
return function(case, _, memory)
    if case > 60 then return end
    for i = 0, 3 do
        local actor = 0x801c1778 + i * 6336
        memory.s16(actor)[1], memory.s16(actor)[2] = math.random(0, 40), math.random(-1, 1)
        memory.u16(actor + 0x1824)[0] = math.random(0, 200)
    end
    return 'some there'
end
