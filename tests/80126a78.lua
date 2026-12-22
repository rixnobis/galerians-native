math.randomseed(426)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local LISTS = 0x80191be0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local room, place, list = math.random(0, 9), math.random(0, 63), 0x80010000
    memory.s16(tonumber(gpr[4]) + 4)[0] = room
    memory.u16(0x801912de)[0] = place
    memory.u32(LISTS)[room] = list
    for i = 0, 63 do memory.u32(list)[i * 2], memory.u32(list)[i * 2 + 1] = math.random(0, 12), 0x80100000 + math.random(0, 0xffff) * 4 end
    for i = 0, 15 do memory.u32(tonumber(gpr[4]) + 0x820)[i] = math.random(0, 0x7fffffff) end
    return place < 32 and 'one of the first 32 places' or 'one of the others'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end, { withoutArguments = 0x80126250 }
