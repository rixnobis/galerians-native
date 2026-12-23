math.randomseed(740)
-- The library's three functions for the pads aren't asked here. In their place are ones that give back a word each and write down what they were given.
local ANSWER, HEARD = 0x80010000, 0x80010100
local function stub(memory, address, n)
    -- lui $t0, 0x8001; sw $a0, heard; sw $a1, heard + 4; lw $v0, answer; jr $ra; nop. The first only has one argument.
    for i, word in ipairs { 0x3c088001, 0xad040100 + n * 16, n > 0 and 0xad050104 + n * 16 or 0, 0x8d020000 + n * 4, 0x03e00008, 0 } do memory.u32(address)[i - 1] = word end
end
return function(case, gpr, memory)
    if case > 100 then return end
    local pad = tonumber(gpr[5])
    stub(memory, 0x8018281c, 0)
    stub(memory, 0x80182b5c, 1)
    stub(memory, 0x80182bdc, 2)
    memory.u32(ANSWER)[0], memory.u32(ANSWER)[1] = ({ 0, 1, 2, 6, 6, 4 })[case % 6 + 1], math.random(0, 1)
    memory.u8(pad)[56] = math.random(0, 1)
    gpr[4] = math.random(0, 1)
    return 'state ' .. tonumber(memory.u32(ANSWER)[0])
end
