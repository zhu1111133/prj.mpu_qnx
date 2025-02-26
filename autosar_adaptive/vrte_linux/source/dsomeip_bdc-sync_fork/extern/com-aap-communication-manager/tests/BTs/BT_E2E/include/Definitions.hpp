/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_E2E_DEFINITIONS_HPP
#define BT_E2E_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier dataE2EProtectionInstance("1");

enum ProfileType
{
    kProfile4,
    kProfile5,
    kProfile6,
    kProfile7,
    kProfile11Nibble,
    kProfile11Both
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
