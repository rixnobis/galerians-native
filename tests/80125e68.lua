math.randomseed(147)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801af32c 36;801af28c 2;801af2a8 2'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
