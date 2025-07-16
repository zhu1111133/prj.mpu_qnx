//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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

    /** @brief Constructor without explicit stride. */
    LoanSubscriber(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime, loan::calcStride<T>())
    {
    }

    /** @brief Constructor with explicit stride. */
    LoanSubscriber(session::ProviderId providerId, rte::IRuntime& runtime, size_t stride)
        : BaseClass(providerId, runtime, stride)
    {
    }

    /** @brief Constructor with explicit values for stride and no. of slots. */
    LoanSubscriber(session::ProviderId providerId,
                   rte::IRuntime& runtime,
                   const LoanSubscriberConfiguration& subscriberConfiguration)
        : BaseClass(providerId, runtime, subscriberConfiguration)
    {
    }

    /**
     * @brief Receive a sample from the mailbox.
     *
     * @todo switch to ReturnCode when the mailbox queues are also using ReturnCode
     */
    bool tryReceive(SamplePtr& ptr)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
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
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The method parameter 'ptr' has the type 'SmaplePtr' which stands for the type 'loan::LoanedSamplePtr<const T>'.
        The type 'InternalSamplePtr' stands for the type 'loan::LoanedSamplePtr<const utils::Placeholder>'. The class
        'LoanedSamplePtr' inherits from 'std::unique_ptr<T,...', so behind a LoanedSamplePtr there is a unitque_ptr
        containing the template type T. Since 'loan::LoanedSamplePtr<const T>' and 'loan::LoanedSamplePtr<const
        utils::Placeholder>' may differ from the referenced type, but not from the size of the address, Here, a
        reinterpret_cast can be inserted without problems. The type 'loan::LoanedSamplePtr<const utils::Placeholder>: is
        a more generic placeholder.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A specific sample pointer is converted into a generic sample pointer. See rationale.", true) */
        // clang-format on
        InternalSamplePtr* tmp = reinterpret_cast<InternalSamplePtr*>(&ptr);
        auto ret               = this->getAppLayer().getMailbox().try_pop(*tmp);
        if (ret == ReturnCode::kOk)
        {
            return true;
        }
        return false;
    }

    /**
     * @brief Get the Max SampleCount of the Subscription.
     */
    size_t getSubscriptionMaxSampleCount() const
    {
        return this->getAppLayer().maxSampleCount().get();
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBER_HPP
