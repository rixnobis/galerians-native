math.randomseed(405)
local SCENE, ANSWER, PLAYER = 0x801af308, 0x801afeda, 0x801c1778
return function(case, gpr, memory)
    if case > 60 then return end
    local scene, list = tonumber(gpr[4]), 0
    local full, answer = math.random(0, 1) == 0, math.random(0, 2)
    gpr[5] = math.random(0, 60)
    gpr[6] = math.random(0, 0xffff)
    for i = 0, 11 do memory.s16(scene + 0x7f8)[i] = (full or i < 6) and math.random(1, 60) or -1 end
    memory.s16(ANSWER)[0] = answer
    memory.u32(scene + 0x3c)[0] = math.random(0, 1) * 4
    memory.u16(PLAYER + 0x185c)[0] = math.random(0, 1) * 3
    return (full and 'no room' or 'room') .. ', answer ' .. answer
end, function(frame, memory)
    if frame == 3 then memory.u16(PLAYER + 0x185c)[0] = 0 end
    -- The texts come and go.
    memory.u32(SCENE + 0x3c)[0] = bit.band(math.floor(frame / 5), 1) * 4
end
