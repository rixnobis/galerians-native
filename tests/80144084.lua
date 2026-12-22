math.randomseed(65)
return function(case, _, memory)
    if case > 50 then return end
    for i = 0, 3 do memory.u32(0x801c1778 + i * 6336 + 0x1858)[0] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    return 'random flags'
end
