/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_TYPES_DEFINITIONS_HPP
#define BT_TYPES_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

// InterCommunication Instances
ara::com::InstanceIdentifier singleInstance("SOMEIP:11");
ara::com::InstanceIdentifier vectorInstance("SOMEIP:12");
ara::com::InstanceIdentifier structEnumInstance("SOMEIP:13");
ara::com::InstanceIdentifier complexInstance("SOMEIP:14");
ara::com::InstanceIdentifier variantInstance("SOMEIP:15");
ara::com::InstanceIdentifier mapInstance("SOMEIP:16");
ara::com::InstanceIdentifier arrayInstance("SOMEIP:17");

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
