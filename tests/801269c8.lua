-- What it loads are the files of the disc.
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 3 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.s16(0x801912da)[0] = case - 1
    return 'part ' .. case - 1
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
