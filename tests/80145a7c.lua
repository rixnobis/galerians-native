math.randomseed(517)
return function(case, gpr, memory)
    if case > 3000 then return end
    local wild = case % 4 == 0
    for i = 4, 5 do gpr[i] = wild and math.random(0, 0xffff) + math.random(0, 0xffff) * 0x10000 or math.random(0, 4095) end
    return wild and 'any halfword' or 'angles'
end
