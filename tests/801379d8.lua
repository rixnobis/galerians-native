math.randomseed(476)
local SCENE, seed, over = 0x801af308, 0, 4
local function things(memory)
    memory.s16(0x801c0108)[0], memory.s16(0x80010002)[0] = math.random(0, 2), math.random(0, 4)
    for i = 0, 5 do memory.s16(0x801c00b0)[i] = math.random(-300, 300) end
    for i = 0, 4 do
        memory.s16(SCENE + 0x7a4)[i] = math.random(-1, 41)
        memory.s16(0x80010010)[i] = math.random(-1, 6)
        memory.s32(SCENE + 0x670)[i] = math.random(0, 200)
    end
end
local top
return function(case, gpr, memory)
    if case > 100 then return end
    seed, over = case, math.random(1, 12)
    gpr[4], gpr[5] = 0x80010000, 0x80010002
    memory.s16(0x80010000)[0] = 2
    memory.u32(0x801afdf0)[0], memory.u32(0x801c00bc)[0] = 0, 0x80010010
    memory.u32(SCENE + 0x6f8)[0] = math.random(0, 7)
    things(memory)
    return 'any things'
end, function(frame, memory)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    math.randomseed(seed * 1000 + frame)
    memory.s16(0x80010000)[0] = ({ 1, 2, 2, 2, 200, 201 })[math.random(1, 6)]
    memory.u32(0x801afdf0)[0] = math.random(0, 6) == 0 and 0x80 or 0
    memory.s16(0x801c0f90)[0] = frame < over and 1 or 0
    things(memory)
end
