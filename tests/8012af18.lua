-- Begins with a state of 801471f4.
math.randomseed(574)
-- A list whose first word isn't 1 opens and never plays.
local LIST, STREAM = 0x80010000, 0x80011000
local over = 0
return function(case, gpr, memory)
    if case > 20 then return end
    local starts = case % 4 == 0
    memory.u32(0x801acbb8)[0], memory.u32(LIST)[0] = 0, 0
    memory.u32(0x80193df8)[0], memory.u32(0x80193e08)[0], memory.u32(0x801939e4)[0] = starts and 1 or 0, 0, LIST
    memory.u32(0x801939e8)[0], over = starts and 0 or STREAM, math.random(1, 40)
    memory.u32(STREAM + 0x14)[0] = not starts and math.random(0, 9) or 0
    gpr[4] = math.random(0, 20)
    return starts and 'never plays' or memory.u32(STREAM + 0x14)[0] % 4 == 0 and 'silent' or 'plays'
end, function(frame, memory)
    if frame == over then memory.u32(STREAM + 0x14)[0] = 0 end
end, {
    -- finishFrame reads clocks, and the port waits for it at other times than the original.
    timed = { 0x80009010, 0x80194ae0, 0x801acb24, 0x801e22d8, 0x801e22dc },
}
