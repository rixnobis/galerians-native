math.randomseed(255)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 2 do memory.s32(gpr[5] + 0x9d8)[i] = math.random(1, 5000) end
    -- isAllowed, which looks at the scene.
    memory.u32(gpr[5] + 0xa14)[0] = 0x80126200
    return 'any'
end
