math.randomseed(229)
return function(case, gpr, memory)
    if case > 600 then return end
    local list, which = 0x80010000, math.random(0, 3)
    local record, scene = memory.u32(list + which * 16), gpr[4]
    gpr[5] = which
    gpr[6] = ({ 6, 5, 0x2006, 0x2001, 0x1000 })[math.random(1, 5)] * 0x10000 + math.random(0, 65535)
    gpr[7] = math.random(0, 0x7fffffff)
    memory.u32(scene + 0x30)[0] = list
    -- Asked: whether something can start, isActive of whom the first argument is, or nobody.
    record[0] = ({ 0, 0x80126200, 0x80122664 })[math.random(1, 3)]
    record[2] = math.random(0, 3) == 0 and 0xffffffff or 0x80126134
    memory.u32(scene + 0x3c)[0] = math.random(0, 7)
    return record[0] == 0 and 'not asked' or 'asked'
end
