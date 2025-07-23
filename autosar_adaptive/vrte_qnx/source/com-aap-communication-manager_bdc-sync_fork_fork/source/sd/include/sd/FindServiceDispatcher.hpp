//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_FIND_SERVICE_DISPATCHER_HPP
#define COM_SD_FIND_SERVICE_DISPATCHER_HPP

#include "ara/core/map.h"
#include "com/Types.hpp"
#include "pipc/utils/FastSemaphore.hpp"
#include "sd/IRuntime.hpp"

#include <cstdint>
#include <thread>

namespace com
{
namespace sd
{
/** @brief Struct used as an Id in the FindServiceDispatcher. */
struct FindServiceDispatcherId
{
public:
    /** @brief Operator< so that this struct can be used as a key in binary tree maps. */
    // clang-format off
    /* RULECHECKER_comment(2, 12, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool operator<(FindServiceDispatcherId other) const
    {
        if (binding_ < other.binding_)
        {
            return true;
        }
        else if (binding_ == other.binding_)
        {
            return handleId_ < other.handleId_;
        }
        return false;
    }

    /** @brief Operator equals. */
    // clang-format off
    /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool operator==(FindServiceDispatcherId other) const
    {
        return (binding_ == other.binding_) && (handleId_ == other.handleId_);
    }

    /** @brief Binding. */
    NetworkBindingEnum binding_;
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    /** @brief Id. */
    FindServiceId handleId_;
};

/**
 * @brief A FindServiceDispatcher to asynchronously process FindServiceHandler callbacks.
 *
 * The FindServiceDispatcher consists of a queue with service availability updates and a thread consuming the data.
 * The thread is triggered by semaphore.
 */
class FindServiceDispatcher final
{
public:
    /** @brief Constructor. */
    FindServiceDispatcher();

    /** @brief Copy constructor not allowed. */
    FindServiceDispatcher(const FindServiceDispatcher&) = delete;

    /** @brief Move constructor not allowed. */
    FindServiceDispatcher(FindServiceDispatcher&&) = delete;

    /** @brief Destructor. */
    ~FindServiceDispatcher();

    /** @brief Copy assignment operator not allowed. */
    FindServiceDispatcher& operator=(const FindServiceDispatcher&) = delete;

    /** @brief Move assignment operator not allowed. */
    FindServiceDispatcher& operator=(FindServiceDispatcher&&) = delete;

    /** @brief Start the dispatcher thread. */
    void start();

    /** @brief Stop the dispatcher thread. */
    void stop();

    /** @brief Add a FindServiceHandler to the dispatcher. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    void addFindServiceHandler(FindServiceDispatcherId dispatcherId, const FindServiceHandler& findServiceHandler);

    /**
     * @brief Add a FindServiceNotification to the dispatcher.
     *
     * This function consumes the given availableInstanceIds and resets the container.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    void addFindServiceInvocation(ServiceHandleContainer& availableServiceHandles, FindServiceDispatcherId dispatcherId);

    /** @brief Remove a FindServiceHandle from the dispatcher. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool removeFindServiceHandler(FindServiceDispatcherId dispatcherId);

private:
    /** @brief Element for one handler invocation. */
    struct HandlerInvocation
    {
        /** @brief Default constructor. */
        HandlerInvocation() = default;

        /** @brief Constructor for emplace semantics. */
        // clang-format off
        /* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        HandlerInvocation(ServiceHandleContainer& availableServiceHandles, FindServiceDispatcherId dispatcherId)
            : availableServiceHandles(std::move(availableServiceHandles)), dispatcherId_(dispatcherId)
        {
        }

        /** @brief The list of available serviceHandles. */
        ServiceHandleContainer availableServiceHandles{};
        /**
         * @brief The find service dispatcher id.
         */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        FindServiceDispatcherId dispatcherId_{};
    };

    /** @brief A findServiceHandler including a reference counter. */
    struct FindServiceHandlerEntry
    {
        /** @brief Constructor. */

        FindServiceHandlerEntry(const FindServiceHandler& handler)
            : findServiceHandler(handler), running(false), pendingRemoval(false)
        {
        }

        /** @brief The actual FindServiceHandler to be tracked. */
        FindServiceHandler findServiceHandler;
        /** @brief Flag indicating a running FindServiceHandler. */
        bool running;
        /**
         * @brief Flag indicating that the FindServiceHandler shall be removed.
         *
         * This is required if the handler is running during removal.
         */
        bool pendingRemoval;
    };

    /** @brief Main function of the dispatcher thread. */
    void main();

    /** @brief Map of all active findServiceHandlers. */
    ara::core::Map<FindServiceDispatcherId, FindServiceHandlerEntry> findServiceHandlers_{};
    /** @brief Mutex for accessing findServiceHandlers_. */
    std::recursive_mutex handlersMutex_{};
    /** @brief The queue of handler invocations. */
    std::deque<HandlerInvocation> queue_{};
    /** @brief The mutex for accessing the data queue. */
    std::mutex queueMutex_{};
    /** @brief Thread consuming the commands. */
    std::unique_ptr<std::thread> thread_{};
    /** @brief Semaphore to signal the thread. */
    pipc::utils::FastSemaphore signal_;
    /** @brief Stop flag for joining the thread. */
    bool stop_;
};

} // namespace sd
} // namespace com

#endif // COM_SD_FIND_SERVICE_DISPATCHER_HPP
