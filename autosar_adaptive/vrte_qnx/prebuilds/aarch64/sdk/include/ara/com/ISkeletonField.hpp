//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      ISkeletonField.hpp
/// @brief     Interface class for skeleton fields
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_ISKELETON_FIELD_HPP
#define ARA_COM_ISKELETON_FIELD_HPP

#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/result.h"

namespace ara
{
namespace com
{
/**
 * \brief Template interface for all skeleton-side fields used in ara::com.
 *
 * This class is used as an interface for skeleton fields used in ara::com.
 * It provides all public interfaces as defined by AR.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00128_1]}
 * @ID{[SWS_CM_EXT_00129_1]}
 */
template<typename FieldType_T>
class ISkeletonField
{
protected:
    /** @brief Default constructor. */
    ISkeletonField() = default;

public:
    using FieldType  = FieldType_T;
    using SampleType = FieldType;
    template<typename T>
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<T>;
    template<typename T>
    using Result = ara::core::Result<T, ComErrc>;

    /** @brief Copy constructor not allowed. */
    ISkeletonField(const ISkeletonField&) = delete;

    /** @brief Move constructor not allowed. */
    ISkeletonField(ISkeletonField&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~ISkeletonField() = default;

    /** @brief Copy assignment operator not allowed. */
    ISkeletonField& operator=(const ISkeletonField&) = delete;

    /** @brief Move assignment operator not allowed. */
    ISkeletonField& operator=(ISkeletonField&&) = delete;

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
     * \brief Method to register a GetHandler.
     *
     * The GetHandler gets called whenever the Communication Management receives a Get request.
     * If the service is not available, the error ComErrc::kServiceNotAvailable will be returned.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00114_1]}
     */
    virtual ara::core::Result<void> RegisterGetHandler(std::function<ara::core::Future<FieldType>()> getHandler) = 0;

    /**
     * \brief Method to register a SetHandler.
     *
     * The SetHandler gets called whenever the Communication Management receives a Set request.
     * If the service is not available, the error ComErrc::kServiceNotAvailable will be returned.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00116_1]}
     */
    virtual ara::core::Result<void>
        RegisterSetHandler(std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler) = 0;

    /**
     * \brief Update function for the field.
     *
     * This method initiates the transmission of updated field data to the subscribers.
     * It also updates the field's internal value, if the field has a getter and no custom getter has been registered.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00119]}
     * @ID{[SWS_CM_EXT_00162_1]}
     */
    virtual ara::core::Result<void> Update(const FieldType& value) = 0;

    /**
     * \brief Callback for the field to offer the service.
     *
     * This callback gets called by the skeleton to start the field offering
     * with the associated service.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00128_1]}
     * @ID{[SWS_CM_EXT_00129_1]}
     */
    virtual ara::core::Result<void> Offer() = 0;

    /**
     * \brief Callback for the field to stop offering the service.
     *
     * This callback gets called by the skeleton to stop the field offering
     * with the associated service.
     *
     * \remark This is an internal callback function and shall not be called by the user.
     */
    virtual void StopOffer() = 0;
};

} // namespace com
} // namespace ara

#endif // ARA_COM_ISKELETON_FIELD_HPP
