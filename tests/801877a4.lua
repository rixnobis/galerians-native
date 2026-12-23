math.randomseed(761)
return function(case, gpr, memory)
    if case > 150 then return end
    local TOP, WORK = 0x80010000, 0x80010100
    memory.u32(0x801eb560)[0], memory.u32(0x801e2588)[0] = TOP, WORK
    for i = 0, 8 do memory.s16(TOP)[i], memory.s16(WORK)[i] = math.random(-4096, 4096), math.random(-4096, 4096) end
    memory.u16(TOP)[9], memory.u16(WORK)[9] = math.random(0, 0xffff), math.random(0, 0xffff)
    local far = case % 3 == 0 and 0x7fffffff or 5000
    for i = 5, 7 do memory.s32(TOP)[i], memory.s32(WORK)[i] = math.random(-far, far), math.random(-far, far) end
    for i = 4, 6 do gpr[i] = math.random(-far, far) end
    return 'any'
end
