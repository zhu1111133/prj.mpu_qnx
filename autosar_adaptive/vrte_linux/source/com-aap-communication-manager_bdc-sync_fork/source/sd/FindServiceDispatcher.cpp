#include "sd/FindServiceDispatcher.hpp"

#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

FindServiceDispatcher::FindServiceDispatcher() : queue_(), thread_(), signal_(0, false), stop_(false)
{
}

FindServiceDispatcher::~FindServiceDispatcher()
{
    stop();
}

void FindServiceDispatcher::addFindServiceHandler(FindServiceHandle findServiceHandle,
                                                  const FindServiceHandler& findServiceHandler)
{
    std::lock_guard<std::recursive_mutex> lk(handlersMutex_);
    findServiceHandlers_.emplace(std::piecewise_construct,
                                 std::forward_as_tuple(findServiceHandle),
                                 std::forward_as_tuple(FindServiceHandlerEntry{findServiceHandler}));
}

void FindServiceDispatcher::addFindServiceInvocation(ServiceHandleContainer& availableServiceHandles,
                                                     FindServiceHandle findServiceHandle)
{
    // Override a pending request, if there is one.
    // This way we don't call the findServiceHandlers with outdated information
    bool overridden = false;
    {
        std::lock_guard<std::mutex> lk(queueMutex_);
        for (auto& item : queue_)
        {
            if (item.findServiceHandle == findServiceHandle)
            {
                item.availableServiceHandles = std::move(availableServiceHandles);
                overridden                   = true;
                break;
            }
        }
        if (!overridden)
        {
            queue_.emplace_back(availableServiceHandles, findServiceHandle);
        }
    }
    availableServiceHandles.clear();
    if (!overridden)
    {
        signal_.post();
    }
}

bool FindServiceDispatcher::removeFindServiceHandler(FindServiceHandle findServiceHandle)
{
    std::lock_guard<std::recursive_mutex> lk(handlersMutex_);
    auto findServiceHandler = findServiceHandlers_.find(findServiceHandle);
    if (findServiceHandler != findServiceHandlers_.end())
    {
        if (!findServiceHandler->second.running)
        {
            findServiceHandlers_.erase(findServiceHandler);
        }
        else
        {
            findServiceHandler->second.pendingRemoval = true;
        }
        return true;
        // TODO: Check and remove all pending invocations now
        // We also need to make sure the main loop can handle empty queues
    }
    else
    {
        return false;
    }
}

void FindServiceDispatcher::main()
{
    do
    {
        signal_.wait();
        if (stop_)
        {
            break;
        }
        // Get the next invocation data
        HandlerInvocation handlerInvocation;
        {
            std::lock_guard<std::mutex> lk(queueMutex_);
            handlerInvocation = std::move(queue_.front());
            queue_.pop_front();
        }
        // Call the FindServiceHandler
        {
            std::unique_lock<std::recursive_mutex> lk(handlersMutex_);
            auto findServiceHandler = findServiceHandlers_.find(handlerInvocation.findServiceHandle);
            if (findServiceHandler != findServiceHandlers_.end())
            {
                findServiceHandler->second.running = true;
                lk.unlock();

                // Call the findServiceHandler
                findServiceHandler->second.findServiceHandler(std::move(handlerInvocation.availableServiceHandles),
                                                              handlerInvocation.findServiceHandle);
                lk.lock();
                findServiceHandler->second.running = false;

                if (findServiceHandler->second.pendingRemoval)
                {
                    findServiceHandlers_.erase(findServiceHandler);
                }
            }
            else
            {
                Logger::GetInstance().LogError() << "Received FindServiceNotification with invalid findServiceHandle.";
            }
        }
    } while (true);
}

void FindServiceDispatcher::start()
{
    stop_ = false;
    thread_.reset(new std::thread{&FindServiceDispatcher::main, this});
}

void FindServiceDispatcher::stop()
{
    if (thread_)
    {
        stop_ = true;
        signal_.post();
        thread_->join();
        thread_.reset();
    }
}

} // namespace sd
} // namespace com
