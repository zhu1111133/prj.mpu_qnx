//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2020-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==================================================================================================
//
/// @file      FieldSubscriber.hpp
/// @brief     Generic implementation for a Field Subscriber
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================
#ifndef COM_BINDING_FIELD_SUBSCRIBER_HPP
#define COM_BINDING_FIELD_SUBSCRIBER_HPP

#include "ara/com/IProxyEvent.hpp"
#include "ara/com/IProxyField.hpp"
#include "ara/com/IProxyMethod.hpp"
#include "pipc/Config.hpp"
#include "utils/Logger.hpp"

#include <ara/core/pmr/self_managed_resource.h>

namespace com
{
namespace binding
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
 * \remark In the implementation we are not checking for null pointers
 * in the callbacks, because the callbacks are already deactivated by the
 * front-end class. This means they are uncallable and if they get called,
 * something is very wrong in our code and we should break.
 *
 * TODO: We can only do this if the FTL generator forwards the template arguments to the
 * Factory and then to the concrete constructor.
 * Disable if(pointer) later.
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
    using Logger     = com::utils::Logger;

    using NotifierUniquePtr = UniquePtr<NotifierType>;
    using GetterUniquePtr   = UniquePtr<GetterType>;
    using SetterUniquePtr   = UniquePtr<SetterType>;

    using SelfManagedResource = std::shared_ptr<ara::core::pmr::self_managed_resource>;
    using PromiseAlloc        = ara::core::pmr::polymorphic_allocator<FieldType>;

    void init() override
    {
        if (this->getter)
        {
            this->getter->init();
        }
        if (this->setter)
        {
            this->setter->init();
        }
        if (this->notifier)
        {
            this->notifier->init();
        }
    }

    void deinit() override
    {
        if (this->getter)
        {
            this->getter->deinit();
        }
        if (this->setter)
        {
            this->setter->deinit();
        }
        if (this->notifier)
        {
            this->notifier->deinit();
        }
    }

    /** \brief Redirection to the notifier's \see GetSubScriptionState(). */
    SubscriptionState GetSubscriptionState() const override
    {
        if (notifier)
        {
            return notifier->GetSubscriptionState();
        }
        return SubscriptionState::kNotSubscribed;
    }

    /** \brief Redirection to the notifier's \see Subscribe(). */
    ara::core::Result<void> Subscribe(size_t maxSampleCount) override
    {
        if (notifier)
        {
            return notifier->Subscribe(maxSampleCount);
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
    }

    /** \brief Redirection to the notifier's \see Unsubscribe(). */
    void Unsubscribe() override
    {
        if (notifier)
        {
            notifier->Unsubscribe();
        }
    }

    /** \brief Redirection to the notifier's \see SetSubscriptionStateChangeHandler(). */
    ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler) override
    {
        if (notifier)
        {
            return notifier->SetSubscriptionStateChangeHandler(handler);
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
    }

    /** \brief Redirection to the notifier's \see UnsetSubscriptionStateChangeHandler(). */
    void UnsetSubscriptionStateChangeHandler() override
    {
        if (notifier)
        {
            notifier->UnsetSubscriptionStateChangeHandler();
        }
    }

    /** \brief Redirection to the notifier's \see SetReceiveHandler(). */
    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler) override
    {
        if (notifier)
        {
            return notifier->SetReceiveHandler(handler);
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
    }

    /** \brief Redirection to the notifier's \see UnsetReceiveHandler(). */
    ara::core::Result<void> UnsetReceiveHandler() override
    {
        if (notifier)
        {
            return notifier->UnsetReceiveHandler();
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kUnsetFailure);
        }
    }

    /** \brief Redirection to the notifier's \see GetFreeSampleCount(). */
    std::size_t GetFreeSampleCount() const override
    {
        if (notifier)
        {
            return notifier->GetFreeSampleCount();
        }
        else
        {
            return 0U;
        }
    }

    /** \brief Redirection to the notifier's \see GetE2EStateMachineState(). */
    SMState GetE2EStateMachineState() const override
    {
        if (notifier)
        {
            return notifier->GetE2EStateMachineState();
        }
        else
        {
            return SMState::kStateMDisabled;
        }
    }

    /** \brief Redirection to the getter's \see Get(). */
    ara::core::Future<FieldType> Get() override
    {
        if (getter)
        {
            return getter->operator()();
        }
        else
        {
            return createError(getPromiseResource_, getPromiseAllocator_);
        }
    }

    /** \brief Redirection to the sgetter's \see Set(). */
    ara::core::Future<FieldType> Set(const FieldType& value) override
    {
        if (setter)
        {
            return setter->operator()(value);
        }
        else
        {
            return createError(setPromiseResource_, setPromiseAllocator_);
        }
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
        if (notifier)
        {
            return notifier->GetSample(isFirstCall);
        }
        else
        {
            // TODO: Not a reasonable value, however, this should be removed anyway.
            return (ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kIpcTransportError));
        }
    }

    /** \brief Redirection to the notifier's \see isGrantDenied() */
    bool isGrantDenied() const override
    {
        if (notifier)
        {
            return notifier->isGrantDenied();
        }
        else
        {
            return false;
        }
    }

    /** @brief Helper function to create a Future that contains kServiceNotAvailable error. */
    template<typename ResourceType, typename AllocType>
    ara::core::Future<FieldType> createError(ResourceType resource, AllocType alloc)
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(promiseMutex_);
        if (resource->probe_allocation(requiredPromiseStorage_))
        {
            ara::core::Promise<FieldType> promise(std::allocator_arg, alloc);
            promise.SetError(ComErrc::kServiceNotAvailable);
            return promise.get_future();
        }
        else
        {
            Logger::GetInstance().LogError() << "No more space to create a promise!";
            return ara::core::Future<FieldType>();
        }
    }

    NotifierUniquePtr notifier{}; ///< The notifier event
    GetterUniquePtr getter{};     ///< The getter method
    SetterUniquePtr setter{};     ///< The setter method

    /** @brief Mutex to protect concurrent promise creation. */
    std::mutex promiseMutex_{};
    /** @brief Required storage space to create a promise for Set(). */
    static constexpr size_t requiredPromiseStorage_{ara::core::pmr::get_size_of_promise_instance<FieldType>()};
    /** @brief Promise Memory resource for Set(). */
    SelfManagedResource setPromiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<FieldType, pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>())};
    /** @brief Promise allocator for Set(). */
    PromiseAlloc setPromiseAllocator_{setPromiseResource_.get()};
    /** @brief Promise Memory resource for Get(). */
    SelfManagedResource getPromiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<FieldType, pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>())};
    /** @brief Promise allocator for Get(). */
    PromiseAlloc getPromiseAllocator_{getPromiseResource_.get()};
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_FIELD_SUBSCRIBER_HPP
