-- Begins with a state of 8018b52c, whose inputs these are, too.
math.randomseed(930)
return function(case, gpr, memory)
    if case > 150 then return end
    -- The captured model from somewhere else, and now and then without some of its lists.
    local far = ({ 0, 30, 300, 3000 })[case % 4 + 1]
    local top, model = tonumber(memory.u32(0x801eb560)[0]), tonumber(gpr[4])
    for i = 5, 7 do memory.s32(top)[i] = memory.s32(top)[i] + math.random(-far, far) end
    -- Far away, or every depth is shifted down to the first entry of the table.
    if case % 5 > 0 then
        local camera = memory.s32(tonumber(memory.u32(0x801eb574)[0]))
        for i = 5, 7 do memory.s32(top)[i], camera[i] = math.random(-far, far), i == 7 and math.random(3000, 20000) or 0 end
    end
    for i = 0, 8 do memory.s16(top)[i] = memory.s16(top)[i] + math.random(-far, far) end
    for i = 0, 3 do if math.random(0, 5) == 0 then memory.u16(tonumber(memory.u32(model)[i]))[0] = 0 end end
    gpr[5] = math.random(0, 3)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    return 'moved by ' .. far
end
