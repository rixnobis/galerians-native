math.randomseed(774)
-- The captured part with its corners moved.
local SIZES, CORNERS = { 112, 88, 136, 104 }, { 4, 3, 4, 3 }
return function(case, gpr, memory)
    if case > 150 then return end
    local far = ({ 0, 20, 200, 2000 })[case % 4 + 1]
    for k = 0, 3 do
        local record = memory.u32(tonumber(gpr[4]) + k * 24)
        local count = tonumber(record[1])
        for i = 0, count - 1 do
            local corner = memory.s16(tonumber(record[3]) + i * SIZES[k + 1])
            for n = 0, CORNERS[k + 1] - 1 do for c = 0, 2 do corner[n * 4 + c] = corner[n * 4 + c] + math.random(-far, far) end end
            if math.random(0, 1) == 0 then for c = 0, 2 do corner[c], corner[4 + c] = corner[4 + c], corner[c] end end
            -- And one without an area: the same corner twice.
            if math.random(0, 9) == 0 then for c = 0, 2 do corner[4 + c] = corner[c] end end
        end
        if math.random(0, 9) == 0 then record[1] = 0 end
    end
    return 'moved by ' .. far
end, nil, { kept = { 7, 40 } }
