//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_LOANPUBLISHER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHER_HPP

#include "LoanPublisherBase.hpp"
#include "LoanPublisherPtpLayer.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/AdjustSampleSlots.hpp"
#include "pipc/loan/AdjustStride.hpp"
#include "pipc/loan/SamplePool.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/protocol/Layer.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief Publisher for data of type T.
 *
 * @todo
 * Error handling for send functions.
 *
 * @todo
 * Best way to handle registration at MsgDispatcher vs. ProviderId registration?
 */
template<typename T,
         size_t NSubscribers = PIPC_MAX_USERS_PER_PROVIDER,
         size_t MaxLoans     = PIPC_MAX_CONCURRENT_PUBLISHER_MSGS,
         typename PtmpLayer  = LoanPublisherPtmpLayer<MaxLoans>,
         typename PtpLayer   = LoanPublisherPtpLayer>
class LoanPublisher : public internal::LoanPublisherBase<NSubscribers, PtmpLayer, PtpLayer>
{
protected:
    using BaseClass  = internal::LoanPublisherBase<NSubscribers, PtmpLayer, PtpLayer>;
    using SamplePtr  = loan::SamplePtr<T>;
    using SamplePool = loan::SamplePool<T, MaxLoans>;

public:
    using Mutex = typename BaseClass::Mutex;

    /** @brief Constructor without explicit sampleSize. */
    LoanPublisher(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : LoanPublisher(providerId, runtime, loan::calcStride<T>())
    {
    }

    /** @brief Constructor with explicit sampleSize. */
    LoanPublisher(session::ProviderId providerId, rte::IRuntime& runtime, size_t sampleSize)
        : LoanPublisher(providerId, runtime, loan::ServerConfiguration{sampleSize, MaxLoans})
    {
    }

    /** @brief Constructor with explicit server configuration */
    LoanPublisher(session::ProviderId providerId, rte::IRuntime& runtime, loan::ServerConfiguration serverConfiguration)
        : BaseClass(providerId, runtime),
          samplePool_(static_cast<pipc::utils::StringView>(providerId.toString()),
                      loan::adjustSampleSlots(serverConfiguration.sampleSlots, MaxLoans),
                      serverConfiguration.sampleSize)
    {
        this->getAppLayer().getCreditor().init(loan::adjustSampleSlots(serverConfiguration.sampleSlots, MaxLoans));
    }

    /**
     * @brief Initialize the publisher.
     *
     * For standalone Publishers, we create the Sample Pool.
     * For other cases (e.g. Publishers with SD), we need a post-construction initialization step to
     * open the SamplePool after it has been created by the SD server.
     *
     * @todo
     * As always, error reporting...
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in base class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void init(bool standalone) override
    {
        if (standalone)
        {
            samplePool_.create(0644U);
        }
        else
        {
            samplePool_.open();
        }
        BaseClass::init(standalone);
    }

    /**
     * @brief Send data to all subscribers.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline ReturnCode send(const T& value)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on    
        return send(value, utils::NoLock{});
    }

    /**
     * @brief Send data to all subscribers.
     *
     * Variant without locking the mutex.
     *
     * @todo
     * Return an error if allocation has failed.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline ReturnCode send(const T& value, utils::NoLock)
    {
        auto samplePtr = allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Publisher: Sample allocation failed during send." ;
            // clang-format on
            return ReturnCode::kMaxSamplesReached;
        }
        *samplePtr = value;
        return send(std::move(samplePtr), utils::NoLock{});
    }

    /**
     * @brief Send pre-allocated data to all subscribers.
     */
    inline ReturnCode send(SamplePtr&& samplePtr)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on     
        return send(std::move(samplePtr), utils::NoLock{});
    }

    /**
     * @brief Send pre-allocated data to all subscribers.
     *
     * Variant without locking the mutex.
     */
    inline ReturnCode send(SamplePtr&& samplePtr, utils::NoLock)
    {
        return this->getAppLayer().sendData(this->endpoint_, samplePtr, this->isOffering());
    }

    /** @brief Allocate a sample for the user. */
    constexpr SamplePtr allocate()
    {
        return (samplePool_.allocate());
    }

    /** @brief Get the Segment Size. */
    size_t getSegmentSize() const override
    {
        return samplePool_.capacity();
    }

    /** @brief Check if sample pool still has free samples. */
    inline bool hasFreeSamples() const
    {
        return samplePool_.size() != 0UL;
    }

private:
    /** @brief The samples in shared memory. */
    SamplePool samplePool_;
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANPUBLISHER_HPP
