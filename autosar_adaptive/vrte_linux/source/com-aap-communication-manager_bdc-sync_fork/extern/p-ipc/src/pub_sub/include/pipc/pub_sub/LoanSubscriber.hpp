/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_LOANSUBSCRIBER_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBER_HPP

#include "LoanSubscriberBase.hpp"
#include "pipc/loan/AdjustStride.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief LoanSubscriberBase for all subscribers with loan-restitute messaging.
 */
template<typename T>
class LoanSubscriber : public LoanSubscriberBase
{
    using BaseClass         = LoanSubscriberBase;
    using InternalSamplePtr = loan::LoanedSamplePtr<const utils::Placeholder>;

public:
    using SamplePtr = loan::LoanedSamplePtr<const T>;
    using BaseClass::BaseClass;

    /** @brief Constructor without explicit stride. */
    LoanSubscriber(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime, loan::calcStride<T>())
    {
    }

    /** @brief Constructor with explicit stride. */
    LoanSubscriber(session::ProviderId providerId, rte::IRuntime& runtime, size_t stride)
        : BaseClass(providerId, runtime, loan::adjustStride<T>(stride, "LoanSubscriber"))
    {
    }

    /**
     * @brief Receive a sample from the mailbox.
     *
     * @todo switch to ReturnCode when the mailbox queues are also using ReturnCode
     */
    bool tryReceive(SamplePtr& ptr)
    {
        std::lock_guard<Mutex> lock{mutex_};
        return tryReceive(ptr, utils::NoLock{});
    }

    /**
     * @brief Receive a sample from the mailbox.
     *
     * Variant without locking the mutex.
     *
     * @todo switch to ReturnCode when the mailbox queues are also using ReturnCode
     */
    bool tryReceive(SamplePtr& ptr, utils::NoLock)
    {
        InternalSamplePtr* tmp = reinterpret_cast<InternalSamplePtr*>(&ptr);
        auto ret               = this->getAppLayer().getMailbox().try_pop(*tmp);
        if (ret == ReturnCode::kOk)
        {
            return true;
        }
        return false;
    }

    /**
     * @brief Get the Mailbox Max Size.
     */
    constexpr size_t getMailboxMaxSize() const
    {
        return this->getAppLayer().getMailbox().capacity();
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBER_HPP
