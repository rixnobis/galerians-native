-- Begins with a state of 801457e4.
math.randomseed(603)
local function pose(memory, part)
    for k = 0, 8 do memory.s16(part + 0x88)[k] = math.random(-4096, 4096) end
    for k = 0, 2 do
        memory.s32(part + 0x9c)[k], memory.s32(part + 0xa8)[k] = math.random(-3000, 3000), math.random(-300, 300)
        memory.s16(part + 0xb8)[k], memory.s16(part + 0xc0)[k], memory.s16(part + 0xec)[k] = math.random(-50, 50), math.random(-4096, 4096), math.random(-4096, 4096)
        memory.s32(part + 0xdc)[k] = math.random(-120, 120)
    end
end
return function(case, gpr, memory)
    if case > 100 then return end
    local actor, count = 0x801c1778 + math.random(0, 1) * 6336, case % 5 == 0 and math.random(-1, 2) or math.random(3, 19)
    gpr[4], memory.s16(actor + 0x1398)[0] = actor, count
    for i = 1, count - 1 do pose(memory, actor + 0x88 + i * 244) end
    return count < 2 and 'no parts' or 'some'
end
