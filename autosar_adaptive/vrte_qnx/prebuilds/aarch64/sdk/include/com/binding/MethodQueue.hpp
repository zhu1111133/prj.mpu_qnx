//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_METHODQUEUE_HPP
#define COM_BINDING_METHODQUEUE_HPP

#include "ara/com/e2e/types.h"
#include "com/Config.hpp"
#include "com/ErrorHandler.hpp"
#include "com/Types.hpp"
#include "pipc/Config.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"
#include "utils/FixedSizeQueue.hpp"
#include "utils/Logger.hpp"
#include "utils/ThreadPool.hpp"

#include <ara/core/pmr/self_managed_resource.h>

namespace com
{
namespace binding
{
/**
 * \brief Method Queue class.
 *
 * @tparam NMethods The number of methods defined in the service interface.
 *
 * This class is used in each Service Instance to handle requests (service method or field getter/setter calls) based on
 * the processing mode. The processing mode will be provided in the constructor of the MethodQueue
 */
template<size_t NMethods>
class MethodQueue final
{
public:
    using Logger = com::utils::Logger;
    using E2EErrorHandler
        = std::function<void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)>;
    using Command             = pipc::utils::Command<void(pipc::utils::Placeholder&)>;
    using Mode                = ara::com::MethodCallProcessingMode;
    using SelfManagedResource = std::shared_ptr<ara::core::pmr::self_managed_resource>;
    using PromiseAlloc        = ara::core::pmr::polymorphic_allocator<bool>;

    /**
     * @brief Constructor for a new method queue object.
     *
     * @param mode The method call processing mode.
     */
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "mode_ member is manually initialized in the constructor, because it can have multiple values, thus a default value is difficult to be established.", true_no_defect)
    MethodQueue(Mode mode) : threadPool_{}, commandQueue_{}, e2eErrorHandler_{}
    {
        // coverity[autosar_cpp14_m0_1_2_violation] This determination formula checks within the range of enum.
        if (mode <= Mode::kEventSingleThread)
        {
            mode_ = mode;
        }
        else
        {
            // this is just added to manually fix the astree warning (mode in this case is not initialized and throwing
            // an exception is not sufficient)
            mode_ = Mode::kInvalidEvent;
            ara::com::ComErrorDomain().ThrowAsException(MakeErrorCode(ComErrc::kWrongMethodCallProcessingMode));
        }
    };

    /** @brief Copy constructor not allowed. */
    MethodQueue(const MethodQueue&) = delete;

    /** @brief Move constructor not allowed. */
    MethodQueue(MethodQueue&&) = delete;

    /**
     * @brief Destructor.
     */
    ~MethodQueue()
    {
        // Make sure the thread pool is stopped before the command queue gets destroyed.
        stop();
    };

    /** @brief Copy assignment operator not allowed. */
    MethodQueue& operator=(const MethodQueue&) = delete;

    /** @brief Move assignment operator not allowed. */
    MethodQueue& operator=(MethodQueue&&) = delete;

    /**
     * @brief Start the method queue.
     *
     * @remark
     * This function is called once during initialization by
     * the generated code. Calling it twice is undefined behavior.
     */
    void start()
    {
        if (mode_ != ara::com::MethodCallProcessingMode::kPoll)
        {
            std::function<bool()> callback = std::bind(&MethodQueue::processNextMethodCall, this);
            threadPool_.registerCallback(callback);
        }
        if (mode_ == ara::com::MethodCallProcessingMode::kEventSingleThread)
        {
            threadPool_.start(1UL);
        }
        else if (mode_ == ara::com::MethodCallProcessingMode::kEvent)
        {
            std::size_t n{std::thread::hardware_concurrency()};
            threadPool_.start(n);
        }
    };

    /** @brief Stop the method queue. */
    void stop()
    {
        threadPool_.stop();
    };

    /**
     * @brief Function to add a method call in the method queue
     *
     */
    void addMethodInvocation(Command cmd)
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by unique_lock.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by unique_lock.
        std::unique_lock<std::mutex> lk(queueMutex_);

        ara::core::Result<void> result{commandQueue_.emplace(cmd)};

        if (!result.HasValue())
        {
            ErrorHandler::CriticalError("Could not add command.");
        }

        if ((mode_ == ara::com::MethodCallProcessingMode::kEventSingleThread)
            || (mode_ == ara::com::MethodCallProcessingMode::kEvent))
        {
            threadPool_.notify();
        }
    };

    /** @brief Return the mode the queue was instantiated with. */
    Mode getMethodMode() const
    {
        return mode_;
    }

    /**
     * @brief Function used to execute the next method call from the method queue.
     *
     * @return true , if at least one pending method call (method queue not empty) , false otherwise
     */
    Future<bool> ProcessNextMethodCall()
    {
        auto promiseRes = createPromise();
        if (!promiseRes.HasValue())
        {
            Logger::GetInstance().LogError() << "No more space to create a promise!";
            return ara::core::Future<bool>();
        }

        Promise<bool> promise = std::move(promiseRes).Value();

        if (mode_ == ara::com::MethodCallProcessingMode::kPoll)
        {
            promise.set_value(processNextMethodCall());
        }
        else
        {
            promise.SetError(ara::com::ComErrc::kWrongMethodCallProcessingMode);
        }

        return promise.get_future();
    }

    /**
     * @brief Function to register e2e error handler
     */
    void setE2EErrorHandler(const E2EErrorHandler& handler)
    {
        e2eErrorHandler_ = handler;
    };

    /**
     * @brief Function to invoke e2e error handler
     */
    void invokeE2EErrorHandler(ara::com::e2e::E2EErrorCode errorCode,
                               ara::com::e2e::DataID dataID,
                               ara::com::e2e::MessageCounter messageCounter) const
    {
        if (e2eErrorHandler_)
        {
            e2eErrorHandler_(errorCode, dataID, messageCounter);
        }
    };

private:
    /**
     * @brief Internal function to process the next method call.
     *
     * @return true , if at least one pending method call (method queue not empty) , false otherwise
     */
    bool processNextMethodCall()
    {
        std::unique_lock<std::mutex> lk(queueMutex_);

        if (commandQueue_.empty())
        {
            lk.unlock();
            invokeE2EErrorHandler(ara::com::e2e::E2EErrc::kNoNewData, 0U, 0U);
            return false;
        }

        auto command{std::move(commandQueue_.front())};
        commandQueue_.pop();
        lk.unlock();

        command();

        lk.lock();
        bool queueEmpty{commandQueue_.empty()};
        return !queueEmpty;
    }

    /**
     * @brief Create a Promise object
     */
    ara::core::Result<ara::core::Promise<bool>> createPromise()
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(promiseMutex_);
        if (promiseResource_->probe_allocation(requiredPromiseStorage_))
        {
            ara::core::Promise<bool> promise(std::allocator_arg, promiseAllocator_);
            return ara::core::Result<ara::core::Promise<bool>>::FromValue(std::move(promise));
        }
        else
        {
            return ara::core::Result<ara::core::Promise<bool>>::FromError(ara::com::ComErrc::kCommunicationStackError);
        }
    }

    /** @brief Mutex to protect concurrent promise creation. */
    std::mutex promiseMutex_{};
    /** @brief Required storage space to create a promise. */
    static constexpr size_t requiredPromiseStorage_{ara::core::pmr::get_size_of_promise_instance<bool>()};
    /** @brief Promise Memory resource. */
    SelfManagedResource promiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<bool, MAX_PROCESS_NEXT_METHOD_CALL_PROMISES>())};
    /** @brief Promise allocator. */
    PromiseAlloc promiseAllocator_{promiseResource_.get()};
    /** @brief internal thread-pool used to get threads for executing methods callbacks. */
    utils::ThreadPool threadPool_;
    /** @brief Queue used to store the incoming method calls. */
    com::utils::FixedSizeQueue<Command, (pipc::PIPC_MAX_PENDING_RPC_REQUESTS * NMethods)> commandQueue_;
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "std::mutex can not initialize with default initializer in c++17.", true_no_defect)
    /** @brief Mutex to protect access to the invocation queue. */
    std::mutex queueMutex_;
    /** @brief Error handler callback. */
    E2EErrorHandler e2eErrorHandler_;
    /** @brief The method call processing mode. */
    MethodCallProcessingMode mode_;
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_METHODQUEUE_HPP
