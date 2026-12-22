-- Begins with a state of 801321dc.
math.randomseed(591)
-- Shapes of all four kinds, with nothing in them but what is looked at.
local SHAPES, MATRIX, BUFFER = 0x80010000, 0x80011000, 0x801e258c
local KINDS = { { 112, 40, 0 }, { 88, 32, 0 }, { 136, 52, 4, 104 }, { 104, 40, 3, 80 } }
local function point(memory, at, wide)
    for k = 0, 2 do memory.s16(at)[k] = math.random(-wide, wide) end
end
return function(case, gpr, memory)
    if case > 300 then return end
    local wide = ({ 60, 200, 2000 })[case % 3 + 1]
    memory.u32(BUFFER)[0] = math.random(0, 1)
    for k = 0, 8 do memory.s16(MATRIX)[k] = math.random(-4096, 4096) end
    memory.s32(MATRIX + 20)[0], memory.s32(MATRIX + 20)[1], memory.s32(MATRIX + 20)[2] = math.random(-wide, wide), math.random(-wide, wide), math.random(200, 2000)
    for i, kind in ipairs(KINDS) do
        local count, lot, list = math.random(0, 5), 0x80020000 + i * 0x2000, 0x80030000 + i * 0x1000
        for k = 0, 200 do memory.u32(lot)[k] = math.random(0, 0x7fffffff) end
        memory.u32(SHAPES)[i - 1], memory.u32(SHAPES)[i + 3] = lot, list
        memory.u32(lot)[0] = count + 0x110000
        local record = list + 4
        for n = 0, count - 1 do
            local shape = lot + 4 + n * kind[1]
            for corner = 0, math.max(kind[3], 1) - 1 do
                point(memory, record, wide)
                if kind[4] then point(memory, shape + kind[4] + corner * 8, wide) end
                for set = 0, 1 do memory.u32(record + 8)[set] = shape + set * kind[2] + 4 + corner * 12 end
                record = record + 16
            end
        end
    end
    gpr[4], gpr[5] = SHAPES, MATRIX
    return 'within ' .. wide
end
