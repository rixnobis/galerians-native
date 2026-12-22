math.randomseed(102)
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 339 do memory.u8(0x801cb358)[i] = math.random(0, 255) end
    return 'over anything'
end
