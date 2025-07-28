//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_DDS_FIELD_SUBSCRIBER_HPP
#define COM_BINDING_DDS_FIELD_SUBSCRIBER_HPP

#include "ara/com/IProxyEvent.hpp"
#include "ara/com/IProxyField.hpp"
#include "ara/com/IProxyMethod.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_dds
{
/**
 * \brief Generic FieldSubscriber class
 *
 * The Field is a composition of 3 existing classes:
 * - A Notifier Event
 * - A Getter Method
 * - A Setter Method
 *
 * This is a generic class, which handles redirection of method calls
 * to the underlying members. It cannot exist on its own, as it has no concrete
 * binding implementation. Binding implementations have to derive from this class
 * and provide an appropriate constructor to inject the desired transport classes.
 *
 * \remark Dummmy function
 */
template<typename FieldType_T>
class FieldSubscriber : public ara::com::IProxyField<FieldType_T>
{
public:
    /** \brief Declarations for readability and forwarding to inherited classes */
    using FieldType   = FieldType_T;
    using IProxyField = ara::com::IProxyField<FieldType>;
    using typename IProxyField::ComErrc;
    using typename IProxyField::SamplePointer;
    using typename IProxyField::SMState;
    using typename IProxyField::SubscriptionState;
    using typename ara::com::IProxyEvent<FieldType>::GetSampleReturnCode;
    template<typename T>
    using UniquePtr    = ara::com::UniquePtr<T>;
    using NotifierType = ara::com::IProxyEvent<FieldType>;
    using GetterType   = ara::com::IProxyMethod<FieldType>;
    // TODO: Make setter input 'const FieldType&'
    using SetterType = ara::com::IProxyMethod<FieldType, FieldType>;

    using NotifierUniquePtr = UniquePtr<NotifierType>;
    using GetterUniquePtr   = UniquePtr<GetterType>;
    using SetterUniquePtr   = UniquePtr<SetterType>;

    void init() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber deinitialized.";
    }

    /** \brief Redirection to the notifier's \see GetSubScriptionState(). */
    SubscriptionState GetSubscriptionState() const override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber is used and fields are not supported for the DDS-deployment.";
        return SubscriptionState::kNotSubscribed;
    }

    /** \brief Redirection to the notifier's \see Subscribe(). */
    ara::core::Result<void> Subscribe(size_t maxSampleCount) override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber Subscribe.";
        (void)maxSampleCount;
        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
    }

    /** \brief Redirection to the notifier's \see Unsubscribe(). */
    void Unsubscribe() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber Unsubscribe.";
    }

    /** \brief Redirection to the notifier's \see SetSubscriptionStateChangeHandler(). */
    ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler) override
    {
        (void)handler;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber SetSubscriptionStateChangeHandler.";
        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
    }

    /** \brief Redirection to the notifier's \see UnsetSubscriptionStateChangeHandler(). */
    void UnsetSubscriptionStateChangeHandler() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber UnsetSubscriptionStateChangeHandler.";

    }

    /** \brief Redirection to the notifier's \see SetReceiveHandler(). */
    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler) override
    {
        (void)handler;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber SetReceiveHandler.";
        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
    }

    /** \brief Redirection to the notifier's \see UnsetReceiveHandler(). */
    ara::core::Result<void> UnsetReceiveHandler() override
    {
        return ara::core::Result<void>::FromError(ComErrc::kUnsetFailure);
    }

    /** \brief Redirection to the notifier's \see GetFreeSampleCount(). */
    std::size_t GetFreeSampleCount() const override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber is used and fields are not supported for the DDS-deployment";
        return 0U;
    }

    /** \brief Redirection to the notifier's \see GetE2EStateMachineState(). */
    SMState GetE2EStateMachineState() const override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber GetE2EStateMachineState.";
        return SMState::kStateMDisabled;
    }

    /** \brief Redirection to the getter's \see Get(). */
    ara::core::Future<FieldType> Get() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber is used and fields "
                                <<"are not supported for the DDS-deployment appropriate error in the returned future(network binding error).";
    
        ara::core::Promise<FieldType> promise;
        promise.SetError(ComErrc::kNetworkBindingFailure);
        return std::move(promise.get_future());
    }

    /** \brief Redirection to the sgetter's \see Set(). */
    ara::core::Future<FieldType> Set(const FieldType& value) override
    {
        (void)value;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber is used and fields "
                                <<"are not supported for the DDS-deployment appropriate error in the returned future(network binding error).";
        ara::core::Promise<FieldType> promise;
        promise.SetError(ComErrc::kNetworkBindingFailure);
        return promise.get_future();
    }

protected:
    /** \brief Default constructor for derived classes */
    FieldSubscriber() = default;

    /** \brief Constructor for unit testing */
    FieldSubscriber(NotifierUniquePtr&& _notifier, GetterUniquePtr&& _getter, SetterUniquePtr&& _setter)
        : notifier(std::move(_notifier)), getter(std::move(_getter)), setter(std::move(_setter))
    {
    }

    /** \brief Redirection to the notifier's \see GetSample() */
    ara::core::Result<SamplePointer, GetSampleReturnCode> GetSample(bool isFirstCall) override
    {
        (void)isFirstCall;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber GetSample.";
        return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kSerializerError);
    }

    /** \brief Redirection to the notifier's \see isGrantDenied() */
    bool isGrantDenied() const override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldSubscriber isGrantDenied.";
        return false;
    }

    NotifierUniquePtr notifier{}; ///< The notifier event
    GetterUniquePtr getter{};     ///< The getter method
    SetterUniquePtr setter{};     ///< The setter method
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_DDS_FIELD_SUBSCRIBER_HPP
