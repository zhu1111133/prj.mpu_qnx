/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_TYPES_DEFINITIONS_HPP
#define BT_TYPES_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

// InterCommunication Instances
ara::com::InstanceIdentifier singleInstance("11");
ara::com::InstanceIdentifier vectorInstance("12");
ara::com::InstanceIdentifier structEnumInstance("13");
ara::com::InstanceIdentifier complexInstance("14");
ara::com::InstanceIdentifier variantInstance("15");
ara::com::InstanceIdentifier mapInstance("16");
ara::com::InstanceIdentifier arrayInstance("17");

enum ServiceType
{
    kSingle,
    kVector,
    kStructEnum,
    kComplex,
    kVariant,
    kMap,
    kArray
};

namespace TestControllerMsgs
{
/// @brief Messages

struct OfferService
{
    ServiceType type;
};

struct SendEvents
{
    ServiceType type;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum VariantType
{
    kOfferService,
    kSendEvents
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<OfferService, SendEvents>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
