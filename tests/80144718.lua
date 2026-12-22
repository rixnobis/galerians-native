math.randomseed(274)
return function(case, gpr, memory)
    if case > 200 then return end
    for i = 0, 7 do memory.u8(tonumber(gpr[4]) + 0x9b0)[i] = math.random(0, 255) end
    return 'any'
end
