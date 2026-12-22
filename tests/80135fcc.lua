math.randomseed(170)
return function(case, _, memory)
    if case > 600 then return end
    local far = case % 2 == 0 and 300 or 4
    for i = 0, 2 do
        local window = memory.s16(0x801c1468 + i * 16)
        for axis = 0, 1 do
            window[2 + axis * 3] = math.random(-100, 100)
            window[3 + axis * 3] = window[2 + axis * 3] + math.random(-far, far)
            window[4 + axis * 3] = math.random(-1, 5)
        end
    end
    return far == 4 and 'near' or 'far'
end
