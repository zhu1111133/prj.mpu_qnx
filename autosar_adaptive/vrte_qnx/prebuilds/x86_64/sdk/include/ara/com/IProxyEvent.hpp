//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IProxyEvent.hpp
/// @brief     Interface class for proxy events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_IPROXY_EVENT_HPP
#define ARA_COM_IPROXY_EVENT_HPP

#include "ara/com/com_error_domain.h"
#include "ara/com/e2e/e2e_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/result.h"

/**
 * \brief Forward declaration to make FieldSubscriber a friend class of IProxyEvent.
 *
 * \remark FieldSubscriber needs access to GetSample() of this interface,
 * because it needs to redirect the method call to the notifier implementation.
 */
namespace com
{
namespace binding
{
template<typename FieldType_T>
class FieldSubscriber;

} // namespace binding
} // namespace com

namespace ara
{
namespace com
{
/** \brief Forward declaration to make ProxyEvent a friend class of IProxyEvent. */
template<typename SampleType_T>
class ProxyEvent;

/**
 * \brief Template interface for all proxy-side events used in ara::com
 *
 * This class is used as an interface for proxy events used in ara::com.
 * It provides all public interfaces as defined by AR.
 *
 * \remark Although an interface should not contain any implementations, the implementation of
 * \see GetNewSamples() has to be be included in the interface, as a templated method is required per AR spec.
 * This implementation is written in a generic manner, sub-classes must only provide an implementation for
 * the referenced method \see GetSample().
 */
// TODO: Check whether we require the additional method 'const ara::com::e2e::Result GetResult() const;', see SWS_CM_EXT_90424
template<typename SampleType_T>
class IProxyEvent
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using SampleType        = SampleType_T;
    using SamplePointer     = SamplePtr<const SampleType>;
    using ComErrc           = ara::com::ComErrc;
    using SubscriptionState = ara::com::SubscriptionState;
    using SMState           = ara::com::e2e::SMState;

    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - proxy event is a specialization class of the proxy which handles the events, where the main methods
    //   of the proxy are needed
    // - the same for field subscriber: the usage of the main methods is involved, therefore there is the need
    //   of accessing them from here, so friend declaration is needed as the data is encapsulated.
    //
    // clang-format on

    /** \brief ProxyEvent needs to access protected methods */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed to access the protected methods of the ProxyEvent.", true)
    // clang-format on
    friend class ProxyEvent<SampleType>;

    /** \brief FieldSubscriber needs to access protected methods */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed to access the protected methods of the FieldSubscriber.", true)
    // clang-format on
    friend class ::com::binding::FieldSubscriber<SampleType>;

    IProxyEvent() = default;

    /** \brief No copy operations allowed */
    IProxyEvent(const IProxyEvent&) = delete;
    IProxyEvent& operator=(const IProxyEvent&) = delete;

    /** \brief No move operations allowed */
    IProxyEvent(const IProxyEvent&&) = delete;
    IProxyEvent& operator=(const IProxyEvent&&) = delete;

    virtual ~IProxyEvent() = default;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * \brief Query current subscription state.
     * \return Current state of the subscription.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00316]}
     */
    virtual SubscriptionState GetSubscriptionState() const = 0;

    /**
     * \brief Start the subscription to the event.
     *
     * The Communication Management will try to subscribe and
     * re-subscribe until \see Unsubscribe() is called explicitly. The function
     * returns immediately, error handling is dealt internally.
     * An optional notification mechanism can be set up via
     * \see SetSubscriptionStateChangeHandler().
     *
     * \param[in] maxSampleCount The maximum no. of samples that can be allocated
     *   at a point in time
     *
     * \remark
     * @ID{[SWS_CM_EXT_00141_1]}
     * @ID{[SWS_CM_EXT_00700]}
     */
    virtual ara::core::Result<void> Subscribe(std::size_t maxSampleCount) = 0;

    /**
     * \brief Unsubscribe from the event.
     *
     * \return If the Event is not subscribed to at the time of the call, Unsubscribe() shall return
     * silently without any action.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00151]}
     * */
    virtual void Unsubscribe() = 0;

    /**
     * \brief Registration of a subscription state handler.
     *
     * The handler gets called as soon as the subscription
     * state of this event has changed. If multiple changes of
     * the subscription state take place during the runtime of a previous call
     * to a handler, it will get called with the last/effectice state the next time.
     * Handler may be overwritten during runtime.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00333]}
     */
    virtual ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler)
        = 0;

    /**
     * \brief Remove handler set by \see SetSubscriptionStateChangeHandler().
     *
     * Gives the possibility to unset the subscription state change handler.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00334]}
     */
    virtual void UnsetSubscriptionStateChangeHandler() = 0;

    /**
     * \brief Register a receive handler for the event.
     *
     * The registered handler gets called asynchronously by the Communication
     * Management as soon as new event data arrives for that event.
     * If the user wants to have strict polling behaviour, where you decide when to
     * check for new data via Update() he should NOT register a handler.
     * Handler may be overwritten anytime during runtime.
     *
     * \remark The provided Handler needs not to be re-entrant since the Communication
     * Management implementation has to serialize calls to the handler: Handler
     * gets called once by the MW, when new events arrived since the last call
     * to Update(). When application calls Update() again in the context of the
     * receive handler, MW must - in case new events arrived in the meantime -
     * defer next call to receive handler until after the previous call to
     * receive handler has been completed.
     *
     * \return In case SetReceiveHandler() fails, ComErrc::kSetHandlerNotSet shall be
     * returned in the Result.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00181]}
     */
    virtual ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler) = 0;

    /**
     * \brief Remove handler set by \see SetReceiveHandler().
     *
     * To disable the triggering of the application upon receiving of an event inside the specific
     * Event class belonging to the specific ServiceProxy class an UnsetReceiveHandler method shall be
     * provided to allow for disabling of triggering the application.
     * \return In case UnsetReceiveHandler() fails, ComErrc::kUnsetFailure shall be returned in the Result.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00183_1]}
     */
    virtual ara::core::Result<void> UnsetReceiveHandler() = 0;

    /**
     * \brief Get new data from the Communication Management
     * buffers and provide it in callbacks to the given callable f.
     *
     * \param f
     * \parblock
     * Callback, which shall be called with new sample.
     *
     * This callable has to fulfill the signature
     * void(ara::com::SamplePtr<SampleType const>)
     * \endparblock
     *
     * \param maxNumberOfSamples
     * \parblock
     * Upper bound of samples to be fetched from middleware buffers.
     * Default value means "no restriction", i.e. all newly arrived samples
     * are fetched as long as there are free sample slots.
     * \endparblock
     *
     * \return Result, which contains the number of samples,
     * which have been fetched and presented to user via calls to f or an
     * ErrorCode in case of error (e.g. max samples exceeded)
     *
     * \remark
     * @ID{[SWS_CM_EXT_00701_1]}
     * @ID{[SWS_CM_EXT_00703_1]}
     * @ID{[SWS_CM_EXT_00704_1]}
     * @ID{[SWS_CM_EXT_00714]}
     */
    template<typename F>
    ara::core::Result<std::size_t> GetNewSamples(F&& f,
                                                 std::size_t maxNumberOfSamples = std::numeric_limits<std::size_t>::max())
    {
        if (this->isGrantDenied())
        {
            return ara::core::Result<std::size_t>::FromError(MakeErrorCode(ComErrc::kGrantEnforcementError));
        }

        // The event is not subscribed. Situation currently not exactly specified in AUTOSAR,
        // as there is no info on how many samples the event has committed to.
        if (this->GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
        {
            return ara::core::Result<std::size_t>::FromError(MakeErrorCode(ComErrc::kServiceNotAvailable));
        }

        std::size_t samplesRead{0u};
        ara::core::Result<std::size_t> result{ara::core::Result<std::size_t>::FromValue(samplesRead)};
        while (samplesRead < maxNumberOfSamples)
        {
            ara::core::Result<SamplePointer, GetSampleReturnCode> sample{GetSample((0UL == samplesRead))};
            // Check if we have received a SamplePtr
            if (sample.HasValue())
            {
                f(std::move(sample).Value());
                samplesRead++;
            }
            // No sample received.
            else
            {
                switch (sample.Error())
                {
                case GetSampleReturnCode::kNoSample:
                    // No new sample available. No need to continue.
                    // If it was first sample, E2E state machine was updated.
                    result = ara::core::Result<std::size_t>::FromValue(samplesRead);
                    break;
                case GetSampleReturnCode::kMaxSamplesReached:
                    // Distinguish between reading out some samples before reaching MaxSamples,
                    // or having read no sample at all, following SWS_CM_EXT_00703_1 for normal behavior.
                    // The spec is not 100% clear, SWS_CM_EXT_00704_1 could be interpreted such
                    // that an error is returned immediately.
                    if (samplesRead > 0UL)
                    {
                        // We have read some samples but we reached the Subscribe max samples. Return the amount read so far.
                        result = ara::core::Result<std::size_t>::FromValue(samplesRead);
                    }
                    else
                    {
                        // No samples were read so we can return error
                        result = ara::core::Result<std::size_t>::FromError(MakeErrorCode(ComErrc::kMaxSamplesExceeded));
                    }
                    break;
                // All of these cases are severe functional or configuration errors.
                // Thus, it is better to break.
                case GetSampleReturnCode::kIpcTransportError:
                case GetSampleReturnCode::kSomeIpHeaderBroken:
                case GetSampleReturnCode::kE2EError:
                    result = ara::core::Result<std::size_t>::FromError(MakeErrorCode(ComErrc::kCommunicationStackError));
                    break;
                case GetSampleReturnCode::kSerializerError:
                default:
                    result = ara::core::Result<std::size_t>::FromError(MakeErrorCode(ComErrc::kNetworkBindingFailure));
                    break;
                }
                // we detected a error and have to immediately return the error to the user. Otherwise an error might be
                // overwritten by a success.
                break;
            }
            result = ara::core::Result<std::size_t>::FromValue(samplesRead);
        }
        return result;
    }

    /**
     * \brief Get the number of currently free/available sample slots.
     *
     * \return number from 0 - N (N = count given in call to \see Subscribe())
     * or an ErrorCode in case of number of currently held samples
     * already exceeds the max number given in Subscribe().
     *
     * \remark
     * @ID{[SWS_CM_EXT_00705_1]}
     * @ID{[SWS_CM_EXT_00706_1]}
     * @ID{[SWS_CM_EXT_00707]}
     */
    virtual std::size_t GetFreeSampleCount() const = 0;

    /**
     * \brief Get the current state of the E2E State Machine
     *
     * The global SMState of the specific Event class was determined
     * by the last run of E2E_check function invoked during the last call of GetNewSamples.
     *
     * \return State of the E2E State Machine
     *
     * \remark
     * @ID{[SWS_CM_EXT_10475]}
     * @ID{[SWS_CM_EXT_90431_1]}
     */
    virtual SMState GetE2EStateMachineState() const = 0;

protected:
    /**
     * @brief This class holds all possible return codes of the internal GetSample() call.
     *
     * An alternative option is to use ComErrc directly.
     * However, this makes it difficult to differentiate "no sample" situations.
     */
    enum class GetSampleReturnCode : uint8_t
    {
        kNoSample,           ///< No sample available, even though you asked for.
        kMaxSamplesReached,  ///< More samples are held than what was requested
        kIpcTransportError,  ///< Error of the underlying IPC transport mechanism. Quite unlikely.
        kSerializerError,    ///< (De-)Serialization error. Sever configuration error.
        kSomeIpHeaderBroken, ///< Missmatch in received SOME/IP header. Very unlikely.
        kE2EError            ///< E2E check error (e.g. wrong crc, wrong length, wrong Data ID).
    };

    /**
     * \brief Fetch one sample
     *
     * \param isFirstCall First call to the function in one GetNewSamples call.
     * \return Either a SamplePointer or GetSampleReturnCode.
     */
    virtual ara::core::Result<SamplePointer, GetSampleReturnCode> GetSample(bool isFirstCall) = 0;

    /**
     * \brief Get IAM grant status
     *
     * \return True if grant is denied, false otherwise.
     */
    virtual bool isGrantDenied() const = 0;
};

} // namespace com
} // namespace ara

#endif // ARA_COM_IPROXY_EVENT_HPP
