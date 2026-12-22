math.randomseed(500)
local PLAYER = 0x801c1778
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(PLAYER + 0x1850)[0], memory.u32(PLAYER + 0x184c)[0] = 0x80010000, 0x80010010
    for i = 0, 1 do
        local note = memory.u8(0x80010000 + i * 16)
        note[0], note[1], note[2] = math.random(0, 7), math.random(0, 7), math.random(36, 84)
    end
    return 'any'
end
