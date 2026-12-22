math.randomseed(497)
-- Everything is loaded here, so the files are the ones of the disc.
local SCENE = 0x801af308
local FLAGS = SCENE + 0xae8
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local seed, top = 1, nil
return function(case, gpr, memory)
    if case > 6 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.u32(SCENE + 0x248)[0] = case % 2
    return case % 2 == 0 and 'a new game' or 'one that goes on'
end, function(frame, memory, readFile)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    -- Fades get to where they go, and the room itself has been set up after a few frames.
    if frame % 4 == 0 then memory.s16(0x801acc40)[1] = memory.s16(0x801acc40)[0] end
    local flags = memory.u32(FLAGS)
    if frame % 10 == 9 then flags[0] = bit.band(flags[0], bit.bnot(0x40)) end
    -- Rooms are left now and then, and at some point all is over.
    if bit.band(flags[0], 0x60) == 0 and frame % (20 + seed) == 0 then
        flags[0] = bit.bor(flags[0], frame > 120 and 0x1e or frame % 4 == 0 and 6 or 4)
    end
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end, { withoutArguments = true }
