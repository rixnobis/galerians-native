math.randomseed(390)
return function(case, gpr, memory)
    if case > 40 then return end
    local model = tonumber(gpr[4])
    memory.u16(model + 0x6c)[0] = case % 8 + math.random(0, 100) * 8
    memory.u16(model + 0x64)[0], memory.u16(model + 0x68)[0] = math.random(0, 0xffff), math.random(0, 0xffff)
    memory.s16(model + 0x1398)[0] = ({ 0, 1, 2, 5, 16 })[math.random(1, 5)]
    return 'any page and palette'
end
