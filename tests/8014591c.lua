math.randomseed(277)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 100 then return end
    local actor = 0x801c1778 + case % 4 * 6336
    gpr[4] = actor
    memory.s16(actor)[0] = case % 4
    for i = 0, 2 do memory.u32(actor + 0x218)[i], memory.u32(actor + 0x17c8)[i] = word(), word() end
    memory.u16(actor + 0x1814)[0] = math.random(0, 65535)
    return 'any'
end
