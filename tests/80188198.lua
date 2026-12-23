math.randomseed(886)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 300 then return end
    local n, kinds = math.random(0, 14), math.random(1, 4)
    local entry, at = 0x80010000, 0x80010100
    local order = {}
    for i = 1, n + 1 do table.insert(order, i <= n and math.random(1, #order + 1) or #order + 1, at + i * 64) end
    memory.u32(entry)[0] = order[1] % 0x1000000 + math.random(0, 9) * 0x1000000
    for i, one in ipairs(order) do
        local isLast = i == #order
        memory.u32(one)[0] = (isLast and 0xffffff or order[i + 1] % 0x1000000) + (isLast and 0 or math.random(1, 12)) * 0x1000000
        memory.u16(one)[15], memory.u16(one)[7] = isLast and 99 or math.random(1, kinds), math.random(1, 3)
    end
    gpr[4] = entry
    return 'any'
end
