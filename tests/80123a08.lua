math.randomseed(293)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 179 do memory.u32(0x801adc98)[i] = word() end
    return 'any'
end
