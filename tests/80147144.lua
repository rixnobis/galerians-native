math.randomseed(160)
return function(case, _, memory)
    if case > 20 then return end
    for address, size in ('801afda8 68;801cad3c 6;801c2f08 32;801c47c8 32;801c6088 32;801c7948 32'):gmatch('(%x+) (%d+)') do
        for i = 0, tonumber(size) - 1 do memory.u8(tonumber(address, 16))[i] = math.random(0, 255) end
    end
    return 'random before'
end
