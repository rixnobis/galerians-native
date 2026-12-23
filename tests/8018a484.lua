math.randomseed(926)
-- Begins with a state of 8018c4d8.
-- The matrix, the far colour and how the depth counts are what is in the GTE in that state.
-- Two lists, squares and triangles, with anything in them, and the address of each. Returns the end.
local MODEL, OUT, TO = 0x80010000, 0x80010080, 0x80014000
local function model(memory)
    local at = 0x80010100
    for kind = 0, 1 do
        local count = math.random(0, 4)
        memory.u32(MODEL)[kind], memory.u32(at)[0] = at, count + 0x110000 - kind * 0x10000
        for i = 1, (kind == 0 and 28 or 22) * math.max(count, 1) do memory.u32(at)[i] = math.random(0, 0x7fffffff) end
        at = at + 4 + count * (kind == 0 and 112 or 88)
    end
    for i = 2, 7 do memory.u32(MODEL)[i] = math.random(0, 0x7fffffff) end
    return at
end
return function(case, gpr, memory)
    if case > 150 then return end
    model(memory)
    local far = case % 3 == 0 and 8000 or 1000
    for kind = 0, 1 do
        local list = tonumber(memory.u32(MODEL)[kind])
        for i = 0, memory.u16(list)[0] - 1 do
            local corner = memory.s16(list + 4 + i * (kind == 0 and 112 or 88) + (kind == 0 and 80 or 64))
            for k = 0, 2 do corner[k] = math.random(-far, far) end
        end
    end
    gpr[4], gpr[5] = MODEL, math.random(0, 0x7fffffff)
    return 'any'
end
