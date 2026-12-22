math.randomseed(273)
return function(case, gpr, memory)
    if case > 30 then return end
    local zones = memory.u8(tonumber(gpr[4]) + 16)[0]
    gpr[5] = case % 3 == 0 and zones - 1 or math.random(zones, 40)
    return case % 3 == 0 and 'the last zone' or 'no such zone'
end
