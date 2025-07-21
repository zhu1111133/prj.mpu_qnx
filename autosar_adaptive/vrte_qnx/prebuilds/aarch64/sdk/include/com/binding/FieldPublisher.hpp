//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_FIELD_PUBLISHER_HPP
#define COM_BINDING_FIELD_PUBLISHER_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "ara/com/ISkeletonField.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "ara/core/promise.h"
#include "pipc/Config.hpp"
#include "utils/Logger.hpp"

#include <ara/core/pmr/self_managed_resource.h>
#include <atomic>
#include <mutex>

namespace com
{
namespace binding
{
/**
 * \brief Generic FieldPublisher class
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
class FieldPublisher : public ara::com::ISkeletonField<FieldType_T>
{
public:
    /** \brief Declarations for readability and forwarding to inherited classes */
    using FieldType      = FieldType_T;
    using SampleType     = FieldType;
    using ISkeletonField = ara::com::ISkeletonField<FieldType>;
    template<typename T>
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<T>;
    using ComErrc            = ara::com::ComErrc;
    template<typename T>
    using UniquePtr    = ara::com::UniquePtr<T>;
    using NotifierType = ara::com::ISkeletonEvent<FieldType>;
    using GetterType   = ara::com::ISkeletonMethod<FieldType>;
    // TODO: Make setter input 'const FieldType&'
    using SetterType = ara::com::ISkeletonMethod<FieldType, FieldType>;

    using NotifierUniquePtr = UniquePtr<NotifierType>;
    using GetterUniquePtr   = UniquePtr<GetterType>;
    using SetterUniquePtr   = UniquePtr<SetterType>;
    using Logger            = com::utils::Logger;

    using SelfManagedResource = std::shared_ptr<ara::core::pmr::self_managed_resource>;
    using PromiseAlloc        = ara::core::pmr::polymorphic_allocator<FieldType>;

    void init() override
    {
        if (this->getter_)
        {
            this->getter_->init();
        }
        if (this->setter_)
        {
            this->setter_->init();
        }
        if (this->notifier_)
        {
            this->notifier_->init();
        }
    }

    void deinit() override
    {
        if (this->getter_)
        {
            this->getter_->deinit();
        }
        if (this->setter_)
        {
            this->setter_->deinit();
        }
        if (this->notifier_)
        {
            this->notifier_->deinit();
        }
    }

    /**
     * \brief Function to register a GetHandler.
     *
     * The getHandler gets called whenever a Get() call is invoked on the Proxy side.
     *
     * \param getHandler The callback of the GetHandler.
     * \return Result indicating if the registration was successful.
     *
     * \remark
     * @ID{[SWS_CM_EXT_10412_1]}
     */
    ara::core::Result<void> RegisterGetHandler(std::function<ara::core::Future<FieldType>()> getHandler) override
    {
        if (getter_)
        {
            if (!getHandler)
            {
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }

            hasDefaultGetter_ = false;

            getter_->RegisterProcessingFunction(std::move(getHandler));
            return ara::core::Result<void>::FromValue();
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
    }

    /**
     * \brief Function to register a SetHandler.
     *
     * The setHandler() gets called whenever a Set() call is invoked on the Proxy side.
     * This function wraps the given setHandler around an internal handler, which takes care of calling the Update()
     * method to conditionally update the internal value and notify other subscribers about the value change.
     *
     * \param setHandler The callback of the SetHandler.
     * \return Result indicating if the registration was successful.
     *
     * \remark
     * @ID{[SWS_CM_EXT_10413_1]}
     * @ID{[SWS_CM_EXT_10415_1]}
     */
    ara::core::Result<void> RegisterSetHandler(
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler) override
    {
        if (setter_)
        {
            if (!setHandler)
            {
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }

            std::function<ara::core::Future<FieldType>(const FieldType&)> internalSetHandler =
                [this, setHandler](const FieldType& value) -> ara::core::Future<FieldType> {
                // Call the real setHandler and consume the future
                // HINT: We can do a blocking wait here, since this lambda is a wrapper around an asynchronous call
                auto future = setHandler(value);
                future.wait();
                auto futureResult = future.GetResult();

                setterPromiseMutex_.lock();
                if (!setterPromiseResource_->probe_allocation(requiredPromiseStorage_))
                {
                    setterPromiseMutex_.unlock();
                    Logger::GetInstance().LogError() << "No more space to create a promise for Set()!";
                    return ara::core::Future<FieldType>();
                }
                ara::core::Promise<FieldType> promise(std::allocator_arg, setterPromiseAllocator_);
                setterPromiseMutex_.unlock();

                if (futureResult.HasValue())
                {
                    ara::core::Result<void> updateResult = Update(futureResult.Value());
                    if (updateResult.HasValue()
                        || (updateResult.CheckError(ara::com::ComErrc::kCommunicationStackError)
                            && updateResult.Error().SupportData()
                                   == static_cast<ara::com::ComErrorDomain::SupportDataType>(pipc::ReturnCode::kBusy)))
                    {
                        promise.set_value(futureResult.Value());
                    }
                    else
                    {
                        // TODO: It is unclear how to transport an Update Error to the User.
                        Logger::GetInstance().LogError() << "Discarded SetHandler result due to error in call to "
                                                            "Field's Update function. Error Code is "
                                                         << updateResult.Error().Value() << ".";
                        promise.SetError(updateResult.Error());
                    }
                }
                else
                {
                    promise.SetError(futureResult.Error());
                }

                return promise.get_future();
            };
            setter_->RegisterProcessingFunction(std::move(internalSetHandler));
            setHandlerValid_ = true;

            return ara::core::Result<void>::FromValue();
        }
        else
        {
            return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
    }

    /**
     * \brief Update function of the field.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00119]}
     */
    ara::core::Result<void> Update(const FieldType& value) override
    {
        ara::core::Result<void> result{};

        {
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> guard(fieldValueLock_);
            if (notifier_)
            {
                result = notifier_->Send(value);

                if (!result.HasValue() && !result.CheckError(ara::com::ComErrc::kServiceNotOffered))
                {
                    if (result.CheckError(ara::com::ComErrc::kCommunicationStackError)
                        && result.Error().SupportData()
                               == static_cast<ara::com::ComErrorDomain::SupportDataType>(pipc::ReturnCode::kBusy))
                    {
                        // This might happen if the value is updated but the notification is not sent
                        Logger::GetInstance().LogWarn()
                            << "Notification of field update failed:" << result.Error().Message() << ".";
                    }
                    else
                    {
                        Logger::GetInstance().LogError() << "Field update failed:" << result.Error().Message() << ".";
                        return result;
                    }
                }
            }

            if (hasDefaultGetter_)
            {
                value_ = value;
            }

            fieldValueValid_.store(true, std::memory_order_relaxed);
        }

        return result;
    }

    /**
     * @brief Function to offer the field.
     *
     * @remark
     * Unsuccessful/partial offers need to be rolled back explicitly by calling StopOffer() again.
     */
    ara::core::Result<void> Offer() override
    {
        ara::core::Result<void> result = checkFieldReady();
        if (!result.HasValue())
        {
            return result;
        }

        if (notifier_)
        {
            result = notifier_->Offer();
            if (!result.HasValue())
            {
                return result;
            }
        }

        if (getter_)
        {
            result = getter_->Offer();
            if (!result.HasValue())
            {
                return result;
            }
        }

        if (setter_)
        {
            result = setter_->Offer();
            if (!result.HasValue())
            {
                return result;
            }
        }

        return ara::core::Result<void>{};
    }

    /** \brief Function to stop offering the field.  */
    void StopOffer() override
    {
        if (notifier_)
        {
            notifier_->StopOffer();
        }

        if (getter_)
        {
            getter_->StopOffer();
        }

        if (setter_)
        {
            setter_->StopOffer();
        }
    }

protected:
    /** \brief Default constructor for derived classes */
    FieldPublisher() = default;

    /** \brief Constructor for unit testing */
    FieldPublisher(NotifierUniquePtr&& _notifier, GetterUniquePtr&& _getter, SetterUniquePtr&& _setter)
        : notifier_(std::move(_notifier)), getter_(std::move(_getter)), setter_(std::move(_setter))
    {
    }

    /**
     * \brief Function to check the field.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00128_1]}
     * @ID{[SWS_CM_EXT_00129_1]}
     */
    ara::core::Result<void> checkFieldReady()
    {
        // Check whether the field is initialized as expected
        if ((notifier_ || hasDefaultGetter_) && !fieldValueValid_.load(std::memory_order_relaxed))
        {
            Logger::GetInstance().LogError()
                << "Field has notifier or getter, but field value is not set when offered. Please set field value with "
                   "Update() before offering the service.";
            return ara::core::Result<void>::FromError(ComErrc::kFieldValueIsNotValid);
        }

        // Check if a set handler has been registered
        if (setter_ && !setHandlerValid_)
        {
            Logger::GetInstance().LogError()
                << "Field has setter, but no set handler has been set on when offered. Please register set handler "
                   "with RegisterSetHandler() before offering the service.";
            return ara::core::Result<void>::FromError(ComErrc::kSetHandlerNotSet);
        }

        return ara::core::Result<void>::FromValue();
    }

    /** \brief Function to set a default getter method */
    void setDefaultGetter()
    {
        hasDefaultGetter_ = true;

        std::function<ara::core::Future<FieldType>()> defaultGetter = [this]() -> ara::core::Future<FieldType> {
            getterPromiseMutex_.lock();
            if (!getterPromiseResource_->probe_allocation(requiredPromiseStorage_))
            {
                getterPromiseMutex_.unlock();
                Logger::GetInstance().LogError() << "No more space to create a promise for Get()!";
                return ara::core::Future<FieldType>();
            }
            ara::core::Promise<FieldType> promise(std::allocator_arg, getterPromiseAllocator_);
            getterPromiseMutex_.unlock();
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> guard(fieldValueLock_);
            promise.set_value(this->value_);
            return promise.get_future();
        };
        getter_->RegisterProcessingFunction(std::move(defaultGetter));
    }

    /** @brief The notifier event */
    NotifierUniquePtr notifier_{};
    /** @brief The getter method */
    GetterUniquePtr getter_{};
    /** @brief The notifier event */
    SetterUniquePtr setter_{};
    /** @brief The notifier event */
    FieldType value_{};
    /** @brief Lock to protect field value against concurrent access in defaultGetter and update call. */
    std::mutex fieldValueLock_{};

    /** \brief Info whether the field value has a default Getter registered.
     *
     * \remark The field value shall be updated, when the Field has a Getter and
     * no custom Getter has been registered.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00119]}
     */
    bool hasDefaultGetter_{false};

    /** \brief Info whether the field value is valid.
     *
     * \remark The field value is valid if Update() has been called at least once.
     * A Field with an invalid value cannot be offered.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00128_1]}
     */
    std::atomic<bool> fieldValueValid_{false};

    /** \brief Info whether a valid setHandler has been configured.
     *
     * TODO: Extend the ISkeletonMethod interface for this check to have it available everywhere.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00129_1]}
     */
    bool setHandlerValid_{false};

    /** @brief Mutex to protect concurrent promise creation for Set(). */
    std::mutex setterPromiseMutex_{};
    /** @brief Mutex to protect concurrent promise creation for Get(). */
    std::mutex getterPromiseMutex_{};
    /** @brief Required storage space to create a promise for Set(). */
    static constexpr size_t requiredPromiseStorage_{ara::core::pmr::get_size_of_promise_instance<FieldType>()};
    /** @brief Promise Memory resource for Set(). */
    SelfManagedResource setterPromiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<FieldType, pipc::PIPC_MAX_PENDING_RPC_REQUESTS>())};
    /** @brief Promise allocator for Set(). */
    PromiseAlloc setterPromiseAllocator_{setterPromiseResource_.get()};
    /** @brief Promise Memory resource for Get(). */
    SelfManagedResource getterPromiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<FieldType, pipc::PIPC_MAX_PENDING_RPC_REQUESTS>())};
    /** @brief Promise allocator for Get(). */
    PromiseAlloc getterPromiseAllocator_{getterPromiseResource_.get()};
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_FIELD_PUBLISHER_HPP
