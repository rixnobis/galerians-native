-- Begins with a state of 801471f4.
math.randomseed(649)
-- The first task is another one here: it takes a line of 16 bytes at a time from 80010000h, whose first three halfwords are for startFade (8011cdach) unless the first is -1, and then come the colour of the background and whether that is all.
local TASK = { 0x3c108001, 0x86040000, 0x2408ffff, 0x10880003, 0x86050002, 0x0c04736b, 0x86060004, 0x8e0a0008, 0x3c0b801b, 0xad6ace2c, 0x8e0d000c, 0x3c0c8019, 0x0c0614e7, 0xad8d0e04, 0x08049f83, 0x26100010 }
return function(case, gpr, memory)
    if case > 24 then return end
    for i, word in ipairs(TASK) do memory.u32(0x80127e08)[i - 1] = word end
    local frames = math.random(3, 12)
    if case % 8 == 7 then frames = 1 end
    for i = 0, frames - 1 do
        local line, starts = 0x80010000 + i * 16, i % 5 == 0 and case % 8 ~= 6
        local halves = memory.s16(line)
        halves[0] = starts and ({ 0, 255, 128, 40 })[math.random(1, 4)] or -1
        halves[1], halves[2] = ({ -1, 0, 1, 3, 6 })[math.random(1, 5)], math.random(0, 400)
        memory.u32(line)[2], memory.u32(line)[3] = math.random(0, 0xffffff), i == frames - 1 and 1 or 0
    end
    memory.u32(0x80190e04)[0] = 0
    return case % 8 == 7 and 'over at once' or case % 8 == 6 and 'no fade' or 'some frames'
end, nil, { tasks = true }
