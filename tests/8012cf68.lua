math.randomseed(2)
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4] = 0x80010000
    gpr[5] = math.random(0, 40)
    local flags = math.random(0, 0xffff)
    memory.u32(0x80011858)[0] = flags
    return flags % 2 == 1 and 'through the table' or 'unchanged'
end
