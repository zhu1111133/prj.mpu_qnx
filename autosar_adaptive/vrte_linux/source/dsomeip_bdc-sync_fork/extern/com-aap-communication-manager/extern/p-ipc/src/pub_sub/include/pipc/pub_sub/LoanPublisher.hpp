/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_LOANPUBLISHER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHER_HPP

#include "LoanPublisherBase.hpp"
#include "pipc/loan/AdjustStride.hpp"
#include "pipc/loan/SamplePool.hpp"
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
template<typename T, size_t NSubscribers = PIPC_MAX_USERS_PER_PROVIDER, size_t MaxLoans = PIPC_MAX_CONCURRENT_PUBLISHER_MSGS, typename PtmpLayer = LoanPublisherPtmpLayer<MaxLoans>>
class LoanPublisher : public internal::LoanPublisherBase<NSubscribers, MaxLoans, PtmpLayer>
{
protected:
    using BaseClass  = internal::LoanPublisherBase<NSubscribers, MaxLoans, PtmpLayer>;
    using SamplePtr  = loan::SamplePtr<T>;
    using SamplePool = loan::SamplePool<T, MaxLoans>;

public:
    using Mutex = typename BaseClass::Mutex;

    /** @brief Constructor without explicit stride. */
    LoanPublisher(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : LoanPublisher(providerId, runtime, loan::calcStride<T>())
    {
    }

    /** @brief Constructor with explicit stride. */
    LoanPublisher(session::ProviderId providerId, rte::IRuntime& runtime, size_t stride)
        : BaseClass(providerId, runtime), samplePool_(providerId.toString(), stride)
    {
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
    void init(bool standalone) override
    {
        if (standalone)
        {
            samplePool_.create(0644);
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
    inline void send(const T& value)
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        send(value, utils::NoLock{});
    }

    /**
     * @brief Send data to all subscribers.
     *
     * Variant without locking the mutex.
     *
     * @todo
     * Return an error if allocation has failed.
     */
    inline void send(const T& value, utils::NoLock)
    {
        auto samplePtr = allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            PIPC_LOG_ERROR() << "Publisher: Sample allocation failed during send." << std::endl;
            return;
        }
        *samplePtr = value;
        send(std::move(samplePtr), utils::NoLock{});
    }

    /**
     * @brief Send pre-allocated data to all subscribers.
     */
    inline void send(SamplePtr&& samplePtr)
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        send(std::move(samplePtr), utils::NoLock{});
    }

    /**
     * @brief Send pre-allocated data to all subscribers.
     *
     * Variant without locking the mutex.
     */
    inline void send(SamplePtr&& samplePtr, utils::NoLock)
    {
        this->getAppLayer().sendData(this->endpoint_, samplePtr, this->isOffering());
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
