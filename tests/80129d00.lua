math.randomseed(205)
local TEXTS = { '(12)and more', '(1)', '()', '(', '(12', 'plain', '', ')', '(a(b)c)', '((', '12)' }
return function(case, gpr, memory)
    if case > 400 then return end
    local text = 0x80010000 + math.random(0, 3)
    for i = 0, 63 do memory.u8(0x80010000)[i], memory.u8(0x80010100)[i] = math.random(1, 255), math.random(1, 255) end
    local which = TEXTS[math.random(1, #TEXTS)]
    for i = 1, #which do memory.u8(text)[i - 1] = which:byte(i) end
    memory.u8(text)[#which] = 0
    gpr[4], gpr[5] = text, math.random(0, 3) == 0 and 0 or 0x80010100 + math.random(0, 3)
    return which
end
