-- The bank is the one of the captured state, the rest is made up: the library needs its samples loaded.
math.randomseed(98)
return function(case, gpr, memory)
    if case > 300 then return end
    local function word(low, high) return math.random(low, high) + math.random(0, 0xffff) * 0x100 end
    local stack = memory.u32(tonumber(gpr[29]) + 16)
    gpr[5], gpr[6], gpr[7] = word(0, 15), word(0, 15), word(30, 90)
    local voice = math.random(-1, 23)
    stack[0], stack[1], stack[2] = word(0, 255), word(0, 255), voice % 0x100000000
    memory.u16(0x801bf7e8)[0] = math.random(15, 24)
    return voice < 0 and 'next voice' or 'this voice'
end
