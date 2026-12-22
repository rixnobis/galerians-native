-- Begins with a state of 801471f4.
math.randomseed(659)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0], memory.u32(0x80193e08)[0] = 0, 0, case % 2
    return case % 2 == 0 and 'as ever' or 'without a disc'
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    -- The task it waits for is over.
    if frame == 12 then memory.u16(0x801acb64)[0] = bit.band(memory.u16(0x801acb64)[0], bit.bnot(memory.u32(0x801afe04)[0])) end
end, { drive = true, withoutArguments = true }
