//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_RESTART_DEFINITIONS_HPP
#define BT_RESTART_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier app1app5testControllerInstance("228");
const ara::com::InstanceIdentifier app2app3testControllerInstance("229");
const ara::com::InstanceIdentifier app4app5testControllerInstance("230");
const ara::com::InstanceIdentifier restartInstanceImplicit("1337");
const ara::com::InstanceIdentifier restartInstanceSomeip("SOMEIP:17:45");
const ara::com::InstanceIdentifier app1SkeletonInstanceImplicit("1338");
const ara::com::InstanceIdentifier app1SkeletonInstanceSomeip("SOMEIP:18:45");

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct MsgReply
{
    uint8_t errorCode;
};

struct OfferService
{
};

struct StopOfferService
{
};

struct SendUint8Event
{
    uint8_t numberOfRepetitions;
    uint8_t value;
};

struct StartApp
{
};

struct Shutdown
{
};

struct Abort
{
};

struct ProxyInit
{
};

struct MethodCall
{
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kMsgReply = 0,
    kOfferService,
    kStopOfferService,
    kSendUint8Event,
    kStartApp,
    kShutdown,
    kAbort,
    kProxyInit,
    kMethodCall
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::
    TrivialVariant<MsgReply, OfferService, StopOfferService, SendUint8Event, StartApp, Shutdown, Abort, ProxyInit, MethodCall>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
