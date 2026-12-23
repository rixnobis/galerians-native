math.randomseed(780)
return function(case, gpr, memory)
    if case > 200 then return end
    local far, stack = case % 4 == 0 and 60000 or 5000, tonumber(gpr[29])
    for i = 4, 7 do gpr[i] = math.random(-far, far) end
    memory.s32(stack)[4], memory.s32(stack)[5], memory.s32(stack)[6] = math.random(-far, far), math.random(-far, far), math.random(-3600, 3600)
    -- Straight down now and then.
    if case % 10 == 0 then gpr[7], memory.s32(stack)[5] = gpr[4], gpr[6] end
    return case % 10 == 0 and 'straight up or down' or 'any'
end
