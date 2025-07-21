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

#ifndef COM_BINDING_DDS_FIELD_PUBLISHER_HPP
#define COM_BINDING_DDS_FIELD_PUBLISHER_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "ara/com/ISkeletonField.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "pipc/Config.hpp"
#include "utils/Logger.hpp"

#include <atomic>
#include <mutex>

namespace com
{
namespace binding_dds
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
 * \remark Dummy function
 */
template<typename FieldType_T>
class FieldPublisher : public ara::com::ISkeletonField<FieldType_T>
{
public:
    /** \brief Declarations for readability and forwarding to inherited classes */
    using FieldType      = FieldType_T;
    using ISkeletonField = ara::com::ISkeletonField<FieldType>;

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
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher deinitialized";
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
     */
    ara::core::Result<void> RegisterGetHandler(std::function<ara::core::Future<FieldType>()> getHandler) override
    {
        (void)getHandler;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is used in Handler Registration. Fields are not supported for DDS-deployment.";
        
        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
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
     */
    ara::core::Result<void> RegisterSetHandler(
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler) override
    {
        (void)setHandler;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is used in Handler Registration. Fields are not supported for DDS-deployment.";

        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
    }

    /**
     * \brief Update function of the field.
     *
     * \remark
     */
    ara::core::Result<void> Update(const FieldType& value) override
    {
        (void)value;
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is used in Skeleton Update. Fields are not supported for DDS-deployment.";
        ara::core::Result<void> result{};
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
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is used in Skeleton Offer service";
        return ara::core::Result<void>{};
    }

    /** \brief Function to stop offering the field.  */
    void StopOffer() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy FieldPublisher is used in Skeleton StopOffer service";
    }

protected:
    /** \brief Default constructor for derived classes */
    FieldPublisher() = default;

    /** \brief Constructor for unit testing */
    FieldPublisher(NotifierUniquePtr&& _notifier, GetterUniquePtr&& _getter, SetterUniquePtr&& _setter)
        : notifier_(std::move(_notifier)), getter_(std::move(_getter)), setter_(std::move(_setter))
    {
    }

    /** @brief The notifier event */
    NotifierUniquePtr notifier_{};
    /** @brief The getter method */
    GetterUniquePtr getter_{};
    /** @brief The notifier event */
    SetterUniquePtr setter_{};
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_DDS_FIELD_PUBLISHER_HPP
