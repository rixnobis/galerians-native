math.randomseed(778)
return function(case, gpr, memory)
    if case > 300 then return end
    local at = 0x80010000
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    if case % 3 == 0 then
        memory.u32(at)[0] = 0
        if case % 9 == 0 then memory.s16(at)[4] = 0 end
    elseif case % 10 == 1 then
        memory.s16(at)[case % 2] = 0
    end
    gpr[4], gpr[5] = 0x80010100, at
    return case % 3 == 0 and 'straight up or down' or 'any'
end
