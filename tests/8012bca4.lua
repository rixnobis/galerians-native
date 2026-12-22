math.randomseed(324)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 100 then return end
    local reader, sequence = 0x80010000, 0x80010100
    gpr[4] = reader
    memory.u32(0x801aff58)[0] = sequence
    for i = 0, 15 do memory.u32(sequence)[i] = word() end
    for i = 0, 1023 do memory.u32(0x80010200)[i] = word() end
    memory.u32(reader)[0], memory.u32(reader)[1] = 0x80011000, math.random(0, 9)
    memory.u32(sequence)[0], memory.u32(sequence)[2] = 0x80010200, 0x80010a00
    local count, at = math.random(0, 6), memory.u8(0x80011000 + memory.u32(reader)[1])
    at[0], at[1] = count, 0
    for i = 0, count - 1 do
        -- A mode there is, and a number of 16 rectangles.
        at[2 + i * 20 + 12], at[2 + i * 20 + 13] = math.random(0, 3), math.random(0, 15)
    end
    return 'any'
end
