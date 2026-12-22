math.randomseed(162)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801cad58 8;801c2efa 2;801c47ba 2;801c607a 2;801c793a 2'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
