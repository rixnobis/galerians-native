math.randomseed(303)
return function(case, gpr, memory)
    if case > 200 then return end
    local thing = tonumber(gpr[5])
    local function any(range) return math.random(-range, range) end
    memory.u32(thing + 0xa10)[0] = case % 3 == 0 and 0 or 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = math.random(0, 1), 0x80010010
    for i = 0, 3 do memory.s32(0x80010010)[i] = any(500) end
    for i = 0, 2 do
        memory.s32(thing + 0x9cc)[i], memory.s32(thing + 0x9d8)[i], memory.s32(thing + 0x9e4)[i] = any(4000000), any(40000), any(40000)
    end
    memory.u16(thing + 0xa0a)[0] = math.random(0, 3) == 0 and 0x8000 or 0
    memory.s16(thing + 0x9a0)[0] = math.random(0, 3) == 0 and 99 or math.random(1, 100)
    memory.s16(thing + 0x99e)[0] = math.random(0, 3) == 0 and 3 or 0
    return case % 3 == 0 and 'no shape' or 'a shape'
end
