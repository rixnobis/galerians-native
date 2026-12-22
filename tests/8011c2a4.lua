math.randomseed(378)
-- What says that files can't be read now, and the one that is zero when the file is there.
local BUSY, LOADING = 0x801acb68, 0x801acbb8
return function(case, gpr, memory)
    if case > 80 then return end
    memory.u32(LOADING)[0] = 0
    memory.u32(BUSY)[0] = math.random(0, 1)
    gpr[5] = math.random(0, 9)
    local taken = math.random(0, 3) == 0
    if taken then memory.u32(0x801e2288)[0] = bit.bor(memory.u32(0x801e2288)[0], 16) end
    return (memory.u32(BUSY)[0] == 1 and 'has to wait' or 'at once') .. (taken and ', and is refused' or '')
end, function(frame, memory)
    if frame == 3 then memory.u32(BUSY)[0] = 0 end
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
