/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef BT_DEPLOYMENTSWITCH_DEFINITIONS_HPP
#define BT_DEPLOYMENTSWITCH_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "ara/core/instance_specifier.h"
#include "pipc/utils/TrivialVariant.hpp"

using TestData           = uint8_t;
using InstanceIdentifier = ara::com::InstanceIdentifier;
using InstanceSpecifier  = ara::core::InstanceSpecifier;

const InstanceIdentifier someipInstanceId1("SOMEIP:1000:40");
const InstanceIdentifier someipInstanceId2("SOMEIP:2000:60");
const InstanceIdentifier ipcExplicitInstanceId("IPC:4000:80");
const InstanceIdentifier ipcImplicitInstanceId("1337");
const InstanceIdentifier app1app2ControllerInstanceId("1");

enum class ServiceType : uint8_t
{
    kIpcImplicit,
    kIpcExplicit,
    kSomeip1,
    kSomeip2
};

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct OfferService
{
    ServiceType service;
};

struct SendEvents
{
    ServiceType service;
    uint8_t nrOfEvents;
};

struct MsgReply
{
    uint8_t errorCode;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOfferService = 0,
    kSendEvents,
    kMsgReply
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<OfferService, SendEvents, MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
