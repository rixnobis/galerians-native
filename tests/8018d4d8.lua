math.randomseed(898)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x80010000
    for i = 5, 7 do gpr[i] = math.random(-0x8000, 0x7fff) end
    memory.s32(tonumber(gpr[29]))[4] = ({ 240, 256, 257, 288, 289, 480, -5 })[case % 7 + 1]
    -- GetVideoMode: jr $ra; addiu $v0, $zero, n
    memory.u32(0x80172ff4)[0], memory.u32(0x80172ff4)[1] = 0x03e00008, 0x24020000 + math.random(0, 1)
    return 'any'
end
