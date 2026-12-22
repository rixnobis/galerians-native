math.randomseed(450)
return function(case, gpr, memory)
    if case > 500 then return end
    local heading = math.random(0, 0xfff)
    memory.u16(tonumber(gpr[4]) + 0x1814)[0] = heading
    gpr[5] = case % 10 == 0 and heading or math.random(0, 0xfff)
    return case % 10 == 0 and 'the same' or 'any'
end
