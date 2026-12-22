math.randomseed(501)
-- Which banks the library has open, a byte for each.
local OPEN = 0x801cdce8
return function(case, gpr, memory)
    if case > 40 then return end
    local head, number, isBad = tonumber(gpr[4]), math.random(0, 15), case % 2 == 0
    gpr[6] = number
    for i = 0, 15 do memory.u8(OPEN)[i] = math.random(0, 1) end
    memory.u8(OPEN)[number] = isBad and 1 or 0
    if isBad then memory.u32(head)[0] = math.random(0, 0x7fffffff) end
    return isBad and 'not a bank' or 'a bank'
end
