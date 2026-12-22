math.randomseed(402)
local LOADING = 0x801acbb8
local seed = 0
-- The file, which isn't there before it is read. What there is of a picture in the format TIM: colours at any place, and the rectangle of the pixels.
local function picture(memory, colourKind)
    local at = tonumber(memory.u32(0x80191318)[0])
    local file, width, height = memory.u32(at), math.random(1, 12), math.random(1, 24)
    file[0], file[1] = 0x10, colourKind + 8
    local count = colourKind == 0 and 16 or 256
    file[2] = 12 + count * 2
    memory.u16(at + 12)[0], memory.u16(at + 12)[1] = math.random(0, 40) * 16, math.random(0, 511)
    memory.u16(at + 16)[0], memory.u16(at + 16)[1] = count, 1
    for i = 0, count - 1 do memory.u16(at + 20)[i] = math.random(0, 0xffff) end
    at = at + 20 + count * 2
    memory.u32(at)[0] = 12 + width * height * 2
    memory.u16(at + 4)[0], memory.u16(at + 4)[1] = math.random(0, 900), math.random(0, 480)
    memory.u16(at + 8)[0], memory.u16(at + 8)[1] = width, height
end

return function(case, gpr, memory)
    if case > 80 then return end
    memory.u32(LOADING)[0] = 0
    seed = case
    local scene = tonumber(gpr[4])
    for i = 0, 7 do memory.u32(scene + 0x698)[i] = math.random(0, 1) * 0x40000 end
    memory.u32(scene + 0xae8)[0] = math.random(0, 1) * 0x1000000
    local room = math.random(0, 9)
    memory.u16(0x801912dc)[0] = room
    memory.u32(scene + 8)[0] = math.random(0, 0xffff)
    return 'room ' .. room
end, function(frame, memory)
    if frame ~= 7 then return end
    math.randomseed(seed)
    picture(memory, 1)
    memory.u32(LOADING)[0] = 0
end
