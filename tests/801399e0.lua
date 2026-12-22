math.randomseed(508)
-- The pictures are the ones of the disc.
local SCENE, PROJECTOR = 0x801af308, 0x801c14a0
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local seed, top = 0, nil
return function(case, gpr, memory)
    if case > 30 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    gpr[4] = SCENE
    return 'the same thing'
end, function(frame, memory, readFile)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    -- Back and on, and to the end after a while.
    math.randomseed(seed * 1000 + frame)
    memory.u16(0x801ac8e0)[0] = math.random(0, 3) == 0 and 2 ^ math.random(12, 15) or 0
    memory.u16(0x801ac8dc)[0] = frame > 60 + seed * 3 and 2 ^ math.random(0, 15) or 0
end
