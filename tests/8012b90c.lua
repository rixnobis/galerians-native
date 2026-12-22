math.randomseed(307)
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
    local count = math.random(0, 3)
    memory.u16(at)[0] = count
    memory.u32(sequence)[8] = 0x80010200
    for i = 0, 15 do memory.u16(0x80010200)[i] = math.random(0, 400) end
    at = at + 2
    for i = 1, count do
        local width, height = math.random(1, 8) * 2, math.random(1, 8)
        memory.u16(at)[0], memory.u16(at)[1] = width, height
        at = at + 4 + width * height * 2
    end
    return 'any'
end
