math.randomseed(401)
return function(case, gpr, memory)
    if case > 60 then return end
    local data, at = memory.u16(0x80011000), 2
    gpr[4], gpr[5] = 0x80011000, math.random(0, 0x7fffffff)
    local function put(value) data[at], at = value, at + 1 end
    data[0], data[1] = math.random(0, 0xffff), math.random(0, 0xffff)
    put(5)
    local steps = math.random(0, 5)
    put(steps)
    for _ = 1, steps * 11 do put(math.random(0, 0xffff)) end
    put(14)
    local places = math.random(0, 9)
    put(places)
    for _ = 1, places * 2 do put(math.random(0, 0xffff)) end
    put(2)
    return 'steps and places'
end
