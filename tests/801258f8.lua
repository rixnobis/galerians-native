math.randomseed(286)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, _, memory)
    if case > 200 then return end
    memory.s16(0x801912c0)[0] = math.random(-2, 0)
    memory.u32(0x801e2288)[0] = word()
    return 'any'
end
