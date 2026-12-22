math.randomseed(418)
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
    if case > 300 then return end
    local key = screen(memory)
    local delete, count = math.random(0, 2) == 0, math.random(0, 8)
    gpr[4] = delete and 89 or math.random(0, 9)
    memory.s16(KEYPAD + 0x4f0)[0] = count
    memory.s32(KEYPAD + 0x4a4)[0] = ({ -1, 0, math.random(1, 9), math.random(0, 0x7fffffff) })[math.random(1, 4)]
    return (delete and 'delete, ' or 'a digit, ') .. (count == 8 and 'full' or 'not full')
end
