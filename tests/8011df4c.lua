math.randomseed(417)
local KEYPAD = 0x801ad1c0
-- Any pictures, and the cursor at one of the eleven keys.
local function screen(memory)
    for i = 0, 31 do memory.u16(KEYPAD + 0x4b0)[i] = math.random(0, 1023) end
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    local key = math.random(0, 10)
    memory.s16(KEYPAD + 0x4a0)[0], memory.s16(KEYPAD + 0x4a2)[0] = key % 5, math.floor(key / 5)
    return key
end
return function(case, gpr, memory)
    if case > 40 then return end
    local key = screen(memory)
    if case > 20 then memory.s16(KEYPAD + 0x4a0)[0], memory.s16(KEYPAD + 0x4a2)[0] = math.random(-30000, 30000), math.random(-30000, 30000) end
    return case > 20 and 'far out' or 'at a key'
end
