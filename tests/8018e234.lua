math.randomseed(803)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[5], gpr[6] = 0x80010000, 0x80014000
    gpr[7] = ({ 100, 2048, 2049, 4096, 7000 })[case % 5 + 1] - math.random(0, 1)
    memory.u32(tonumber(gpr[4]))[26] = math.random(0, 9)
    return 'size ' .. gpr[7]
end, nil, { drive = true }
