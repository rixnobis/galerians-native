math.randomseed(264)
return function(case, _, memory)
    if case > 60 then return end
    memory.u32(0x80190ed0)[0] = case % 2
    memory.u16(0x801ad700)[0] = math.random(0, 65535)
    for i = 0, 31 do memory.u32(0x801ad710)[i] = math.random(0, 0x7fffffff) * 2 + case % 2 end
    return case % 2 == 0 and 'first set' or 'second set'
end
