math.randomseed(396)
local LOADING, SLOTS = 0x801acbb8, 0x80190e94
return function(case, gpr, memory)
    if case > 80 then return end
    memory.u32(LOADING)[0] = 0
    local slot, number = math.random(0, 3), math.random(0, 12)
    local same = math.random(0, 1) == 0
    memory.s32(SLOTS + slot * 8)[0] = same and number or number + 1
    gpr[4], gpr[5] = slot + math.random(0, 3) * 0x10000, number + math.random(0, 3) * 0x10000
    return 'slot ' .. slot .. (same and ', the same file' or ', another file')
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
