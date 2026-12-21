-- Counts the calls to every function during the controlled stretches of a play script, with the
-- profiler. Needs -interpreter. Writes <address> <calls> <instructions> lines to $GAL_OUT/calls.txt.
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path
local play = require 'play'

table.insert(play.onControl, function(on)
    if on then PCSX.Profiler.start() else PCSX.Profiler.stop() end
end)
play.onQuit = {
    function()
        local f = assert(io.open(os.getenv('GAL_OUT') .. '/calls.txt', 'w'))
        for _, item in ipairs(PCSX.Profiler.functions()) do
            f:write(string.format('%08x %d %d\n', tonumber(item.address), item.self.calls, item.self.instructions))
        end
        f:close()
    end,
}
