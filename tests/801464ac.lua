math.randomseed(159)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('8019315a 2;801c7ac0 2;801c84d8 2;801c8ef0 2;801c9908 2;801ca320 2'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
