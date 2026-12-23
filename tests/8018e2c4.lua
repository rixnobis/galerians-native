math.randomseed(829)
local NAMES = { 'BGTIM_A.CDB', 'DISPLAY.CDB', 'GE.CDB', 'ITEMTIM.CDB', 'MENU.CDB', 'MODEL.CDB', 'SOUND.CDB' }
-- What asks for more than there is stops the game (stopWithError). So the heap has one free block here, between two that are in use, and everything fits.
local function heap(memory)
    local RING, first, free, last = 0x801e2260, 0x80012000, 0x80012010, 0x8001e000
    memory.u32(first)[0], memory.u32(first)[1] = 0xff000000 + first % 0x1000000, free
    memory.u32(free)[0], memory.u32(free)[1], memory.u32(free)[2], memory.u32(free)[3] = first % 0x1000000, last, RING, RING
    memory.u32(last)[0], memory.u32(last)[1] = 0xff000000 + free % 0x1000000, 0
    memory.u32(RING)[2], memory.u32(RING)[3] = free, free
end
return function(case, gpr, memory)
    if case > 14 then return end
    heap(memory)
    local name = NAMES[case % #NAMES + 1]
    for i = 1, #name + 1 do memory.u8(0x80010000)[i - 1] = name:byte(i) or 0 end
    gpr[4], gpr[5] = 0x80010100, 0x80010000
    memory.u32(0x801acb68)[0], memory.u32(0x801eb6c8)[0], memory.u32(0x801acb9c)[0] = 0, case % 2, 0
    return name
end, nil, { drive = true }
