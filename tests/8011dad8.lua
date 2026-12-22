math.randomseed(438)
local KEYPAD = 0x801ad1c0
return function(case, gpr, memory)
    if case > 60 then return end
    local count = math.random(-1, 8)
    memory.s16(KEYPAD + 0x4a8)[0] = count
    for i = 0, 7 do memory.s16(KEYPAD + 0x500)[i] = math.random(0, 9) == 0 and math.random(-20, 2000) or math.random(0, 9) end
    memory.u32(KEYPAD + 0x510)[0] = 0x80010000
    return count < 1 and 'none' or 'digits'
end
