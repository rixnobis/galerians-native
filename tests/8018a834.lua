math.randomseed(928)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 150 then return end
    local n, entry, at = math.random(0, 8), 0x80010000, 0x80010100
    memory.u32(entry)[0] = at % 0x1000000
    for i = 0, n do
        memory.u32(at)[0], memory.u32(at)[1] = i < n and (at + 48) % 0x1000000 + math.random(1, 12) * 0x1000000 or 0xffffff, math.random(0, 0x7fffffff)
        at = at + 48
    end
    gpr[4], gpr[5], gpr[6] = entry, math.random(0, 0x7fffffff), math.random(-1, 8)
    return 'any'
end
