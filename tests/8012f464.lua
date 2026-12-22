math.randomseed(502)
local OPEN = 0x801cdce8
return function(case, gpr, memory)
    if case > 20 then return end
    -- The one it closes is open, and so is the one before.
    memory.u8(OPEN)[14], memory.u8(OPEN)[15] = 1, 1
    for i = 14, 15 do memory.u32(0x801cdd48)[i] = 0x1010 + math.random(0, 0x1000) * 16 end
    return 'open'
end
