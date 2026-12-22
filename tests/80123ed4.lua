-- Begins with a state of 801471f4.
math.randomseed(559)
return function(case, gpr, memory)
    if case > 100 then return end
    memory.s16(0x801af1f0)[0], gpr[5] = math.random(-1, 2), math.random(0, 9) + math.random(0, 1) * 0x10000
    return memory.s16(0x801af1f0)[0] == 1 and 'held' or 'not held'
end
