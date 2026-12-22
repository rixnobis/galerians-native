math.randomseed(235)
local PIECES = { 'word', 'a', 'Well, then', ' ', '\t', '  ', '$R', '$r', '$L', '$l', '$W', '$w', '$Y', '$y', '$P(3)', '$p(12)', '$C(2)', '$c(0)', '$$', '$x', '$?', '$ ', '$C5', '$P()' }
return function(case, gpr, memory)
    if case > 1500 then return end
    local text, length, layout = 0x80010000, 0, 0x801afec0
    for _ = 1, math.random(0, 40) do
        local piece = PIECES[math.random(1, #PIECES)]
        for i = 1, #piece do
            memory.u8(text)[length] = piece:byte(i)
            length = length + 1
        end
    end
    memory.u8(text)[length] = 0
    memory.u32(layout + 0x0c)[0], memory.u32(layout + 0x28)[0] = text, 0x80011000
    for i = 0, 1023 do memory.u16(0x80011000)[i] = 0x5555 end
    return 'any'
end
