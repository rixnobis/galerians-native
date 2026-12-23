math.randomseed(773)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x801eb560)[0] = 0x80010000
    for i = 0, 7 do memory.u32(0x80010000)[i], memory.u32(0x80010100)[i] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff) end
    gpr[4] = case % 4 == 0 and 0 or 0x80010100
    return case % 4 == 0 and 'none' or 'one'
end
