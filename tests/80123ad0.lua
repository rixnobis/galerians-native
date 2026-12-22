math.randomseed(145)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801c1758 6;801adc80 12;801ae1f8 20;801ae214 2'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
