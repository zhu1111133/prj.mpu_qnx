//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_IAM_IAMTYPES_HPP
#define COM_IAM_IAMTYPES_HPP

#include "com/Types.hpp"

#include <cstdint>
#include <sys/types.h>

namespace com
{
namespace iam
{

/**
 * @brief Struct containing information needed to check the grant of an OfferService.
 */
struct OfferGrantInfo
{
    uid_t uid{};           /**< UID of the process that performs OfferService. */
    uint32_t instanceId{}; /**< InstanceId of the OfferService. */
    uint16_t serviceId{};  /**< ServiceId of the OfferService. */
    NetworkBindingEnum binding{};     /**< Binding of the OfferService. */
};

/**
 * @brief Struct containing information needed to check the grant of a FindService.
 */
struct FindGrantInfo
{
    uid_t uid{};           /**< UID of the process that performs FindService. */
    uint32_t instanceId{}; /**< InstanceId of the FindService. */
    uint16_t serviceId{};  /**< ServiceId of the FindService. */
    NetworkBindingEnum binding{};     /**< Binding of the FindService. */
};

/**
 * @brief Struct containing information needed to check the grant of a Component.
 */
struct ComponentGrantInfo
{
    uid_t uid{};            /**< UID of the process that performs Component registration. */
    uint32_t instanceId{};  /**< InstanceId of the Component. */
    uint16_t serviceId{};   /**< ServiceId of the Component. */
    uint16_t componentId{}; /**< Id of the Component. */
    NetworkBindingEnum binding{};      /**< Binding of the Component. */
};

} // namespace iam
} // namespace com

#endif
