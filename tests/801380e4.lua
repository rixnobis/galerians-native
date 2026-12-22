math.randomseed(495)
local SCENE, PLAYER = 0x801af308, 0x801c1778
local over = 0
return function(case, gpr, memory)
    if case > 300 then return end
    local drug = math.random(-1, 7)
    gpr[4], gpr[5] = SCENE, math.random(0, 1) + math.random(0, 9) * 0x10000
    memory.s16(0x801c149a)[0] = drug
    for i = 0, 2 do memory.s32(SCENE + 0x670)[i] = math.random(0, 230) end
    memory.s16(PLAYER + 0x1824)[0] = math.random(-10, 230)
    memory.u16(SCENE + 0x664)[0] = math.random(0, 130)
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], bit.bnot(0x800000))
    memory.u32(SCENE + 0xae8)[0] = bit.band(memory.u32(SCENE + 0xae8)[0], bit.bnot(4))
    over = math.random(0, 3) == 0 and math.random(1, 30) or 0
    return 'drug ' .. drug
end, function(frame, memory)
    if frame == over then memory.u32(SCENE + 0xae8)[0] = bit.bor(memory.u32(SCENE + 0xae8)[0], 4) end
end
