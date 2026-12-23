-- Begins with a state of 8018cac8, whose inputs these are, too.
math.randomseed(935)
-- The captured list with its corners moved, and the other arguments any way they can be.
return function(case, gpr, memory)
    if case > 200 then return end
    local list, stack = tonumber(gpr[4]), tonumber(gpr[29])
    local count, far = memory.u16(list)[0], ({ 0, 30, 300, 3000 })[case % 4 + 1]
    for i = 0, count - 1 do
        local corner = memory.s16(list + 4 + i * 136 + 104)
        for k = 0, 3 do for c = 0, 2 do corner[k * 4 + c] = corner[k * 4 + c] + math.random(-far, far) end end
        -- Now and then the other way around, so that another side is seen.
        if math.random(0, 1) == 0 then for c = 0, 2 do corner[c], corner[4 + c] = corner[4 + c], corner[c] end end
    end
    if case % 25 == 0 then memory.u16(list)[0] = 0 end
    gpr[6], gpr[7] = math.random(0, 4) == 0 and 1 or gpr[6], math.random(0, 1)
    memory.u32(stack)[4], memory.u32(stack)[7] = math.random(0, 1), math.random(0, 1)
    memory.u32(stack)[5], memory.u32(stack)[6] = math.random(50, 320), math.random(50, 240)
    return 'moved by ' .. far
end
