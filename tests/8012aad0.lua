math.randomseed(409)
return function(case, gpr, memory)
    if case > 40 then return end
    local piece = tonumber(gpr[4])
    for i = 0, 3 do memory.u8(piece)[i] = math.random(0, 255) end
    for i = 5, 7 do memory.u8(piece)[i] = math.random(0, 255) end
    return 'anywhere, any colour'
end
