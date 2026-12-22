math.randomseed(290)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr)
    if case > 100 then return end
    gpr[4], gpr[5] = math.random(0, 3), word()
    return 'any'
end
