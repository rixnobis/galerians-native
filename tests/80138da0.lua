math.randomseed(470)
return function(case, gpr, memory)
    if case > 80 then return end
    local isListed = case % 4 ~= 0
    gpr[4] = math.random(0, 500)
    gpr[5] = isListed and memory.u16(0x80192df8 + case % 10 * 28)[0] or math.random(100, 127)
    memory.u32(0x80191318)[0] = 0x80010000
    for i = 0, 255 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    for i = 0, 82 do memory.u32(0x801c14a0)[i] = math.random(0, 0x7fffffff) end
    for i = 0, 1 do memory.u32(0x801af308 + 0x6f8)[i] = math.random(0, 0x7fffffff) end
    memory.s16(0x801af308 + 0x7f6)[0] = math.random(0, 40)
    return isListed and 'an item of the list' or 'another number'
end
