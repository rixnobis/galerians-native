math.randomseed(445)
return function(case, gpr, memory)
    if case > 60 then return end
    local level = math.random(0, 4)
    memory.u16(tonumber(gpr[4]) + 0x68c)[0] = level
    gpr[6] = math.random(-50, 300) % 0x20000
    return 'level ' .. level
end
