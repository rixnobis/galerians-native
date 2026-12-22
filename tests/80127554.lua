-- Begins with a state of 801471f4.
math.randomseed(651)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local scene, part, is4 = 0x801af308, case % 4, case % 8 >= 4
    gpr[4] = scene
    memory.u32(scene)[0], memory.u16(scene + 0xc)[0] = part, is4 and 4 or math.random(0, 3)
    for i = 0, 40 do memory.u16(0x801af2b0)[i] = math.random(0, 0xffff) end
    memory.u16(0x801af2b2)[0] = math.random(1, 200)
    for i = 0, 40 do memory.u32(scene + 0x698)[i] = 0xffffffff end
    for i = 0, 2 do memory.u32(0x801fb408)[i] = math.random(1, 0xffff) end
    return 'part ' .. part .. (is4 and ', place 4' or '')
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        -- Which file it is depends on the part, and only the first two are on this disc. For the others there is one without any sounds in it.
        local part = memory.u32(0x801af308)[0]
        if part < 2 then
            readFile()
        else
            local at = memory.u32(tonumber(memory.u32(0x80191318)[0]))
            for i = 0, 400 do at[i] = 0 end
            at[0], at[1], at[3] = 16, 400, 300
            -- And the task that reads is over.
            memory.u16(0x801acb64)[0] = bit.band(memory.u16(0x801acb64)[0], bit.bnot(bit.lshift(1, memory.u16(0x801eb580)[0])))
        end
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
