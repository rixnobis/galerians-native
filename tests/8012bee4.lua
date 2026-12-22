math.randomseed(311)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 60 then return end
    local reader, sequence = 0x80010000, 0x80010100
    gpr[4] = reader
    memory.u32(0x801aff58)[0] = sequence
    for i = 0, 15 do memory.u32(sequence)[i] = word() end
    for i = 0, 1023 do memory.u32(0x80011000)[i] = word() end
    memory.u32(reader)[0], memory.u32(reader)[1] = 0x80011000, math.random(0, 9) * 4 + 2
    local at = 0x80011000 + memory.u32(reader)[1]
    memory.u16(at)[0] = math.random(1, 64)
    memory.u32(sequence)[1] = 0x80010400
    memory.s16(sequence)[15] = math.random(0, 5)
    return 'any'
end
