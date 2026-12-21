math.randomseed(19)
return function(case, gpr)
    if case > 3000 then return end
    gpr[4], gpr[5] = math.random(0, 255), math.random(0, 255)
    if case > 2900 then gpr[4] = gpr[4] + 0xffffff00 end
    return case > 2900 and 'with high bits set' or gpr[4] * gpr[5] < 32512 and 'fits' or 'does not fit'
end
