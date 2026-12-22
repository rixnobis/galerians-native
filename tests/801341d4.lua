math.randomseed(210)
return function(case, gpr, memory)
    if case > 102 then return end
    local movie = memory.u32(0x801c0018)[0]
    local late = case <= 2
    for i = 0, 11 do memory.u16(movie)[i] = math.random(0, 65535) end
    memory.u32(movie + 48)[0] = case % 2
    memory.u32(movie + 52)[0] = late and 0 or math.random(1, 3)
    return late and 'never comes' or 'done'
end
