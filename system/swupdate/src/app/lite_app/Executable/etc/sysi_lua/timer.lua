local timers = {}

local tbinsert = table.insert
local tbremove = table.remove
local ipairs = ipairs
local xpcall = xpcall
local traceback = debug.traceback

local co_create = coroutine.create
local co_running = coroutine.running
local co_resume = coroutine.resume
local co_yield = coroutine.yield

local clock = os.time

local function insert_timer(sec, fn, myargs)
    local expiretime = clock() + sec
    local pos = 1
    for i, v in ipairs(timers) do
        if v.expiretime > expiretime then
            break
        end
        pos = i+1
    end
    local context = { expiretime = expiretime, fn = fn, myargs = myargs}
    tbinsert(timers, pos, context)
    return context
end

local q = setmetatable({}, {__mode = "kv"})

local function coresume(co, ...)
    local ok, err = co_resume(co, ...)
    if not ok then
        error(traceback(co, err))
    end
    return ok, err
end

local function routine(fn)
    local co = co_running()
    while true do
        fn()
        co_pool[#co_pool + 1] = co
        fn = co_yield()
    end
end

local M = {}

---@param seconds integer @duration in seconds,decimal part means millseconds
---@param fn function @ timeout callback
---@param myargs @ myargs to fn callback
function M.timeout(seconds, fn, myargs)
    return insert_timer(seconds, fn, myargs)
end


function M.remove(ctx)
    ctx.remove = true
end

function M.update()
    while #timers > 0 do
        local timer = timers[1]
        if timer.expiretime <= clock() then
            tbremove(timers,1)
            if not timer.remove then
                local ok, err = xpcall(timer.fn, traceback, timer.myargs)
                if not ok then
                    print("timer error:", err)
                end
            end
        else
            break
        end
    end
end

return M