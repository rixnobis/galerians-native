-- Drives the pad from a script, one step per vertical blank, and takes orders from a file while
-- exploring. A play script is lines of "<frame> <verb> <argument>", frames counted from power-on:
--   press|release|tap <button>   shot|state|load|ram <file>   control <on|off>   swap <disc>   quit
-- "control on" and "control off" bracket the stretches where the player has control, which is what
-- the function counts are taken over.
local M = { frame = 0, control = false, onFrame = {}, onControl = {} }

local buttons = {
    select = 0, l3 = 1, r3 = 2, start = 3, up = 4, right = 5, down = 6, left = 7,
    l2 = 8, r2 = 9, l1 = 10, r1 = 11, triangle = 12, circle = 13, cross = 14, square = 15,
}

local out = os.getenv('GAL_OUT') or '.'
-- While exploring: a directory where a file named "orders" is read as more script, frames counted from
-- now. It is polled eight times a second, so it wants to be in memory.
local live = os.getenv('GAL_LIVE')
local queue = {}

local function add(frame, verb, argument)
    if verb == 'tap' then
        add(frame, 'press', argument)
        add(frame + 8, 'release', argument)
        return
    end
    queue[frame] = queue[frame] or {}
    table.insert(queue[frame], { verb, argument })
end

local function path(name) return name:sub(1, 1) == '/' and name or (out .. '/' .. name) end

local verbs = {}
function verbs.press(b) PCSX.SIO0.slots[1].pads[1].setOverride(assert(buttons[b], b)) end
function verbs.release(b) PCSX.SIO0.slots[1].pads[1].clearOverride(assert(buttons[b], b)) end
function verbs.shot(name)
    local s = PCSX.GPU.takeScreenShot()
    local f = Support.File.open(path(name), 'TRUNCATE')
    f:writeMoveSlice(s.data)
    f:close()
    print(string.format('SHOT %s %d %d %d', path(name), s.width, s.height, tonumber(s.bpp)))
end
function verbs.state(name)
    local f = Support.File.open(path(name), 'TRUNCATE')
    f:writeMoveSlice(PCSX.createSaveState())
    f:close()
    print('STATE ' .. path(name) .. ' frame ' .. M.frame)
end
function verbs.load(name)
    local f = Support.File.open(path(name))
    PCSX.loadSaveState(f)
    f:close()
end
function verbs.ram(name)
    local f = assert(io.open(path(name), 'wb'))
    f:write(require('ffi').string(PCSX.getMemPtr(), 0x200000))
    f:write(require('ffi').string(PCSX.getScratchPtr(), 0x400))
    f:close()
end
function verbs.control(what)
    M.control = what == 'on'
    print('CONTROL ' .. what .. ' frame ' .. M.frame)
    for _, f in ipairs(M.onControl) do f(M.control) end
end
-- The lid opens, for about a second, and another disc is in: the .cue in $DISC1, $DISC2 or $DISC3.
function verbs.swap(n)
    PCSX.CDRom.setIso(assert(os.getenv('DISC' .. n), 'this script needs disc ' .. n .. ', in $DISC' .. n))
    PCSX.CDRom.scheduleCloseLid()
end
function verbs.quit()
    for _, f in ipairs(M.onQuit or {}) do f() end
    PCSX.quit(M.failed and 1 or 0)
end

function M.verb(name, f) verbs[name] = f end

local function parse(text, base)
    for line in text:gmatch('[^\n]+') do
        local frame, verb, argument = line:match('^(%d+)%s+(%a+)%s*(%S*)')
        if frame then add(base + tonumber(frame), verb, argument) end
    end
end

function M.script(name)
    local f = assert(io.open(name))
    parse(f:read('*a'), 0)
    f:close()
end

-- GAL_STATE "<file> <frame>": start from a state that "state" saved at that frame of the same script.
local startFile, startFrame = (os.getenv('GAL_STATE') or ''):match('^(%S+)%s+(%d+)$')

local function step()
    M.frame = M.frame + 1
    if startFile and M.frame == 2 then
        verbs.load(startFile)
        M.frame = tonumber(startFrame)
        startFile = nil
        print('RESUMED at frame ' .. M.frame)
    end
    if live and M.frame % 8 == 0 then
        local f = io.open(live .. '/orders', 'r')
        if f then
            parse(f:read('*a'), M.frame + 1)
            f:close()
            os.remove(live .. '/orders')
        end
        f = io.open(live .. '/frame.new', 'w')
        f:write(M.frame)
        f:close()
        os.rename(live .. '/frame.new', live .. '/frame')
    end
    for _, f in ipairs(M.onFrame) do f(M.frame) end
    local due = queue[M.frame]
    queue[M.frame] = nil
    for _, item in ipairs(due or {}) do verbs[item[1]](item[2]) end
end

M.listener = PCSX.Events.createEventListener('GPU::Vsync', function()
    local ok, err = xpcall(step, debug.traceback)
    if not ok then
        print('PLAY FAILED ' .. tostring(err))
        PCSX.quit(1)
    end
end)

if os.getenv('GAL_SCRIPT') then M.script(os.getenv('GAL_SCRIPT')) end

return M
