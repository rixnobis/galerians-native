-- Points on a small grid, so that edges through the point, repeated points and flat triangles are common, plus some
-- large enough for the products to wrap.
math.randomseed(1)
return function(case, gpr, memory)
    if case > 3000 then return end
    local range = case <= 2500 and 3 or 0x7ffffff
    local v = {}
    for i = 1, 4 do
        local point = memory.s32(0x80010000 + i * 8)
        gpr[3 + i] = 0x80010000 + i * 8
        point[0], point[1] = math.random(-range, range), math.random(-range, range)
        v[i] = { point[0], point[1] }
    end
    if range > 3 then return 'large' end
    local names = { 'a-b', 'b-c', 'c-a' }
    for i = 1, 3 do
        local a, b = v[1 + i], v[2 + i % 3]
        local ax, ay, bx, by = a[1] - v[1][1], a[2] - v[1][2], b[1] - v[1][1], b[2] - v[1][2]
        if ax * by - bx * ay == 0 then
            return names[i] .. (ax * bx + ay * by > 0 and ' beside the segment' or ' on the segment')
        end
    end
    return 'no edge through the point'
end
