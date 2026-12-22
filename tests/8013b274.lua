math.randomseed(296)
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 3 do
        for k = 0, 5 do memory.s16(0x801c1778 + i * 6336)[k] = math.random(0, 40) end
        memory.s16(0x801c1778 + i * 6336 + 0x13ac)[0] = math.random(0, 40)
    end
    return 'any'
end
