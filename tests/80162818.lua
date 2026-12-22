math.randomseed(45)
local pairs_ = { { 2, 17 }, { 3, 7 }, { 4, 2 } }
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[0] = math.random(0, 3)
    for i = 0, 23 do memory.u32(0x80010698)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    for i = 0, 13 do memory.u16(0x801939a4)[i] = math.random(0, 0xffff) end
    for i = 0, 7 do memory.u16(0x801cb5b8)[i] = math.random(0, 0xffff) end
    local place, which = math.random(-1, 6), math.random(0, 63)
    if case <= 600 then
        place, which = pairs_[math.random(1, 3)][1], pairs_[math.random(1, 3)][2]
    end
    memory.s16(0x80010004)[0] = place
    gpr[5] = which
    for _, pair in ipairs(pairs_) do
        if place == pair[1] and which == pair[2] then return string.format('%d and %d', place, which) end
    end
    return 'no row'
end
