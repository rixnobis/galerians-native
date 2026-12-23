math.randomseed(861)
-- The drive is made up of functions that write down what they are told: CdControl, CdRead, which fills one sector with numbers, CdReadSync, which gives one answer after the other from a list, and then startReading, the end of a task, and what is called in the end.
local function put(memory, at, words) for i, word in ipairs(words) do memory.u32(at)[i - 1] = word end end
return function(case, gpr, memory)
    if case > 200 then return end
    -- CdIntToPos writes three bytes of a place, and the fourth is left over on the stack. It isn't written down.
    put(memory, 0x8017345c, { 0x3c088001, 0x8ca90000, 0xad040200, 0x00094a00, 0x03e00008, 0xad090204 })
    put(memory, 0x80175e30, { 0x3c088001, 0x8d090004, 0, 0x01095021, 0xad440100, 0xad460108, 0x240b0200, 0xacab0000, 0x256bffff, 0x1560fffd, 0x24a50004, 0x25290010, 0x03e00008, 0xad090004 })
    put(memory, 0x80175fcc, { 0x3c088001, 0x8d090000, 0, 0x01095021, 0x8d420010, 0x25290004, 0x03e00008, 0xad090000 })
    put(memory, 0x8018e484, { 0x3c088001, 0xad040300, 0xad050304, 0xad060308, 0x03e00008, 0xad07030c })
    put(memory, 0x8018536c, { 0x03e00008, 0 })
    put(memory, 0x80010800, { 0x3c088001, 0x03e00008, 0xad040310 })
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = 0, 0
    -- How many sectors are left, each time it is asked. Now and then an error.
    local at, error = 0, case % 5 == 0
    for _ = 1, 2 do
        for left = math.random(1, 4), 0, -1 do
            memory.s32(0x80010010)[at] = error and left == 1 and -1 or left
            at = at + 1
        end
    end
    local archive = tonumber(gpr[4])
    memory.s32(archive)[22] = case % 10 == 1 and 0 or -1
    memory.u32(archive)[23] = math.random(0, 1) * 0x80010800
    memory.u32(archive)[25], memory.u32(archive)[26], memory.u32(archive)[27] = math.random(0, 200000), math.random(0, 900), math.random(0, 3)
    memory.u16(archive)[57] = math.random(0, 2) == 0 and 0 or math.random(1, 2000)
    gpr[5] = 0x80012000
    return case % 10 == 1 and 'not this kind' or error and 'an error' or 'any'
end
