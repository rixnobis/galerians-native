-- Begins with a state of 801471f4.
math.randomseed(655)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    for i = 0, 0x4ff do memory.u32(0x801cb4c0)[i] = math.random(0, 0x7fffffff) end
    return 'as it is'
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
