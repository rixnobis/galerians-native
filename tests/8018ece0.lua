math.randomseed(723)
return function(case, gpr, memory)
    if case > 60 then return end
    local n = case % 9
    for i = 0, 7 do memory.s32(0x801eb588 + i * 40)[0] = (i == n or i > n and math.random(0, 1) == 0) and -3 or math.random(-2, 5) end
    return 'any'
end
