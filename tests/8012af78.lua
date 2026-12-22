math.randomseed(505)
local SCENE = 0x801af308
local CONTROLLER = 0x80010100
local seed, top, over = 0, nil, 30
return function(case, gpr, memory)
    if case > 60 then return end
    seed, over = case, math.random(10, 90)
    gpr[4] = SCENE
    memory.s16(SCENE + 0xaec)[0], memory.s16(SCENE + 0xaec)[1], memory.s16(SCENE + 0xaec)[2] = math.random(1, 4), math.random(0, 10), math.random(0, 1)
    memory.s16(0x80191794)[0] = math.random(0, 2)
    -- What the library asks for the state of a controller: a function that gives the address of what is known about it.
    memory.u32(0x801ac83c)[0] = 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1], memory.u32(0x80010000)[2] = 0x3c028001, 0x03e00008, 0x34420100  -- lui $v0, 0x8001; jr $ra; ori $v0, $v0, 0x100
    memory.u8(CONTROLLER)[55], memory.u8(CONTROLLER)[73] = 1, case % 3 == 0 and 2 or 6
    return case % 3 == 0 and "can't shake" or 'can shake'
end, function(frame, memory)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    math.randomseed(seed * 1000 + frame)
    if seed == 0 and frame == 1 then over = 40 end
    -- Those that move something, and in the end one of those that leave.
    local buttons = ({ 0x1000, 0x4000, 0x8000, 0x2000, 0x2000, 0 })[math.random(1, 6)]
    if frame >= over then buttons = 2 ^ math.random(0, 15) end
    memory.u16(0x801ac8dc)[0] = buttons
    if seed % 7 == 5 and frame == 12 then memory.u8(CONTROLLER)[73] = math.random(0, 1) * 2 end
end
