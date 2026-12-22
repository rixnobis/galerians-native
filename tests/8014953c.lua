math.randomseed(226)
return function(case, gpr, memory)
    if case > 400 then return end
    for _, at in ipairs { 0x801eb574, 0x801eb560 } do
        local matrix = memory.u32(at)[0]
        for i = 0, 8 do memory.s16(matrix)[i] = math.random(-4096, 4096) end
        for i = 5, 7 do memory.s32(matrix)[i] = math.random(-9000, 9000) end
    end
    return 'any'
end
