math.randomseed(439)
local KEYPAD = 0x801ad1c0
-- All in configuration 0. The buttons have to be in the words any way they like.
return function(case, gpr, memory)
    if case > 2000 then return end
    local key = math.random(0, 11)
    memory.s16(KEYPAD + 0x4a0)[0], memory.s16(KEYPAD + 0x4a2)[0] = key % 5, math.min(2, math.floor(key / 5))
    local function buttons(few)
        if math.random(0, 1) == 0 then return 0 end
        return few and 2 ^ math.random(0, 15) or math.random(0, 0xffff)
    end
    memory.u16(0x801ac8e0)[0], memory.u16(0x801ac8dc)[0], memory.u16(0x801ac8d8)[0] = buttons(case % 4 > 0), buttons(false), buttons(case % 4 > 0)
    return key < 10 and 'a key' or 'the tall key'
end
