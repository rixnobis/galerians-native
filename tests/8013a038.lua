math.randomseed(154)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801c16e4 112;80192f68 4'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
