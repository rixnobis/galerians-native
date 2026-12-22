-- Begins with a state of 801471f4.
math.randomseed(562)
return function(case, gpr, memory)
    if case > 200 then return end
    for i = 0, 17 do memory.s16(0x801ae184)[i * 2], memory.s16(0x801ae184)[i * 2 + 1] = math.random(0, 9) == 0 and 320 or math.random(-10, 700), math.random(0, 240) end
    local pan = 0x80010000
    memory.u8(pan)[0] = ({ 120, 121 })[math.random(1, 2)]
    for _, i in ipairs { 1, 2, 12, 13 } do memory.s16(pan)[i] = math.random(-200, 200) end
    gpr[4] = pan
    return 'along ' .. string.char(memory.u8(pan)[0])
end
