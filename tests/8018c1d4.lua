math.randomseed(765)
return function(case, gpr, memory)
    if case > 150 then return end
    gpr[4], gpr[5], gpr[6] = 0x80010000, 0x80010100, case % 3 == 0 and 0x80010000 or 0x80010200
    local far = case % 2 == 0 and 0x7fffffff or 4096
    for i = 0, 2 do memory.s32(0x80010000)[i], memory.s32(0x80010100)[i] = math.random(-far, far), math.random(-far, far) end
    return 'any'
end
