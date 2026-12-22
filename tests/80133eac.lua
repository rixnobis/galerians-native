math.randomseed(182)
return function(case, gpr, memory)
    if case > 10 then return end
    gpr[4] = math.random(1, 2000)
    memory.u32(0x801929d0)[0], memory.u32(0x801929d4)[0] = math.random(2, 40) * 8, math.random(1, 30) * 8
    return 'any size'
end, nil, { drive = { takes = function(_, count) return count % 3 == 0 end } }
