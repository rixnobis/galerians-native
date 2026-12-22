-- Begins with a state of 801471f4.
math.randomseed(652)
return function(case, gpr, memory)
    if case > 100 then return end
    -- Four sequences that aren't being played, for the library to find, for four of the banks.
    for i = 0, 3 do memory.u32(0x801ccbf8)[i] = 0x80010000 + i * 0x200 end
    for i = 0, 511 do memory.u32(0x80010000)[i] = 0 end
    for i = 0, 3 do memory.u32(0x80010000 + i * 0x200)[22] = math.random(1, 0x7fffffff) end
    memory.u32(0x801ccbf0)[0] = 15
    local open = math.random(0, 4)
    for i = 0, 14 do
        local bank = 0x801bfa30 + i * 28
        memory.s16(bank)[1] = math.random(0, 2) == 0 and i or -1
        memory.u32(bank + 0xc)[0], memory.u32(bank + 0x18)[0] = math.random(0, 100000), math.random(0, 100000)
        memory.s16(bank)[10] = i >= 4 and i < 4 + open and i - 4 or -1
    end
    memory.s16(0x80191e8a)[0] = math.random(0, 9)
    return memory.s16(0x80191e8a)[0] > 4 and 'more than four' or 'not more'
end
