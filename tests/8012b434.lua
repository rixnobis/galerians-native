math.randomseed(491)
local top, over = nil, 100
return function(case, gpr, memory)
    if case > 20 then return end
    over = math.random(1, 100)
    if case % 10 == 0 then memory.u32(0x80191468)[0] = 0 end
    memory.u32(0x8019179c)[0] = case % 7 == 0 and 0 or 1
    return case % 10 == 0 and 'nothing to show' or case % 7 == 0 and 'over at once' or 'shows it'
end, function(frame, memory)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == over then memory.u32(0x8019179c)[0] = 0 end
end
