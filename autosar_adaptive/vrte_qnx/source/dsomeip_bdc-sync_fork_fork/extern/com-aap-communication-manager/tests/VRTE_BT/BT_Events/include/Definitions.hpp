/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_EVENTS_DEFINITIONS_HPP
#define BT_EVENTS_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier IApp3NotificationInstance("SOMEIP:17");
const ara::com::InstanceIdentifier IFieldTestInstance("SOMEIP:23232");
const ara::com::InstanceIdentifier SetGetHandlerTestInstance("SOMEIP:23233");
const ara::com::InstanceIdentifier NotificationFieldValueTestInstance("SOMEIP:23234");

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct Ok
{
};

struct SendDataApp3Event
{
    size_t numberOfRepetitions;
};

struct SendDataApp3MultipleAllocates
{
    size_t numberOfAllocates;
};

struct MsgReplyGeneralErrorCode
{
    uint8_t errorCode;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOk = 0,
    kSendDataApp3Event,
    kSendDataApp3MultipleAllocates,
    kMsgReplyGeneralErrorCode,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<Ok, SendDataApp3Event, SendDataApp3MultipleAllocates, MsgReplyGeneralErrorCode>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif // BT_EVENTS_DEFINITIONS_HPP
