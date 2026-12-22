math.randomseed(149)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801b24f8 32;801c2fd0 4;801c4890 4;801c6150 4;801c7a10 4'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
