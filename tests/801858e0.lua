math.randomseed(953)
-- Begins with a state of 80185a3c.
-- Everything it calls, and with how many arguments. Each is replaced by a jump to a few instructions that write down the arguments and which one it was, one behind the other, and return that number.
local CALLED = { { 0x80165f7c, 0 }, { 0x80172560, 0 }, { 0x8017e060, 3 }, { 0x8017e134, 1 }, { 0x80185a18, 0 }, { 0x8018e0e4, 0 }, { 0x80172fe0, 1 }, { 0x801789a0, 1 }, { 0x80178b14, 1 }, { 0x80186534, 0 }, { 0x80178c84, 1 }, { 0x801866ac, 1 }, { 0x8017ebd0, 0 }, { 0x80185c0c, 0 }, { 0x801864b8, 2 }, { 0x80178c24, 1 }, { 0x8018554c, 2 }, { 0x8017e0fc, 1 }, { 0x8018669c, 1 }, { 0x8011c82c, 2 }, { 0x801827b0, 0 }, { 0x8017e164, 1 }, { 0x8017ec40, 0 }, { 0x801866dc, 0 }, { 0x80172654, 0 } }
return function(case, gpr, memory)
    if case > 10 then return end
    memory.u32(0x80010000)[0] = 0
    for i, one in ipairs(CALLED) do
        local at = 0x80010800 + i * 64
        local code = { 0x3c088001, 0x8d090000, 0, 0x01095021 }
        for k = 0, one[2] - 1 do table.insert(code, 0xad440100 + k * 0x10004) end
        for _, word in ipairs { 0x24020000 + i, 0xad42010c, 0x25290010, 0x03e00008, 0xad090000 } do table.insert(code, word) end
        for k, word in ipairs(code) do memory.u32(at)[k - 1] = word end
        memory.u32(one[1])[0], memory.u32(one[1])[1] = 0x08000000 + at % 0x10000000 / 4, 0
    end
    memory.u32(0x80193e1c)[0], memory.u32(0x80193e14)[0], memory.u32(0x80193e18)[0] = math.random(0, 1), math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    gpr[4], gpr[5] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
