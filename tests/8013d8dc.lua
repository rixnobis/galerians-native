math.randomseed(12)
return function(case, gpr, memory)
    if case > 3000 then return end
    gpr[4] = 0x80010000
    local room, current = math.random(-1, 2), math.random(0, 2)
    if case % 3 > 0 then room = current end
    local kind = math.random(0, 9) > 0 and math.random(0, 5) or -1
    memory.s16(0x801c175c)[0] = room
    memory.u8(0x801af319)[0] = current
    memory.u32(0x801c1758)[0] = 0x80010400
    memory.s16(0x80010004)[0] = kind
    local x, z, w, d = math.random(-20, 20), math.random(-20, 20), math.random(-2, 12), math.random(-2, 12)
    local r = memory.s16(0x80010400)
    r[0], r[1], r[2], r[3] = x, z, w, d
    memory.s32(0x80010218)[0] = x + math.random(-1, 13)
    memory.s32(0x80010220)[0] = z + math.random(-1, 13)
    return (room ~= current or kind == -1) and 'elsewhere' or 'around the rectangle'
end
