-- Begins with a state of 801471f4.
math.randomseed(654)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local TABLE = 0x801bc7a0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    for i = 0, 12 do memory.s16(TABLE + i * 24)[0] = math.random(44, 60) end
    memory.s16(0x801c1778)[0] = math.random(-1, 11)
    for i = 0, 12 do
        if memory.s16(TABLE + i * 24)[0] == 54 then return 'is there' end
    end
    return 'is to be loaded'
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
