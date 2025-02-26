//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#include "sd/FindServiceDispatcher.hpp"

#include "com/Types.hpp"
#include "utils/Logger.hpp"

#include <tuple>

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

FindServiceDispatcher::FindServiceDispatcher() : signal_(0, false), stop_(false)
{
}

FindServiceDispatcher::~FindServiceDispatcher()
{
    stop();
}

// clang-format off
/* RULECHECKER_comment(2, 8, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
void FindServiceDispatcher::addFindServiceHandler(FindServiceDispatcherId dispatcherId,
                                                  const FindServiceHandler& findServiceHandler)
{
    std::lock_guard<std::recursive_mutex> lk(handlersMutex_);
    static_cast<void>(findServiceHandlers_.emplace(std::piecewise_construct,
                                                   std::forward_as_tuple(dispatcherId),
                                                   std::forward_as_tuple(FindServiceHandlerEntry{findServiceHandler})));
}

// clang-format off
/* RULECHECKER_comment(2, 28, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
void FindServiceDispatcher::addFindServiceInvocation(ServiceHandleContainer& availableServiceHandles,
                                                     FindServiceDispatcherId dispatcherId)
{
    // Override a pending request, if there is one.
    // This way we don't call the findServiceHandlers with outdated information
    bool overridden{false};
    {
        std::lock_guard<std::mutex> lk(queueMutex_);
        for (auto& item : queue_)
        {
            if (item.dispatcherId_ == dispatcherId)
            {
                item.availableServiceHandles = std::move(availableServiceHandles);
                overridden                   = true;
                break;
            }
        }
        if (!overridden)
        {
            queue_.emplace_back(availableServiceHandles, dispatcherId);
        }
    }
    availableServiceHandles.clear();
    if (!overridden)
    {
        signal_.post();
    }
}

// clang-format off
/* RULECHECKER_comment(2, 24, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
bool FindServiceDispatcher::removeFindServiceHandler(FindServiceDispatcherId dispatcherId)
{
    std::lock_guard<std::recursive_mutex> lk(handlersMutex_);
    auto findServiceHandler{findServiceHandlers_.find(dispatcherId)};
    if (findServiceHandler != findServiceHandlers_.end())
    {
        if (!findServiceHandler->second.running)
        {
            static_cast<void>(findServiceHandlers_.erase(findServiceHandler));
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
// clang-format off
/* RULECHECKER_comment(2, 46, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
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
            auto findServiceHandler{findServiceHandlers_.find(handlerInvocation.dispatcherId_)};
            if (findServiceHandler != findServiceHandlers_.end())
            {
                findServiceHandler->second.running = true;
                lk.unlock();

                // Call the findServiceHandler
                findServiceHandler->second
                    .findServiceHandler(std::move(handlerInvocation.availableServiceHandles),
                                        // TODO: This may be incomplete in case of multi binding
                                        ara::com::FindServiceHandle{handlerInvocation.dispatcherId_.binding_,
                                                                    static_cast<uint16_t>(handlerInvocation.dispatcherId_.handleId_)});
                lk.lock();
                findServiceHandler->second.running = false;

                if (findServiceHandler->second.pendingRemoval)
                {
                    static_cast<void>(findServiceHandlers_.erase(handlerInvocation.dispatcherId_));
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
    stop_   = false;
    thread_ = std::make_unique<std::thread>(&FindServiceDispatcher::main, this);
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
