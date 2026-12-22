math.randomseed(99)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[5] = math.random(0, 5) + math.random(0, 0xffff) * 0x10000
    gpr[6] = math.random(-600, 600) % 0x10000 + math.random(0, 0xffff) * 0x10000
    return 'random'
end
