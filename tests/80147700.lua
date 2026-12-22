math.randomseed(120)
return function(case, _, memory)
    if case > 1000 then return end
    local spread = case <= 500 and 4000 or 60000
    for i = 0, 3 do
        local actor = 0x801c1778 + i * 6336
        memory.s16(actor)[0] = i
        memory.s16(actor + 4)[0] = math.random(0, 3) == 0 and -1 or math.random(0, 20)
        for k = 0, 2 do memory.s32(actor + 0x218)[k] = math.random(-spread, spread) end
        for k = 0, 3 do memory.s16(actor + 0x1790 + k * 8)[0] = math.random(-1, 1) end
    end
    return spread == 4000 and 'near' or 'far'
end
