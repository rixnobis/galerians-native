math.randomseed(180)
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[5] = math.random(0, 12)
    return 'a file'
end, nil, { drive = true }
