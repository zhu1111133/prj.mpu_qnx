//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FieldPublisher.hpp
/// @brief     Generic implementation for a Field Publisher
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================
#ifndef COM_BINDING_FIELD_PUBLISHER_HPP
#define COM_BINDING_FIELD_PUBLISHER_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "ara/com/ISkeletonField.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "ara/core/promise.h"
#include "utils/Logger.hpp"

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
     * \brief Function to register a SetHandler.
     *
     * The getHandler gets called whenever a Get() call is invoked on the Proxy side.
     *
     * \remark
     * @ID{[SWS_CM_10412]}
     */
    ara::core::Result<void> RegisterGetHandler(std::function<ara::core::Future<FieldType>()> getHandler) override
    {
        if (getter_)
        {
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
     * The sethandler() gets called whenver a Set() call is invoked on the Proxy side.
     * This function wraps the given setHandler around an internal handler, which takes care of
     * calling the Update() method to conditionally update the internal value and notify other subscribers about the
     * value change.
     *
     * \remark
     * @ID{[SWS_CM_10413]}
     * @ID{[SWS_CM_10415]}
     */
    ara::core::Result<void> RegisterSetHandler(
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler) override
    {
        if (setter_)
        {
            std::function<ara::core::Future<FieldType>(const FieldType& value)> internalSetHandler =
                [this, setHandler](const FieldType& value) {
                    // Call the real setHandler and consume the future
                    // HINT: We can do a blocking wait here, since this lambda is a wrapper around an asynchronuous call
                    auto future = setHandler(value);
                    future.wait();
                    auto futureResult = future.GetResult();

                    ara::core::Promise<FieldType> promise;

                    if (futureResult.HasValue())
                    {
                        ara::core::Result<void> updateResult = Update(futureResult.Value());
                        if (updateResult.HasValue())
                        {
                            promise.set_value(futureResult.Value());
                        }
                        else
                        {
                            // TODO: It is unclear how to transport an Update Error to the User.
                            Logger::GetInstance().LogError()
                                << "Discarded SetHandler result due to error in call to Field's Update function. Error Code is "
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
     * @ID{[SWS_CM_00119]}
     */
    ara::core::Result<void> Update(const FieldType& value) override
    {
        ara::core::Result<void> result{};
        fieldValueValid_ = true;

        if (notifier_)
        {
            std::lock_guard<std::mutex> guard(fieldValueLock_);
            result = std::move(notifier_->Send(value));
            if (hasDefaultGetter_ && result.HasValue())
            {
                value_ = value;
            }
            return result;
        }

        if (hasDefaultGetter_)
        {
            std::lock_guard<std::mutex> guard(fieldValueLock_);
            value_ = value;
        }

        return result;
    }

    /**
     * @brief Function to offer the field.
     *
     * @remark
     * Unsuccesful/partial offers need to be rolled back explicitly by calling StopOffer() again.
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
            result                 = notifier_->Offer();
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
     * @ID{[SWS_CM_00128]}
     * @ID{[SWS_CM_00129]}
     */
    ara::core::Result<void> checkFieldReady()
    {
        // Check whether the field is initialized as expected
        if ((notifier_ || hasDefaultGetter_) && !fieldValueValid_)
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
        
        std::function<ara::core::Future<FieldType>()> defaultGetter = [this]() {
            ara::core::Promise<FieldType> promise;
            std::lock_guard<std::mutex> guard(fieldValueLock_);
            promise.set_value(this->value_);
            return promise.get_future();
        };
        getter_->RegisterProcessingFunction(std::move(defaultGetter));
    }

    NotifierUniquePtr notifier_; ///< The notifier event
    GetterUniquePtr getter_;     ///< The getter method
    SetterUniquePtr setter_;     ///< The setter method
    FieldType value_;           ///< The internal field value
    std::mutex fieldValueLock_; ///< Lock to protect field value against concurrent access in defaultGetter and update call.

    /** \brief Info whether the field value has a default Getter registered.
     *
     * \remark The field value shall be updated, when the Field has a Getter and
     * no custom Getter has been registered.
     *
     * \remark
     * @ID{[SWS_CM_00119]}
     */
    bool hasDefaultGetter_{false};

    /** \brief Info whether the field value is valid.
     *
     * \remark The field value is valid if Update() has been called at least once.
     * A Field with an invalid value cannot be offered.
     *
     * \remark
     * @ID{[SWS_CM_00128]}
     */
    bool fieldValueValid_{false};

    /** \brief Info whether a valid setHandler has been configured.
     *
     * TODO: Extend the ISkeletonMethod interface for this check to have it available everywhere.
     *
     * \remark
     * @ID{[SWS_CM_00129]}
     */
    bool setHandlerValid_{false};
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_FIELD_PUBLISHER_HPP
