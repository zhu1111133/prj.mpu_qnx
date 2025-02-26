// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

ara::com::InstanceIdentifier IMethodApp3Instance("SOMEIP:32500");
ara::com::InstanceIdentifier IMethodApp1Instance("SOMEIP:255");
ara::com::InstanceIdentifier IMethodMaxSlotsInstance("SOMEIP:1337:228");
ara::com::InstanceIdentifier pollModeInstance("SOMEIP:2001");
ara::com::InstanceIdentifier eventModeInstance("SOMEIP:2002");
ara::com::InstanceIdentifier eventSingleThreadModeInstance("SOMEIP:2003");
ara::com::InstanceIdentifier defaultModeInstance("SOMEIP:2004");

enum ProcessingMode : uint8_t
{
    kPoll = 0,
    kEvent,
    kEventSingleThread,
    kDefault
};

namespace TestControllerMsgs
{
/// @brief Define all your variants here.

struct InOut
{
};

struct InOutU8
{
};

struct InOutStruct
{
};

struct In
{
};

struct InU8
{
};

struct Out
{
};

struct OutU8
{
};

struct VoidRetMethod
{
};

struct ProcessMethodMaxSlots
{
};

struct ResponseDelay
{
    bool isDelay;
};

struct OfferService
{
    uint8_t mode;
};

struct StopOfferService
{
    uint8_t mode;
};

struct ProcessNextMethodCall
{
};

struct MsgReply
{
    uint8_t errorCode;
};

struct InOutStructTlv
{
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kInOut = 0U,
    kInOutU8,
    kInOutStruct,
    kIn,
    kInU8,
    kOut,
    kOutU8,
    kVoidRetMethod,
    kProcessMethodMaxSlots,
    kResponseDelay,
    kOfferService,
    kStopOfferService,
    kProcessNextMethodCall,
    kMsgReply,
    kInOutStructTlv
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<InOut,
                                        InOutU8,
                                        InOutStruct,
                                        In,
                                        InU8,
                                        Out,
                                        OutU8,
                                        VoidRetMethod,
                                        ProcessMethodMaxSlots,
                                        ResponseDelay,
                                        OfferService,
                                        StopOfferService,
                                        ProcessNextMethodCall,
                                        MsgReply,
                                        InOutStructTlv>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
