math.randomseed(146)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801c1768 16;801c2ff4 4;801c48b4 4;801c6174 4;801c7a34 4'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
