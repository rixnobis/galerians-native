-- Begins with a state of 801471f4.
math.randomseed(660)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local modes = {}
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0], memory.u32(0x80193e08)[0] = 0, 0, case % 2
    for i = 0, 200 do modes[i] = math.random(0, 9) == 0 and math.random(0, 1) or nil end
    return case % 2 == 0 and 'as ever' or 'without a disc'
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    if frame < 20 and frame > 11 or frame % 23 == 0 then
        local word = frame < 20 and 0x801afe04 or 0x801afe10
        memory.u16(0x801acb64)[0] = bit.band(memory.u16(0x801acb64)[0], bit.bnot(memory.u32(word)[0]))
    end
    if frame > 20 and modes[frame] then memory.u16(0x801afea0)[0] = modes[frame] end
end, { drive = true, withoutArguments = true }
