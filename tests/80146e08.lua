-- Begins with a state of 801457e4.
math.randomseed(624)
local function pose(memory, part)
    for k = 0, 8 do memory.s16(part + 0x88)[k] = math.random(-4096, 4096) end
    for k = 0, 2 do
        memory.s32(part + 0x9c)[k], memory.s32(part + 0xa8)[k] = math.random(-3000, 3000), math.random(-300, 300)
        memory.s16(part + 0xb8)[k], memory.s16(part + 0xc0)[k], memory.s16(part + 0xec)[k] = math.random(-50, 50), math.random(-4096, 4096), math.random(-4096, 4096)
        memory.s32(part + 0xdc)[k] = math.random(-120, 120)
    end
end
return function(case, gpr, memory)
    if case > 60 then return end
    local thing, count = 0x801c7ac0 + math.random(0, 3) * 2584, math.random(-1, 9)
    gpr[4], memory.s16(thing + 0x996)[0] = thing, count
    memory.u32(0x80009010)[0] = math.random(0, 0x7fffffff)
    for i = 0, count - 1 do pose(memory, thing + 12 + i * 244) end
    return count < 1 and 'no parts' or 'some'
end
