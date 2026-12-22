-- Begins with a state of 801471f4.
math.randomseed(651)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local scene, part, is4 = 0x801af308, case % 5, case % 10 >= 5
    gpr[4] = scene
    memory.u32(scene)[0], memory.u16(scene + 0xc)[0] = part, is4 and 4 or math.random(0, 3)
    for i = 0, 40 do memory.u16(0x801af2b0)[i] = math.random(0, 0xffff) end
    memory.u16(0x801af2b2)[0] = math.random(1, 200)
    for i = 0, 40 do memory.u32(scene + 0x698)[i] = 0xffffffff end
    for i = 0, 2 do memory.u32(0x801fb408)[i] = math.random(1, 0xffff) end
    return 'part ' .. part .. (is4 and ', place 4' or '')
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
