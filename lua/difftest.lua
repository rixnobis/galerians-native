-- Runs the original function and its port from the same captured states and compares what they leave.
--   GAL_FUNCTION  "<entry hex> <instruction count> <stack used>"    GAL_CAPTURES  their directory
-- Needs -interpreter, and no disc: the captures are the whole machine as far as code that only
-- touches memory can tell, and nonRamAccesses says when that is not so. A few library functions are calls into the BIOS; for those it has to be the
-- BIOS the captures were made with, in $BIOS.
--
-- A port can call library code in the guest; this runs it and hands the result back. Its registers are the ones the port gives and nothing else: what
-- library code leaves in the GTE is there for the next call.
--
-- When tests/<entry>.lua exists it returns a function that makes up inputs the session never had: it is called
-- with a case number, the registers and an accessor for the words of the first captured state, changes them, and returns a label, or
-- nil when it is done. Those cases are counted apart, under "made up".
--
-- A function that waits for the next frame calls 8018539ch, which goes on with another task and comes back a frame later. There are no other tasks here, so that call returns at once, in
-- all arms, and what a task leaves for the others to see is compared at every one of them, not only at the end: RAM and scratchpad. What the function waits for may never come here. After
-- LIMIT frames all arms stop, and then there is no end to compare. The file in tests can return a second function, which is what the other tasks do in the meantime: it is called at every
-- such call, for the captured states as well, with how many there have been and an accessor for the words of the running machine.
-- Files come from another task as well. The third thing that function gets is one that puts the file being read where it goes and returns the address of its archive, its number and where that is. It takes it from the image of the
-- first disc in GAL_DISC, with sectors of 2352 bytes, and without that there is an error. A test that uses it needs it; most make their files up.
--
-- And there is a disc drive for the functions that ask the library for one themselves, when the third thing the file in tests returns has a drive: CdControl, CdRead and CdReadSync are answered here, at once, from the same image.
-- What the drive was told, one after the other, is compared then. drive = { status = f, ready = f, kind = f } can say otherwise what CdlGetstat, CdDiskReady and CdGetDiskType answer; each gets how many frames there have been. And takes = f says whether it takes a command, by its number and how many there have been.
--
-- With tasks = true in that third thing nothing of this is done to the tasks: the library runs them as it always does. That is for what runs the tasks itself.
--
-- What is compared: v0 when the port says it returns something, all of RAM, all of the scratchpad, and the registers of the GTE. What
-- is not: the stack below the caller's, the function's own and that of what it calls, which is dead on return, and the four words above the
-- caller's $sp, which o32 gives to the callee to scribble on.
local ffi = require 'ffi'
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path

local function main()
    local native = require 'native'
    -- Nothing runs but what is called here. This only starts the sound, whose clock anything that looks at the root counters waits for.
    PCSX.resumeEmulator()
    local entryText, _, frameText = os.getenv('GAL_FUNCTION'):match('^(%x+)%s+(%d+)%s+(%d+)$')
    local entry, frame = tonumber(entryText, 16), tonumber(frameText)
    local port = assert(native.byAddress[entry], 'no port registered at ' .. entryText)
    local ram, scratch, regs = PCSX.getMemPtr(), PCSX.getScratchPtr(), PCSX.getRegisters()
    local SIZE = 0x200400
    local undrained = ffi.new('uint8_t[?]', SIZE)
    local initial, original = ffi.new('uint8_t[?]', SIZE), ffi.new('uint8_t[?]', SIZE)

    -- A machine that has not booted has its caches isolated, and drops every store. This is what the
    -- BIOS does about it.
    PCSX.Assembler.New():parse [[
        lui   $t0, 0x0001
        ori   $t0, $t0, 0xe988
        lui   $at, 0xfffe
        sw    $t0, 0x130($at)
        jr    $ra
        nop
    ]]:compileToMemory(ram, 0x80010000, 0x80000000)
    PCSX.invalidateCache()
    assert(not PCSX.callGuest({ pc = 0x80010000 }).storesDropped)
    -- Nor has it switched the GTE on.
    regs.CP0.r[12] = bit.bor(regs.CP0.r[12], 0x40000000)

    local options = {}
    -- The disc drive: CdControl, a second one that is the same here, CdControlF, CdRead, CdReadSync, CdRead2, CdDiskReady, CdGetDiskType, StGetNext and StFreeRing, and the slot of each.
    local DRIVE = { [0x17345c] = 0x4c, [0x1731ec] = 0x4c, [0x173328] = 0x52, [0x175e30] = 0x4d, [0x175fcc] = 0x4e, [0x176250] = 0x4f, [0x176300] = 0x50, [0x17643c] = 0x51, [0x176900] = 0x53, [0x176810] = 0x54 }
    local heard, sector, stackTop, commands = {}, 0, 0, 0
    local function reset()
        ffi.copy(ram, initial, 0x200000)
        heard, sector, commands = {}, 0, 0
        if type(options.drive) == 'table' and options.drive.at then sector = options.drive.at(ram) end
        for address, slot in pairs(options.drive and DRIVE or {}) do
            local trap = ffi.cast('uint32_t*', ram + address)
            for i, instruction in ipairs { 0x3c011f80, 0x240f0000 + slot, 0xa02f2081, 0, 0x03e00008, 0 } do trap[i - 1] = instruction end
        end
        -- vsync = true: waiting for the screen is waiting for a frame, too, see below. Without it the library waits until it gives up, since no interrupt counts the frames here.
        if options.vsync then
            local trap = ffi.cast('uint32_t*', ram + 0x172350)
            for i, instruction in ipairs { 0x3c011f80, 0x240f0055, 0xa02f2081, 0, 0x03e00008, 0 } do trap[i - 1] = instruction end
        end
        ffi.copy(scratch, initial + 0x200000, 0x400)
        -- What a task was given to call has two of its own for the same.
        for address, slot in pairs(options.tasks and {} or { [0x18539c] = 0x4a, [0x184f24] = 0x4a, [0x18536c] = 0x4b, [0x184f0c] = 0x4b }) do
            local trap = ffi.cast('uint32_t*', ram + address)
            for i, instruction in ipairs { 0x3c011f80, 0x240f0000 + slot, 0xa02f2081, 0, 0x03e00008, 0 } do trap[i - 1] = instruction end  -- lui $at, 0x1f80; li $t7, slot; sb; nop; jr $ra; nop
        end
        -- No interrupt comes here, and the library waits for one when samples have gone to the sound chip, and to the memory card: WaitEvent and TestEvent say that it has come.
        for _, address in ipairs { 0x17dfb0, 0x17dfc0 } do
            local event = ffi.cast('uint32_t*', ram + address)
            event[0], event[1] = 0x03e00008, 0x24020001  -- jr $ra; li $v0, 1
        end
        PCSX.invalidateCache()
    end

    -- The waiting for the next frame, see below: how many there were, and what the original left at each. original: keep what there is. sp: compare with it.
    local waited = { frames = 0, originals = 0, kept = {} }
    -- What the original left the next time it was looked at.
    local function seen() return waited.frames < waited.originals and waited.kept[waited.frames + 1] or original end

    -- Starting a task saves $s0 to $s7 on its stack, and in the original those hold what its compiler had put there. A port has none of that, and a
    -- new task has no use for it. So those 32 bytes are taken from the original.
    -- Some callers don't give a task its two arguments, and it gets what is in the registers. The third thing the file in tests can return says withoutArguments then, and those aren't compared either;
    -- or it is the function the task runs, when only that one is started so.
    local START_TASK, TASK_STACKS = 0x801851e8, 0x801d3198
    -- And starts = { [address] = task } says that code of the game a port calls starts one, and which; { [address] = { task, task } } for more.
    -- Library code that starts a task of its own, to read a file, saves the same registers. It keeps the task's number in a halfword.
    local START_READING, READING_TASK = 0x8018e484, 0x801eb580
    local function forgetRegisters(task, arguments)
        local at = (TASK_STACKS + task * 4096 - 48) % 0x200000
        ffi.copy(ram + at, seen() + at, 32)
        if arguments then ffi.copy(ram + at + 40, seen() + at + 40, 8) end
    end

    -- The same goes for the library function that has a running task call something: each task has a list of places for that, 576 bytes apart, and what
    -- comes back is the task and the place. inTask = { [address] = true } says that code of the game a port calls does it and hands the result on.
    local CALL_IN_TASK, TASKS = 0x80184d00, 0x801d2158
    local function forgetCallRegisters(result, arguments)
        local task, place = bit.rshift(result, 16), bit.band(result, 0xffff)
        local list = ffi.cast('uint32_t*', seen() + (TASKS + task * 4) % 0x200000)[0]
        local at = (tonumber(list) - 56 - place * 576 - 48) % 0x200000
        ffi.copy(ram + at, seen() + at, 32)
        if arguments then ffi.copy(ram + at + 40, seen() + at + 40, 8) end
    end

    -- The BIOS notes where on the stack it was called, in its own memory, and the library where the pixels it uploads are, which can be there, too. A port has them in another place
    -- there. When the function has returned neither of the two means anything.
    local function bothDead(at, sp, original)
        for _, memory in ipairs { ram, original } do
            local word = ffi.cast('uint32_t*', memory + bit.band(at, 0xfffffffc))[0]
            if word < sp - frame or word >= sp then return false end
        end
        return true
    end

    -- When the library switches interrupts off or on it does so by a system call, and the BIOS keeps all registers of whoever did that in the block of the thread, from +8 on. What they were means nothing afterwards, and a port has others.
    local function isSaved(at)
        local block = ffi.cast('uint32_t*', ram + 0x110)[0] % 0x200000
        return at >= block + 8 and at < block + 0x9c
    end

    -- What waits for the hardware can also keep the time it took. Words that the runs of the original don't agree on among themselves are of that kind and don't count.
    -- Four are known: while the library waits for the GPU it keeps when to give up and how often it has looked, and whether its queue has been seen to be empty since something was put in. And when the
    -- GPU has drawn everything, the layer above it notes how many horizontal blanks there have been.
    local timed = { [0x19b60c] = true, [0x19b610] = true, [0x19b4d8] = true, [0x1e2280] = true }
    -- The last one is a halfword; the other half of that word counts the frames, which is no matter of time here.
    local function isTimed(at)
        return timed[at - at % 4] and not (at == 0x1e2282 or at == 0x1e2283)
    end

    -- When the GPU is busy the library puts what there is to upload into a queue of 64 places, so how far the queue has come is a matter of time, too. When the two are at different places in it, and there
    -- is nothing left in either, where that is and what is in the places means nothing. Before the end there may be something left. At the same place all of it is compared.
    local PUT, TAKEN, QUEUE = 0x19b5f8, 0x19b5fc, 0x1d04a0
    local function sameQueue(original)
        return ffi.C.memcmp(ram + PUT, original + PUT, 8) == 0
    end
    local function queued(at, original, early)
        if at < PUT or (at >= TAKEN + 4 and at < QUEUE) or at >= QUEUE + 64 * 96 then return false end
        local function isEmpty(memory) return ffi.cast('uint32_t*', memory + PUT)[0] == ffi.cast('uint32_t*', memory + TAKEN)[0] end
        return not sameQueue(original) and (early or isEmpty(ram) and isEmpty(original))
    end

    -- First difference between the machine and what the original left, at the end or at a frame before it, outside of dead stack. Before the end there are stubs of the tester in RAM.
    local NOTHING = ffi.new('uint32_t[2]', 0x03e00008, 0)
    -- What a function keeps on its own stack is its own business, until it waits: what it draws with, others can see there then. The third thing the file in tests can return says where that is,
    -- shared = { how far below $sp, how many bytes }, and it is compared at every frame.
    local function isShared(i, sp)
        local from = i - (sp % 0x200000 - (options.shared and options.shared[1] or 0))
        return options.shared and from >= 0 and from < options.shared[2]
    end
    -- Some functions keep the registers of their caller at an address they are given and leave them there. A port has no such registers. kept = { register, bytes }: that many aren't compared, at the address in that register.
    local keptAt
    local function isKept(address)
        local from = keptAt and address - keptAt
        return from and from >= 0 and from < options.kept[2]
    end
    -- And some hand on bytes of their stack they never wrote, and what is there depends on how much of it their callers use, of which a port has none. leftover = function(address) says where those end up.
    local function isLeftover(address) return options.leftover and options.leftover(address) end
    local function difference(sp, original, early)
        local low, high = sp % 0x200000 - frame, sp % 0x200000 + 16
        local onScratch = bit.band(sp, 0x1fffffff) >= 0x1f800000
        if ffi.C.memcmp(ram, original, 0x200000) == 0 and ffi.C.memcmp(scratch, original + 0x200000, 0x400) == 0 then
            return
        end
        for page = 0, 0x1fffff, 0x1000 do
            if ffi.C.memcmp(ram + page, original + page, 0x1000) ~= 0 then
                for i = page, page + 0xfff do
                    if ram[i] ~= original[i] and not isKept(i) and not isTimed(i) and not isLeftover(0x80000000 + i) and not isSaved(i) and (onScratch or i < low or i >= high or early and isShared(i, sp)) and not bothDead(i, sp, original) and not queued(i, original, early)
                        and not (early and i >= 0x17a00 and i < 0x18000) then
                        return string.format('%08x is %02x, original left %02x', 0x80000000 + i, ram[i], original[i])
                    end
                end
            end
        end
        if onScratch then low, high = sp % 0x400 - frame, sp % 0x400 + 16 end
        for i = 0, 0x3ff do
            if scratch[i] ~= original[0x200000 + i] and not isKept(0x1f800000 + i) and (not onScratch or i < low or i >= high) then
                return string.format('scratchpad %03x is %02x, original left %02x', i, scratch[i],
                    original[0x200000 + i])
            end
        end
    end

    local impure = 0
    -- Of the runs of the original: how many waited for a frame, and how many didn't come to an end.
    local paused, unfinished = 0, 0
    local gpr, cop2 = ffi.new('uint32_t[34]'), ffi.new('uint32_t[64]')
    local function load(n)
        local f = io.open(string.format('%s/%08x.%03d.state', os.getenv('GAL_CAPTURES'), entry, n), 'rb')
        if not f then return false end
        ffi.copy(gpr, f:read(34 * 4), 34 * 4)
        ffi.copy(cop2, f:read(64 * 4), 64 * 4)
        ffi.copy(initial, f:read(SIZE), SIZE)
        f:close()
        return true
    end

    -- PCSX.callGuest runs the CPU and nothing else: a DMA it starts moves its data, but never says that it is done. What waits for one runs here instead, a slice at a time, and in
    -- between those that should be done are marked so. No interrupt comes here either. The function returns to a stub that ends the slice.
    local BACK, SLOT = 0x80017f50, 0x49
    local waits = false  -- set when the original didn't come back from callGuest, or not in one piece
    local back = false
    local patience = 400000000
    PCSX.execSlots[SLOT] = function()
        back = true
        PCSX.stopSlice()
    end
    local DMAS = { [5] = 0x10a8, [6] = 0x1098, [7] = 0x10c8, [8] = 0x1088, [9] = 0x10e8 }  -- by the number Redux schedules them under, where they are controlled
    -- One of them brings an interrupt that a function of the game answers: when the movie decoder has handed over a slice, the library calls what DecDCToutCallback was given, and that one
    -- asks for the next slice. So this is called here, too, on a stack of its own. When it asks for no more the picture is complete, and the decoder is made ready for the next, which Redux does by the same interrupt.
    local SLICE_DONE, SLICE_CALLBACK, INTERRUPT_STACK, INTERRUPT_SIZE = 6, 0x195c28, 0x80017200, 0x800
    local interrupted = ffi.new('uint8_t[?]', INTERRUPT_SIZE)
    local callWaiting
    local inInterrupt = false
    local function pending(schedule) return bit.band(regs.scheduleMask, bit.lshift(1, schedule)) ~= 0 end
    local function sliceDone()
        local callback = ffi.cast('uint32_t*', ram + SLICE_CALLBACK)[0]
        if callback == 0 then return end
        inInterrupt = true
        local stack = ram + INTERRUPT_STACK % 0x200000 - INTERRUPT_SIZE
        ffi.copy(interrupted, stack, INTERRUPT_SIZE)
        local r = callWaiting(tonumber(callback), {}, INTERRUPT_STACK - 16)
        if r.status == 'returned' and not pending(SLICE_DONE) then
            local stub = ffi.cast('uint32_t*', stack)
            for i, instruction in ipairs { 0x3c011f80, 0x3c088000, 0x03e00008, 0xac281824 } do stub[i - 1] = instruction end  -- lui $at, 0x1f80; lui $t0, 0x8000; jr $ra; sw $t0, 0x1824($at)
            callWaiting(INTERRUPT_STACK - INTERRUPT_SIZE, {}, INTERRUPT_STACK - 16)
            local sent = ffi.cast('uint32_t*', scratch + 0x1088)
            sent[0] = bit.band(sent[0], bit.bnot(0x01000000))
        end
        ffi.copy(stack, interrupted, INTERRUPT_SIZE)
        inInterrupt = false
        if r.status ~= 'returned' then error('what the decoder calls never comes back') end
    end
    callWaiting = function(pc, args, sp)
        local saved, savedPC = {}, tonumber(regs.pc)
        local sets = { { regs.GPR.r, 34 * 4 }, { regs.CP0.r, 32 * 4 }, { regs.CP2D.r, 32 * 4 }, { regs.CP2C.r, 32 * 4 } }
        for i, set in ipairs(sets) do saved[i] = ffi.string(set[1], set[2]) end
        local stub = ffi.cast('uint32_t*', ram + BACK % 0x200000)
        for i, instruction in ipairs { 0x3c011f80, 0x240f0000 + SLOT, 0xa02f2081, 0, 0x1000ffff, 0 } do stub[i - 1] = instruction end
        PCSX.invalidateCache()
        for i = 1, 4 do regs.GPR.r[3 + i] = args[i] or 0 end
        regs.GPR.r[29], regs.GPR.r[31] = sp, BACK
        regs.pc = pc
        back = false
        local left = patience
        while not back and left > 0 do
            left = left - PCSX.runSlice({ cycles = 2000 }).cycles
            for schedule, control in pairs(DMAS) do
                if pending(schedule) and regs.scheduleTargets[schedule] <= regs.cycle and not (inInterrupt and schedule == SLICE_DONE) then
                    regs.scheduleMask = bit.band(regs.scheduleMask, bit.bnot(bit.lshift(1, schedule)))
                    local word = ffi.cast('uint32_t*', scratch + control)
                    word[0] = bit.band(word[0], bit.bnot(0x01000000))
                    if schedule == SLICE_DONE then
                        local returned = back
                        sliceDone()
                        back = returned
                    end
                end
            end
        end
        local r = { status = back and 'returned' or 'cycles', v0 = tonumber(regs.GPR.r[2]), nonRamAccesses = 1, cycles = 0 }
        for i, set in ipairs(sets) do ffi.copy(set[1], saved[i], set[2]) end
        regs.pc = savedPC
        return r
    end

    -- Calls guest code. callGuest lowers $sp by the 16 bytes the caller owes the callee, and what comes in here has them already. It also
    -- wants $sp on a multiple of eight, which not all of the game respects: then a stub sets the real one on the way in.
    local function callGuest(pc, args, sp, stub)
        local top = sp + 16
        if sp % 8 ~= 0 then
            stub[0] = bit.bor(0x3c010000, bit.rshift(sp, 16))                       -- lui   $at, high
            stub[1] = bit.bor(0x34210000, bit.band(sp, 0xffff))                     -- ori   $at, $at, low
            stub[2] = bit.bor(0x08000000, bit.rshift(bit.band(pc, 0x0fffffff), 2))  -- j     pc
            stub[3] = 0x0020e825                                                    -- move  $sp, $at
            pc, top = 0x80017f00, 0x80017f00
        end
        PCSX.invalidateCache()
        if waits then return callWaiting(pc, args, top - 16) end
        local r = PCSX.callGuest { pc = pc, args = args, sp = top, cycles = 5000000 }
        -- It puts the clock back as well, which the root counters don't expect: the next one to read them would wait for the sound to get to where it already was.
        regs.cycle = regs.cycle + r.cycles
        return r
    end

    -- The waiting for the next frame.
    local NEXT_TASK, NEXT_CALL, NEXT_SLOT, LIMIT = 0x8018539c, 0x80184f24, 0x4a, 200
    local meanwhile
    local function accessors(low, high)
        local function at(ctype)
            return function(address)
                local onScratch = bit.band(address, 0x1fffffff) >= 0x1f800000
                return ffi.cast(ctype .. '*', onScratch and high + address % 0x400 or low + address % 0x200000)
            end
        end
        return { s32 = at 'int32_t', u32 = at 'uint32_t', s16 = at 'int16_t', u16 = at 'uint16_t', u8 = at 'uint8_t' }
    end
    local live = accessors(ram, scratch)
    -- An archive in memory has where it begins on the disc, where the file begins in it, how many sectors that has, and the bytes behind those. The task that reads has the archive and where to for arguments.
    local function readFile()
        local task = TASK_STACKS + ffi.cast('uint16_t*', ram + READING_TASK % 0x200000)[0] * 4096
        local arguments = ffi.cast('uint32_t*', ram + (task - 8) % 0x200000)
        local archive, to = tonumber(arguments[1]), tonumber(arguments[0])
        local words, halves = ffi.cast('uint32_t*', ram + archive % 0x200000), ffi.cast('uint16_t*', ram + archive % 0x200000)
        local file = assert(io.open(assert(os.getenv('GAL_DISC'), 'this test needs the disc, in $GAL_DISC'), 'rb'))
        local sectors, rest = words[27], halves[57]
        for i = 0, sectors - (rest > 0 and 0 or 1) do
            file:seek('set', (words[25] + words[26] + i) * 2352 + 24)
            ffi.copy(ram + (to + i * 2048) % 0x200000, file:read(2048), i < sectors and 2048 or rest)
        end
        file:close()
        -- And the task is over: its place is free for another.
        local slot, inUse = (task - TASK_STACKS) / 4096, ffi.cast('uint16_t*', ram + 0x1acb64)
        inUse[0] = bit.band(inUse[0], bit.bnot(bit.lshift(1, slot)))
        return archive, halves[56], to
    end
    local function nextFrame()
        local n = waited.frames + 1
        waited.frames = n
        if waited.original then
            waited.kept[n] = waited.kept[n] or ffi.new('uint8_t[?]', SIZE)
            ffi.copy(waited.kept[n], ram, 0x200000)
            ffi.copy(waited.kept[n] + 0x200000, scratch, 0x400)
            waited.originals = n
        elseif waited.sp then
            if n > waited.originals then
                waited.why = string.format('waits for frame %d, the original for %d', n, waited.originals)
            else
                -- What was called may have started its task before it waits.
                for _, task in ipairs(waited.starting or {}) do
                    local at = (TASK_STACKS + task * 4096 - 48) % 0x200000
                    ffi.copy(ram + at, waited.kept[n] + at, 32)
                end
                local why = difference(waited.sp, waited.kept[n], true)
                waited.why = why and string.format('at frame %d %s', n, why)
            end
        end
        if meanwhile then meanwhile(n, live, readFile) end
    end
    local function frameGoesBy()
        -- Redux drops the errors of these.
        local ok, err = xpcall(nextFrame, debug.traceback)
        if not ok then waited.why = err end
        if waited.why or waited.frames == LIMIT then
            -- Straight back to the instructions below.
            waited.stopped = true
            regs.GPR.r[29], regs.GPR.r[31] = waited.top, waited.back
        end
    end
    PCSX.execSlots[NEXT_SLOT] = frameGoesBy
    -- VSync: 1 asks for the time since the last one, less than 0 for the number of frames so far, 0 waits for the next and anything else for that many.
    PCSX.execSlots[0x55] = function()
        local mode, frames = ffi.cast('int32_t', regs.GPR.r[4]), ffi.cast('uint32_t*', ram + 0x195c10)
        regs.GPR.r[2] = mode < 0 and frames[0] or 0
        if mode < 0 or mode == 1 then return end
        frames[0] = frames[0] + math.max(tonumber(mode), 1)
        frameGoesBy()
    end
    -- What the drive does, by the arguments in the registers. Anything it is told is noted, once when it is the same again.
    local function tell(...)
        local what = string.format(...)
        if heard[#heard] ~= what then heard[#heard + 1] = what end
    end
    local function answer(what)
        local say = type(options.drive) == 'table' and options.drive[what]
        return say and say(waited.frames, live) or 2
    end
    local function decimal(byte) return bit.rshift(byte, 4) * 10 + bit.band(byte, 15) end
    local function readSectors(count, to, mode)
        -- On the stack a port has it somewhere else.
        local onStack = to < stackTop and to >= stackTop - 0x2000
        tell('read %d sectors from %d to %s, mode %x', count, sector, onStack and 'the stack' or string.format('%08x', to), mode)
        local file = assert(io.open(assert(os.getenv('GAL_DISC'), 'this test needs the disc, in $GAL_DISC'), 'rb'))
        for i = 0, count - 1 do
            file:seek('set', (sector + i) * 2352 + 24)
            ffi.copy(ram + (to + i * 2048) % 0x200000, file:read(2048), 2048)
        end
        file:close()
    end
    local function control(command, parameter, result)
        local given = ram + parameter % 0x200000
        command = command % 256
        if command == 2 then sector = (decimal(given[0]) * 60 + decimal(given[1])) * 75 + decimal(given[2]) - 150 end
        -- A place, or a mode: nothing else here has a parameter.
        if command == 2 then tell('to %d', sector) elseif command == 14 then tell('mode %x', given[0]) else tell('command %d', command) end
        if result ~= 0 then ram[result % 0x200000] = answer('status') end
        commands = commands + 1
        local takes = type(options.drive) == 'table' and options.drive.takes
        return takes and not takes(command, commands) and 0 or 1
    end
    -- The next frame of the movie that starts where the drive was sent: the first header goes to the memory the game has for it, the word at 801c0014h, and all the data behind 32 of them.
    local function nextMovieFrame(data, header)
        local ring = ffi.cast('uint32_t*', ram + 0x1c0014)[0] % 0x200000
        local file = assert(io.open(assert(os.getenv('GAL_DISC'), 'this test needs the disc, in $GAL_DISC'), 'rb'))
        local parts, count = 0, 1
        while parts < count do
            file:seek('set', sector * 2352 + 24)
            local bytes = file:read(2048)
            local head = ffi.cast('const uint16_t*', bytes)
            sector = sector + 1
            -- The sound is in between.
            if head[0] == 0x160 and head[2] == parts then
                count = head[3]
                if parts == 0 then ffi.copy(ram + ring, bytes, 32) end
                ffi.copy(ram + ring + 1024 + parts * 2016, bytes:sub(33), 2016)
                parts = parts + 1
            end
        end
        file:close()
        ffi.cast('uint32_t*', ram + data % 0x200000)[0], ffi.cast('uint32_t*', ram + header % 0x200000)[0] = 0x80000000 + ring + 1024, 0x80000000 + ring
        return 0
    end
    for slot, act in pairs {
        [0x4c] = control,
        [0x53] = nextMovieFrame,
        [0x54] = function() return 0 end,
        [0x52] = function(command, parameter) return control(command, parameter, 0) end,
        [0x4d] = function(count, to, mode) readSectors(count, to, mode) return 1 end,
        [0x4e] = function() return 0 end,
        [0x4f] = function(mode) tell('stream from %d, mode %x', sector, mode) return 1 end,
        [0x50] = function() return answer('ready') end,
        [0x51] = function() return answer('kind') end,
    } do
        PCSX.execSlots[slot] = function()
            local r = regs.GPR.r
            local ok, result = xpcall(act, debug.traceback, tonumber(r[4]), tonumber(r[5]), tonumber(r[6]))
            if ok then
                r[2] = result
            else
                waited.why, waited.stopped = result, true
                r[29], r[31] = waited.top, waited.back
            end
        end
    end
    -- A task ends by calling 8018536ch, or by returning, since that is where $ra goes when it starts. The library goes on with the others then. Here that is where the function is over, and a port returns.
    local END_SLOT = 0x4b
    PCSX.execSlots[END_SLOT] = function()
        waited.ended = true
        regs.GPR.r[29], regs.GPR.r[31] = waited.top, waited.back
    end
    local function forgetFrames(original, sp)
        waited.ended, waited.starting = false, nil
        waited.frames, waited.stopped, waited.why, waited.original, waited.sp = 0, false, nil, original, sp
        if original then waited.originals = 0 end
    end

    -- Calls guest code by way of a few instructions that keep what callGuest doesn't tell: $a3, which some callers hand on, and the registers of the GTE. Those
    -- are given in gte, and what they are afterwards goes there. The RAM this takes is put back.
    local STUBS, STUBS_SIZE, TRAMPOLINE = 0x17b00, 0x480, 0x80017b00
    local kept, code = ffi.new('uint8_t[?]', STUBS_SIZE), {}
    code[1], code[2], code[3], code[4] = 0x3c018001, 0xac3f7f38, 0, 0                              -- lui $at, 0x8001; sw $ra, 0x7f38($at); jal; nop
    code[5], code[6] = 0x3c018001, 0xac277f3c                                          -- lui $at, 0x8001; sw $a3, 0x7f3c($at)
    for i = 0, 63, 2 do
        local from = i < 32 and 0x48000000 or 0x48400000                               -- mfc2 or cfc2 $t0 and $t1; sw both
        code[#code + 1] = bit.bor(from, 8 * 65536, i % 32 * 2048)
        code[#code + 1] = bit.bor(from, 9 * 65536, (i + 1) % 32 * 2048)
        code[#code + 1] = 0xac287e00 + i * 4
        code[#code + 1] = 0xac297e04 + i * 4
    end
    for _, instruction in ipairs { 0x8c3f7f38, 0, 0x03e00008, 0 } do code[#code + 1] = instruction end  -- lw $ra, 0x7f38($at); nop; jr $ra; nop
    local trampoline = ffi.new('uint32_t[?]', #code)
    for i, instruction in ipairs(code) do trampoline[i - 1] = instruction end
    local function through(pc, args, sp, gte)
        local stubs = ffi.cast('uint32_t*', ram + STUBS)
        ffi.copy(kept, stubs, STUBS_SIZE)
        trampoline[2] = bit.bor(0x0c000000, bit.rshift(bit.band(pc, 0x0fffffff), 2))
        ffi.copy(stubs, trampoline, #code * 4)
        ffi.copy(regs.CP2D.r, gte, 32 * 4)
        ffi.copy(regs.CP2C.r, gte + 32, 32 * 4)
        waited.top, waited.back = sp, TRAMPOLINE + 16
        local frames, ended = waited.frames, waited.ended
        local r = callGuest(TRAMPOLINE, args, sp, ffi.cast('uint32_t*', ram + 0x17f00))
        if not waits then r.nonRamAccesses = r.nonRamAccesses - (waited.frames - frames) - (waited.ended and not ended and 1 or 0) end
        local a3 = ffi.cast('uint32_t*', ram + 0x17f3c)[0]
        ffi.copy(gte, ram + 0x17e00, 64 * 4)
        ffi.copy(stubs, kept, STUBS_SIZE)
        return r, a3
    end

    -- When the two are at different places in the library's queue at the end, what is still in it goes to the GPU first, in both: DrawSync(0).
    -- The stack for that is somewhere else, and is put back.
    local DRAIN_STACK, DRAIN_SIZE = 0x80017a00, 0x800
    local under = ffi.new('uint8_t[?]', DRAIN_SIZE)
    local function drain(gte)
        local put, taken = ffi.cast('uint32_t*', ram + PUT), ffi.cast('uint32_t*', ram + TAKEN)
        if waited.stopped or put[0] == taken[0] then return end
        local before = waits
        waits = true
        local stack = ram + DRAIN_STACK % 0x200000 - DRAIN_SIZE
        ffi.copy(under, stack, DRAIN_SIZE)
        through(0x80178d1c, { 0 }, DRAIN_STACK - 16, gte)
        ffi.copy(stack, under, DRAIN_SIZE)
        waits = before
    end

    -- Runs what a port asked the guest for, which is library code, and resumes the port. Returns what went wrong, if anything did.
    local hardware, guestCalls = 0, 0
    local gte = ffi.new('uint32_t[64]')
    native.lib.galGte(gte)
    -- The same goes for a port that asks the library again and again. Once a call has left all of RAM as it was, the same call right after it gives the same answer,
    -- so of a long row of them only one in 65536 is really made, to see that this still holds.
    local last = { row = 0 }
    local before = ffi.new('uint8_t[?]', 0x200000)
    local function service(step)
        -- A port that polls for something an interrupt brings lets the guest run in between, by calling a function of the game that does nothing. No interrupt
        -- comes here, so the port asks until it gives up, and there is no point in running the nothing every time. Only the movie decoder has one, see above: then the time until that goes by.
        local empty = ffi.cast('uint32_t*', ram + tonumber(step[0].pc) % 0x200000)
        if waits and pending(SLICE_DONE) and empty[0] == 0x03e00008 and empty[1] == 0 then
            last.row, last.pc = 0, nil
            if regs.cycle < regs.scheduleTargets[SLICE_DONE] then regs.cycle = regs.scheduleTargets[SLICE_DONE] end
        elseif empty[0] == 0x03e00008 and empty[1] == 0 then
            native.lib.galResume(step[0].fiber, step[0].arguments[0], step[0].arguments[3], step)
            return native.fault()
        end
        local s = step[0]
        local again = last.pc == s.pc and last.sp == s.sp and s.pc ~= NEXT_TASK and s.pc ~= NEXT_CALL
        for i = 0, 3 do again = again and last[i] == s.arguments[i] end
        last.row = again and last.row + 1 or 0
        if last.row > 2 and last.idle and last.row % 65536 ~= 0 then
            native.lib.galResume(s.fiber, last.v0, last.a3, step)
            return native.fault()
        end
        last.pc, last.sp = s.pc, s.sp
        for i = 0, 3 do last[i] = s.arguments[i] end
        if last.row > 0 then ffi.copy(before, ram, 0x200000) end
        local args = { tonumber(s.arguments[0]), tonumber(s.arguments[1]), tonumber(s.arguments[2]), tonumber(s.arguments[3]) }
        local started = options.starts and options.starts[tonumber(s.pc)]
        started = type(started) == 'number' and { started } or started
        waited.starting = started
        local r, a3 = through(tonumber(s.pc), args, tonumber(s.sp), gte)
        waited.starting = nil
        guestCalls = guestCalls + 1
        if waited.stopped or waited.ended then return waited.why end
        if r.status ~= 'returned' then return string.format('guest code at %08x ended with %s', s.pc, r.status) end
        if tonumber(s.pc) == START_TASK and r.v0 > 0 and r.v0 < 16 then forgetRegisters(r.v0, options.withoutArguments == true or options.withoutArguments == tonumber(s.arguments[0])) end
        for _, task in ipairs(started or {}) do forgetRegisters(task) end
        if tonumber(s.pc) == START_READING and r.v0 ~= 0 then forgetRegisters(ffi.cast('uint16_t*', ram + READING_TASK % 0x200000)[0]) end
        if (tonumber(s.pc) == CALL_IN_TASK or options.inTask and options.inTask[tonumber(s.pc)]) and r.v0 ~= 0 then forgetCallRegisters(tonumber(r.v0), options.withoutArguments == tonumber(s.arguments[0])) end
        if r.nonRamAccesses ~= 0 then hardware = hardware + 1 end
        last.idle, last.v0, last.a3 = last.row > 0 and ffi.C.memcmp(before, ram, 0x200000) == 0, r.v0, a3
        native.lib.galResume(s.fiber, r.v0, a3, step)
        return native.fault()
    end

    -- Of the hardware only a little is compared: the main volume of the SPU, both sides, for the function that does nothing but set it, and where from and how much the last
    -- DMA to the GPU was, and the last of the one that clears ordering tables. Every run starts with those as zero, and with what the library did long ago: all DMA channels
    -- on, root counter 1 on horizontal blanks, and the GPU reset.
    -- Both of these leave a stub in RAM, so they go before a reset or after the comparison.
    local function guestStub(...)
        local stub = ffi.cast('uint32_t*', ram + 0x17f00)
        for i, code in ipairs { ... } do stub[i - 1] = code end
        PCSX.invalidateCache()
        return PCSX.callGuest { pc = 0x80017f00, args = {}, sp = 0x80017e00, cycles = 1000 }.v0
    end
    local HARDWARE = { { 'main volume', 0x1d80 }, { 'address of the DMA to the GPU', 0x10a0 }, { 'size of the DMA to the GPU', 0x10a4 },
                       { 'address of the DMA that clears tables', 0x10e0 }, { 'size of the DMA that clears tables', 0x10e4 } }
    -- Redux has the registers of the DMA behind the scratchpad; those of the SPU, the GPU and the root counters take a load or a store.
    local function register(offset) return ffi.cast('uint32_t*', scratch + offset) end
    local function clearHardware()
        -- What the run before left going, too.
        regs.scheduleMask = 0
        for _, control in pairs(DMAS) do register(control)[0] = 0 end
        register(0x10f0)[0] = 0x0fedcba9
        -- lui $t0, 0x1f80; li $t1, 0x100; sw $t1, 0x1114($t0); sw $zero, 0x1814($t0); sw $zero, 0x1074($t0), which interrupts are on; jr $ra; sw $zero, 0x1d80($t0)
        guestStub(0x3c081f80, 0x34090100, 0xad091114, 0xad001814, 0xad001074, 0x03e00008, 0xad001d80)
        for i = 2, #HARDWARE do register(HARDWARE[i][2])[0] = 0 end
    end
    local function hardwareLeft()
        local left = { guestStub(0x3c081f80, 0x8d021d80, 0x03e00008, 0) }                    -- lui $t0, 0x1f80; lw $v0, 0x1d80($t0); jr $ra; nop
        for i = 2, #HARDWARE do left[i] = register(HARDWARE[i][2])[0] end
        return left
    end

    -- Runs the three arms from what gpr, cop2 and initial hold.
    local function run(tally, name)
        clearHardware()
        ffi.copy(regs.GPR.r, gpr, 34 * 4)
        local sp = tonumber(gpr[29])
        stackTop = sp
        keptAt = options.kept and bit.band(gpr[options.kept[1]], 0x1fffffff)
        if keptAt and keptAt < 0x800000 then keptAt = keptAt % 0x200000 end

        reset()
        local originalGte = ffi.new('uint32_t[64]')
        ffi.copy(originalGte, cop2, 64 * 4)
        local arguments = { tonumber(gpr[4]), tonumber(gpr[5]), tonumber(gpr[6]), tonumber(gpr[7]) }
        forgetFrames(true)
        local r = through(entry, arguments, sp, originalGte)
        -- Interrupts the library lets in end a run of callGuest as well.
        if (r.status == 'cycles' or r.status == 'exception') and not waits then
            waits = true
            clearHardware()
            reset()
            forgetFrames(true)
            ffi.copy(originalGte, cop2, 64 * 4)
            r = through(entry, arguments, sp, originalGte)
        end
        if waited.why then error(waited.why) end
        local endless, originalHeard = waited.stopped, table.concat(heard, '; ')
        if #tally > 0 and waited.frames > 0 then
            paused = paused + 1
            unfinished = unfinished + (endless and 1 or 0)
        end
        if r.status == 'cycles' then return false end
        if r.status ~= 'returned' then error(string.format('%s: the original ended with %s', name, r.status)) end
        if r.nonRamAccesses ~= 0 then impure = impure + 1 end
        ffi.copy(undrained, ram, 0x200000)
        ffi.copy(undrained + 0x200000, scratch, 0x400)
        local undrainedLeft = hardwareLeft()
        ffi.copy(ram, undrained, 0x200000)
        PCSX.invalidateCache()
        drain(originalGte)
        ffi.copy(original, ram, 0x200000)
        ffi.copy(original + 0x200000, scratch, 0x400)
        if waits or r.nonRamAccesses ~= 0 then
            -- More often the first time, and a bit later each time, by the clock.
            for later = 1, name == 'warm-up' and 8 or 3 do
                clearHardware()
                reset()
                regs.cycle = regs.cycle + later * 777
                local again = ffi.new('uint32_t[64]')
                ffi.copy(again, cop2, 64 * 4)
                forgetFrames()
                through(entry, arguments, sp, again)
                drain(again)
                local now, before = ffi.cast('uint32_t*', ram), ffi.cast('uint32_t*', original)
                for i = 0, 0x7ffff do
                    if now[i] ~= before[i] then timed[i * 4] = true end
                end
            end
        end
        local originalLeft = hardwareLeft()

        for i, arm in ipairs(tally) do
            clearHardware()
            reset()
            local step = ffi.new('GalStep[1]')
            last = { row = 0 }
            forgetFrames(false, sp)
            ffi.copy(gte, cop2, 64 * 4)
            native.fault()
            native.lib.galStart(entry, i - 1, ffi.new('uint32_t[5]', gpr[4], gpr[5], gpr[6], gpr[7], gpr[16]), sp, step)
            local why = native.fault()
            while not why and step[0].done == 0 and not waited.stopped and not waited.ended do why = service(step) end
            if step[0].done == 0 then native.lib.galAbandon(step[0].fiber) end
            if not why and waited.frames ~= waited.originals then
                why = string.format('waited for %d frames, the original for %d', waited.frames, waited.originals)
            end
            if not why and not endless and port.returnsValue and tonumber(step[0].v0) ~= r.v0 then
                why = string.format('v0 is %08x, original returned %08x', step[0].v0, r.v0)
            end
            local expectedLeft = undrainedLeft
            if not why and not sameQueue(undrained) then
                drain(gte)
                why, expectedLeft = difference(sp, original, waited.stopped), originalLeft
            end
            why = why or expectedLeft == undrainedLeft and difference(sp, undrained, waited.stopped) or nil
            if not why and not endless then
                -- By way of the registers, so that both are what the machine reads. The first function called is one that does nothing.
                ffi.copy(ram + 0x17a00, NOTHING, 8)
                through(0x80017a00, {}, 0x80017a00, gte)
                for i = 0, 63 do
                    if gte[i] ~= originalGte[i] then
                        why = string.format('GTE register %d is %08x, original left %08x', i, gte[i], originalGte[i])
                        break
                    end
                end
            end
            if not why and table.concat(heard, '; ') ~= originalHeard then why = string.format('the drive was told "%s", by the original "%s"', table.concat(heard, '; '), originalHeard) end
            local left = hardwareLeft()
            for n, register in ipairs(HARDWARE) do
                -- The address can be one on the stack, too, and it is the end of what was sent.
                local function dead(address) return address % 0x200000 >= sp % 0x200000 - frame and address % 0x200000 <= sp % 0x200000 end
                -- And without an end the queue may have got to another place.
                if not why and left[n] ~= expectedLeft[n] and not (n == 2 and (waited.stopped or dead(left[n]) and dead(expectedLeft[n]))) then why = string.format('%s is %08x, original left %08x', register[1], left[n], expectedLeft[n]) end
            end
            if why then
                arm.fail = arm.fail + 1
                arm.first = arm.first or name .. ': ' .. why
            else
                arm.pass = arm.pass + 1
            end
        end
        return true
    end

    local function report(tally, what)
        for _, arm in ipairs(tally) do
            print(string.format('DIFF %08x %s %s, %s: %d pass, %d fail%s', entry, port.name, arm.name, what, arm.pass,
                arm.fail, arm.first and (', first ' .. arm.first) or ''))
        end
    end
    local function newTally()
        return { { name = 'port', pass = 0, fail = 0 }, { name = 'broken', pass = 0, fail = 0 } }
    end

    local chunk = loadfile(string.format('%s/tests/%08x.lua', os.getenv('GAL_ROOT'), entry))
    local make
    local asked = {}
    if chunk then
        local given
        make, meanwhile, given = chunk()
        options = given or options
        asked.drive, asked.vsync = options.drive, options.vsync
        -- And it can name more words in which time is kept.
        for _, address in ipairs(options.timed or {}) do timed[address % 0x200000] = true end
    end
    local tally, states, stuck = newTally(), 0, 0
    while load(states + 1) do
        states = states + 1
        -- The first run is after power-on for the hardware, and not after another one. It doesn't count.
        if states == 1 then run({}, 'warm-up') end
        local ran = run(tally, 'state ' .. states)
        -- One that waits for the disc drive or the screen gets them, and so do all behind it. The made-up inputs only have what their test asks for.
        if not ran and not (options.drive and options.vsync) then
            options.drive, options.vsync = options.drive or true, true
            ran = run(tally, 'state ' .. states)
        end
        if not ran then stuck = stuck + 1 end
        if stuck == 2 then patience = 40000000 end
    end
    options.drive, options.vsync = asked.drive, asked.vsync
    -- A function no session has called has no state of its own. State 0 is one of another function's then, for made-up inputs to begin with.
    local borrowed = states == 0
    if borrowed and not (make and load(0)) then error('no captured state for ' .. entryText) end
    report(tally, 'captured')
    if stuck > 0 then print(string.format('DIFF %d captured states in which the original waits for something that only happens in the whole machine', stuck)) end

    patience = 400000000
    local made = newTally()
    if make then
        local labels = {}
        -- They begin with that one also when a session has called it since.
        assert(load(0) or load(1))
        local pristine = ffi.new('uint8_t[?]', SIZE)
        local registers = ffi.new('uint32_t[34]')
        ffi.copy(pristine, initial, SIZE)
        ffi.copy(registers, gpr, 34 * 4)
        local memory = accessors(initial, initial + 0x200000)
        if borrowed then
            make(1, gpr, memory)
            run({}, 'warm-up')
        end
        local case = 1
        while true do
            ffi.copy(initial, pristine, SIZE)
            ffi.copy(gpr, registers, 34 * 4)
            local label = make(case, gpr, memory)
            if not label then break end
            labels[label] = (labels[label] or 0) + 1
            assert(run(made, string.format('case %d (%s)', case, label)), 'the original never comes back')
            case = case + 1
        end
        report(made, 'made up')
        for label, times in pairs(labels) do print(string.format('DIFF   %5d %s', times, label)) end
    end
    if paused > 0 then print(string.format('DIFF %08x: %d runs of the original waited for frames, %d of them without end', entry, paused, unfinished)) end
    if guestCalls > 0 then print(string.format('DIFF %08x: %d library calls made for the ports', entry, guestCalls)) end
    if impure > 0 then print(string.format('DIFF %08x: %d states reached hardware, %d library calls of the ports did', entry, impure, hardware)) end
    -- What library code does to the hardware isn't compared, but for the main volume. Anything else has no business there.
    if hardware > 0 then impure = 0 end
    local failures = tally[1].fail + made[1].fail
    local caught = tally[2].fail + made[2].fail > 0
    local ran = tally[1].pass + tally[1].fail + made[1].pass + made[1].fail
    local good = ran > 0 and failures == 0 and caught and impure == 0
    print(string.format('RESULT %08x %s states %d%s', entry, failures == 0 and ran > 0 and 'PASS' or 'FAIL', states,
        not caught and ' BROKEN PORT NOT CAUGHT' or ''))
    return good and 0 or 1
end

ffi.cdef 'int memcmp(const void*, const void*, size_t);'
local ok, result = xpcall(main, debug.traceback)
if not ok then print('DIFFTEST ERROR ' .. tostring(result)) end
PCSX.quit(ok and result or 2)
