math.randomseed(444)
-- A list whose first word isn't 1 opens and never plays.
local LIST = 0x80010000
local clocks = { 0x80009010, 0x80194ae0, 0x801acb24, 0x801e2284, 0x801e22d8, 0x801e22dc }
-- What the library has for the drive waits in a queue of 16 with up to eight commands each, and it keeps the parameter of one as a word, although it can be a single byte from its stack. The other three are whatever was there. What the drive is told is compared anyway.
for i = 0, 15 do for k = 0, 7 do table.insert(clocks, 0x801eb6e8 + i * 112 + 20 + k * 12) end end
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x801acbb8)[0] = 0
    memory.u32(0x80193df8)[0], memory.u32(0x80193e08)[0] = math.random(0, 5) > 0 and 1 or 0, math.random(0, 5) == 0 and 1 or 0
    memory.u32(0x801939e4)[0] = math.random(0, 5) > 0 and LIST or 0
    memory.u32(LIST)[0] = 0
    gpr[5] = math.random(0, 20)
    if math.random(0, 1) == 0 then memory.u32(0x801939e8)[0] = 0 end
    local runs = memory.u32(0x80193df8)[0] == 1 and memory.u32(0x80193e08)[0] == 0 and memory.u32(0x801939e4)[0] > 0
    return runs and 'never plays' or 'not now'
end, nil, {
    -- finishFrame reads clocks, and the port waits for it at other times than the original.
    timed = clocks,
}
