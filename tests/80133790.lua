-- Packs random data: a table of up to 40 pairs, each made of plain codes and earlier pairs, and a few codes of each kind.
math.randomseed(37)
local function block(bytes)
    local pair, size, plain, coded = {}, {}, {}, {}
    local order = {}
    for i = 0, 255 do order[i + 1] = i end
    for i = 256, 2, -1 do
        local j = math.random(1, i)
        order[i], order[j] = order[j], order[i]
    end
    local pairsWanted = math.random(0, 40)
    for i = 1, 256 do
        if i > pairsWanted then table.insert(plain, order[i]) end
    end
    for i = 1, pairsWanted do
        local function half()
            if #coded > 0 and math.random(0, 1) == 0 then return coded[math.random(1, #coded)] end
            return plain[math.random(1, #plain)]
        end
        local a, b = half(), half()
        if (size[a] or 1) + (size[b] or 1) <= 16 then
            pair[order[i]], size[order[i]] = { a, b }, (size[a] or 1) + (size[b] or 1)
            table.insert(coded, order[i])
        else
            table.insert(plain, order[i])
        end
    end
    local function entry(code)
        if pair[code] then
            table.insert(bytes, pair[code][1])
            table.insert(bytes, pair[code][2])
        else
            table.insert(bytes, code)
        end
    end
    local code = 0
    while code < 256 do
        local run = 0
        while code + run < 256 and run < 128 and (not pair[code]) == (not pair[code + run]) do run = run + 1 end
        if pair[code] then
            table.insert(bytes, run - 1)
            for i = 0, run - 1 do entry(code + i) end
            code = code + run
        else
            table.insert(bytes, run + 127)
            code = code + run
            if code < 256 then
                entry(code)
                code = code + 1
            end
        end
    end
    local count = math.random(0, 60)
    table.insert(bytes, 0)
    table.insert(bytes, count)
    for _ = 1, count do
        table.insert(bytes, (#coded > 0 and math.random(0, 1) == 0) and coded[math.random(1, #coded)] or math.random(0, 255))
    end
end
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4], gpr[5] = 0x80010001, 0x80012003
    local bytes = {}
    local blocks = math.random(0, 3)
    for _ = 1, blocks do block(bytes) end
    local p = memory.u8(0x80010001)
    p[0], p[1], p[2], p[3] = #bytes % 256, math.floor(#bytes / 256), 0, 0
    for i, byte in ipairs(bytes) do p[3 + i] = byte end
    return blocks .. ' blocks'
end
