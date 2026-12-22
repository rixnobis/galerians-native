-- Begins with a state of 801471f4.
math.randomseed(626)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4] = math.random(-60, 100) % 0x100000000
    return gpr[4] > 1000 and 'negative' or 'positive'
end
