/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "binding/MethodQueue.hpp"

#include "ara/com/com_error_domain.h"

namespace com
{
namespace binding
{
MethodQueue::MethodQueue(Mode mode)
{
    if (mode <= Mode::kEventSingleThread)
    {
        mode_ = mode;
    }
    else
    {
        ara::com::ComErrorDomain().ThrowAsException(MakeErrorCode(ComErrc::kWrongMethodCallProcessingMode));
    }
}

MethodQueue::~MethodQueue()
{
    // Make sure the thread pool is stopped before the command queue gets destroyed.
    stop();
}

void MethodQueue::start()
{
    if (mode_ == ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
        threadPool_.start(1UL);
    }
    else if (mode_ == ara::com::MethodCallProcessingMode::kEvent)
    {
        unsigned int n = std::thread::hardware_concurrency();
        threadPool_.start(n);
    }

    if (mode_ != ara::com::MethodCallProcessingMode::kPoll)
    {
        std::function<bool()> callback = std::bind(&MethodQueue::processNextMethodCall, this);
        threadPool_.registerCallback(callback);
    }
}

void MethodQueue::stop()
{
    threadPool_.stop();
}

bool MethodQueue::processNextMethodCall()
{
    std::unique_lock<std::mutex> lk(queueMutex_);

    if (commandQueue_.empty())
    {
        lk.unlock();
        invokeE2EErrorHandler(ara::com::e2e::E2EErrc::kNoNewData, 0U, 0U);
        return false;
    }

    auto command = std::move(commandQueue_.front());
    commandQueue_.pop();
    lk.unlock();

    command();

    lk.lock();
    bool queueEmpty = commandQueue_.empty();
    return !queueEmpty;
}

Future<bool> MethodQueue::ProcessNextMethodCall()
{
    Promise<bool> promise;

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

void MethodQueue::addMethodInvocation(Command cmd)
{
    std::unique_lock<std::mutex> lk(queueMutex_);

    //commandQueue_.emplace(cmd);
    commandQueue_.emplace(std::forward<Command>(cmd));


    if (mode_ == ara::com::MethodCallProcessingMode::kEventSingleThread
        || mode_ == ara::com::MethodCallProcessingMode::kEvent)
    {
        threadPool_.notify();
    }
}

void MethodQueue::setE2EErrorHandler(const E2EErrorHandler& handler)
{
    e2eErrorHandler_ = handler;
}

void MethodQueue::invokeE2EErrorHandler(ara::com::e2e::E2EErrorCode errorCode,
                                        ara::com::e2e::DataID dataID,
                                        ara::com::e2e::MessageCounter messageCounter)
{
    if (e2eErrorHandler_)
    {
        e2eErrorHandler_(errorCode, dataID, messageCounter);
    }
}

} // namespace binding
} // namespace com
