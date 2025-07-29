/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef BT_RESTART_DEFINITIONS_HPP
#define BT_RESTART_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier restartInstance("17");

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

struct SendUint8Event
{
    uint8_t numberOfRepetitions;
    uint8_t value;
};

struct MsgReplySendUint8Event
{
    uint8_t errorCode;
};

struct MsgReplyGeneralErrorCode
{
    uint8_t errorCode;
};

struct Shutdown
{
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOk = 0,
    kOfferService,
    kMsgReplyOfferService,
    kStopOfferService,
    kMsgReplyStopOfferService,
    kSendUint8Event,
    kMsgReplySendUint8Event,
    kMsgReplyGeneralErrorCode,
    kShutdown,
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
                                        SendUint8Event,
                                        MsgReplySendUint8Event,
                                        MsgReplyGeneralErrorCode,
                                        Shutdown>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
