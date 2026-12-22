math.randomseed(487)
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4] = case <= 3 and case - 3 or math.random(1, 30)
    return case <= 3 and 'none' or 'some frames'
end, function(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
end, { shared = { 368, 304 } }
