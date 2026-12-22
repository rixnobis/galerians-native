math.randomseed(70)
return function(case, gpr, memory)
    if case > 2000 then return end
    local player, scene = 0x801c1778, 0x80010000
    gpr[4] = scene
    -- One thing at most is in the way, so that each condition gets to decide.
    local wrong = math.random(0, 11)
    memory.s16(player + 4)[0] = wrong == 1 and math.random(-1, 4) or 0
    memory.u16(player + 0x185c)[0] = wrong == 2 and math.random(1, 60) or 0
    memory.u16(player + 0x176e)[0] = wrong == 3 and 1 or 0
    memory.u16(player + 0x1770)[0] = wrong == 4 and 1 or 0
    memory.u32(player + 0x1858)[0] = math.random(0, 0x3fff) + (wrong == 5 and 0x4000 or 0)
    memory.u32(scene + 0x3c)[0] = math.random(0, 3) * 4 + math.random(0, 1) + (wrong == 6 and 2 or 0)
    memory.s16(0x80191340)[0] = wrong == 7 and math.random(-1, 1) or 0
    memory.u32(0x801e2288)[0] = math.random(0, 15) + (wrong == 8 and 16 or 0)
    memory.s16(0x801acc42)[0] = wrong == 9 and math.random(-10, 250) or math.random(245, 255)
    memory.u16(0x801ac8dc)[0] = wrong == 10 and math.random(0, 0xffff) or 0xffff
    memory.s16(0x801afdf4)[0] = math.random(0, 5)
    return wrong == 0 and 'nothing in the way' or 'maybe something'
end
