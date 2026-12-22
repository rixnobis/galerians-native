-- Begins with a state of 801471f4.
math.randomseed(662)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local BUSY, MODULE = 0x801912c0, 0x80066a74
-- As they are for the captured states, where the answer is yes.
local textOver, answer, saves = 10, 1, 5
return function(case, gpr, memory)
    if case > 40 then return end
    local scene, picture = 0x801af308, case % 2 == 0 and 0x80010000 or 0
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.s16(BUSY)[0], memory.u32(0x801e2288)[0] = -1, bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    if case % 10 == 9 then memory.s16(BUSY)[0] = 1 end
    -- A small picture with 256 colours.
    local words, halves = memory.u32(0x80010000), memory.u16(0x80010000)
    for i = 0, 400 do words[i] = math.random(0, 0x7fffffff) end
    words[0], words[1], words[2] = 16, 9, 12 + 512
    halves[6], halves[7], halves[8], halves[9] = 0, 480, 256, 1
    words[133] = 12 + 16 * 16 * 2
    halves[268], halves[269], halves[270], halves[271] = 640, 0, 16, 16
    gpr[4], gpr[5], gpr[6], gpr[7] = scene, math.random(0, 3) + math.random(0, 9) * 0x10000, math.random(0, 200), math.random(0, 1) + math.random(0, 9) * 0x10000
    memory.u32(tonumber(gpr[29]) + 16)[0] = picture
    memory.u32(scene + 0x3c)[0] = bit.bor(memory.u32(scene + 0x3c)[0], 4)
    textOver, answer, saves = math.random(6, 20), case % 4 < 3 and 1 or math.random(-1, 2) * 2, math.random(3, 9)
    if case % 10 == 9 then return 'not now' end
    return (answer == 1 and 'yes' or 'no') .. (picture > 0 and ', with a picture' or '')
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == textOver then
        memory.s16(0x801afeda)[0] = answer
        memory.u32(0x801af308 + 0x3c)[0] = bit.band(memory.u32(0x801af308 + 0x3c)[0], bit.bnot(4))
    end
    -- What the module says while its own tasks are at it, which don't run here: 1 is still to save.
    if memory.s16(BUSY)[0] == 1 and memory.u16(MODULE)[0] == 1 and frame % saves == 0 then memory.u16(MODULE)[0] = 0 end
end, { drive = true, starts = { [0x80060514] = 15 } }
