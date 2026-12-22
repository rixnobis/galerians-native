-- Begins with a state of 8013ab8c.
math.randomseed(598)
-- Every part has the shapes of the one that state draws.
return function(case, gpr, memory)
    if case > 60 then return end
    local from, parts = memory.u32(tonumber(gpr[4])), 0x801c15f0
    for i = 1, 28 do
        local part = memory.u32(parts + i * 244)
        for k = 0, 60 do part[k] = from[k] end
        for k = 0, 2 do
            memory.s16(parts + i * 244 + 0xb8)[k], memory.s16(parts + i * 244 + 0xc0)[k] = math.random(-50, 50), math.random(0, 4095)
            memory.s32(parts + i * 244 + 0xc8)[k] = math.random(-60, 60)
        end
    end
    memory.s16(0x80192f6e)[0], memory.s16(0x80192f6c)[0] = math.random(0, 4095), math.random(10, 300)
    return 'any'
end
