-- Begins with a state of 801471f4.
math.randomseed(579)
return function(case, gpr, memory)
    if case > 200 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    local count = math.random(-1, 40)
    memory.u16(0x8019182c)[0] = math.random(0, 9) > 0 and 1 or 0
    gpr[4], gpr[5], gpr[6] = 0x80010001, word(), count % 0x100000000
    for i = 0, 11 do memory.u32(0x80010000)[i] = word() end
    return memory.u16(0x8019182c)[0] == 0 and 'off' or count > 32 and 'more than there are' or count < 1 and 'none' or 'some'
end
