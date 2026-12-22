math.randomseed(521)
return function(case, gpr, memory)
    if case > 200 then return end
    local scene, now = tonumber(gpr[4]), math.random(-1, 6)
    local part = math.random(0, 1) == 0 and now or math.random(-1, 6)
    memory.s32(scene)[0], gpr[5] = now, part % 0x10000 + math.random(0, 1) * 0x10000
    memory.u32(scene + 0xae8)[0] = math.random(0, 0x7fffffff)
    return part == now and 'the same' or 'another'
end
