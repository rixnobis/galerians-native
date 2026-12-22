math.randomseed(480)
local over = 60
return function(case, gpr, memory)
    if case > 20 then return end
    over = case % 2 == 0 and math.random(1, 190) or 0
    return over > 0 and 'stopped' or 'to the end'
end, function(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == over then memory.u32(0x80193254)[0] = 0 end
end, { shared = { 376, 304 } }
