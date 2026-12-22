math.randomseed(520)
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 0, 9 do memory.u32(0x80190e94)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
