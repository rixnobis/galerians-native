math.randomseed(715)
-- A part with its four lists, of a few shapes each, and the four of what they are made from.
local PART, SIZES = 0x80010000, { 112, 88, 136, 104 }
local function part(memory)
    for i = 0, 1500 do memory.u32(PART)[i] = math.random(0, 0x7fffffff) end
    for k = 0, 3 do
        local list = PART + 0x100 + k * 0x400
        memory.u32(PART)[k], memory.u32(PART)[k + 4] = list, PART + 0x1100 + k * 0x40
        memory.u16(list)[0] = math.random(0, 5)
        memory.u32(PART + 0x1100 + k * 0x40)[3] = PART + 0x1300 + math.random(0, 20) * 4
    end
end
return function(case, gpr, memory)
    if case > 60 then return end
    part(memory)
    gpr[4] = PART
    return 'any'
end
