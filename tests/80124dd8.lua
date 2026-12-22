math.randomseed(471)
local WANTED, FLAGS = 0x801ae214, 0x801af308 + 0xae8
-- When the text is over, and what ends it earlier: the bit in the scene, or another text. The captured ones have a short one.
local over, stop, other = 9, 0, 0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(FLAGS)[0] = bit.band(memory.u32(FLAGS)[0], bit.bnot(0x80))
    memory.s16(WANTED)[0] = 1
    over, stop, other = math.random(1, 14), case % 3 == 1 and math.random(1, 22) or 0, case % 3 == 2 and math.random(1, 22) or 0
    return ({ [0] = 'to the end', 'stopped', 'another text' })[case % 3]
end, function(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == over then memory.s16(WANTED)[0] = 0 end
    if frame == other then memory.s16(WANTED)[0] = 1 end
    -- And that one is over, too.
    if other > 0 and frame == other + 5 then memory.s16(WANTED)[0] = 0 end
    if frame == stop then memory.u32(FLAGS)[0] = bit.bor(memory.u32(FLAGS)[0], 0x80) end
end
