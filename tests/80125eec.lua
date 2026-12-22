math.randomseed(230)
return function(case, gpr, memory)
    if case > 600 then return end
    local record, scene = memory.u32(0x801af298), gpr[4]
    record[0] = ({ 0, 0x80126200, 0x80122664 })[math.random(1, 3)]
    record[2] = math.random(0, 3) == 0 and 0xffffffff or 0x80126134
    for i = 5, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    memory.u32(scene + 0x3c)[0], memory.u32(scene + 0x40)[0] = math.random(0, 7), math.random(0, 7)
    memory.u16(scene + 0x26)[0] = 5
    return record[0] == 0 and 'not asked' or 'asked'
end
