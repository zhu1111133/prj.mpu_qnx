// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef BT_E2E_DEFINITIONS_HPP
#define BT_E2E_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier dataE2EProtectionInstance("SOMEIP:1:10");

enum ProfileType
{
    kProfile4,
    kProfile5,
    kProfile6,
    kProfile7,
    kProfile11Nibble,
    kProfile11Both,
    kProfileNoE2E,
    kTlvProfile4
};

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct Ok
{
};

struct OfferService
{
};

struct MsgReplyOfferService
{
};

struct StopOfferService
{
};

struct MsgReplyStopOfferService
{
};

struct SendProtectedEvent
{
    ProfileType profile;
    uint8_t numberOfRepetitions;
};

struct MsgReplySendProtectedEvent
{
    uint8_t errorCode;
};

struct MsgReplyGeneralErrorCode
{
    uint8_t errorCode;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOk = 0,
    kOfferService,
    kMsgReplyOfferService,
    kStopOfferService,
    kMsgReplyStopOfferService,
    kSendProtectedEvent,
    kMsgReplySendProtectedEvent,
    kMsgReplyGeneralErrorCode,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<Ok,
                                        OfferService,
                                        MsgReplyOfferService,
                                        StopOfferService,
                                        MsgReplyStopOfferService,
                                        SendProtectedEvent,
                                        MsgReplySendProtectedEvent,
                                        MsgReplyGeneralErrorCode>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
