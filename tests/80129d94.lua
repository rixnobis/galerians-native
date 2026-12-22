math.randomseed(206)
local TEXTS = { '0', '7', '12', '-3', ' 45', '0x1f', '99999', 'abc', '', '3a', '+8', '--1' }
return function(case, gpr, memory)
    if case > #TEXTS * 3 then return end
    local text = TEXTS[case % #TEXTS + 1]
    gpr[4] = 0x80010000 + math.floor(case / #TEXTS)
    for i = 1, #text do memory.u8(gpr[4])[i - 1] = text:byte(i) end
    memory.u8(gpr[4])[#text] = 0
    return 'text'
end
