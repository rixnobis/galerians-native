math.randomseed(472)
local PIECES = { 'word', 'a', 'Well, then', ' ', ' ', '$R', '$L', '$W', '$W', '$Y', '$P(3)', '$x' }
local LAYOUT, seed = 0x801afec0, 0
local top
return function(case, gpr, memory)
    if case > 80 then return end
    seed = case
    gpr[4], gpr[5] = 0x801af308, 0x80010000
    local list, text = 0x80010100, 0x80011000
    local function put(at, tries)
        local length = 0
        for _ = 1, tries do
            local piece = PIECES[math.random(1, #PIECES)]
            for i = 1, #piece do
                memory.u8(at)[length] = piece:byte(i)
                length = length + 1
            end
        end
        memory.u8(at)[length] = 0
    end
    memory.u32(0x80191448)[0], memory.u32(0x8019144c)[0] = list, text
    memory.u16(list)[0], memory.u16(list)[1] = case % 5 == 0 and 0x8440 or 0x8441, 3
    for i = 0, 2 do memory.u32(list)[1 + i] = i * 0x100 end
    for i = 0, 4 do put(text + i * 0x100, math.random(0, 12)) end
    memory.u32(0x80191460)[0], memory.u32(0x80191464)[0] = text + 0x300, text + 0x400
    memory.u32(0x80010000)[0] = math.random(0, 4)
    if case % 2 == 0 then memory.u32(LAYOUT)[10] = 0 end
    return case % 5 == 0 and 'no list' or 'a list'
end, function(frame, memory)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    math.randomseed(seed * 1000 + frame)
    memory.u16(0x801ac8dc)[0] = math.random(0, 2) == 0 and math.random(0, 0xffff) or 0
    -- The time that is waited for is somebody else's to end.
    if frame % 6 == 0 and bit.band(memory.u16(LAYOUT)[12], 0x1e) == 10 then memory.u16(LAYOUT)[12] = bit.band(memory.u16(LAYOUT)[12], 0xfff5) end
end
