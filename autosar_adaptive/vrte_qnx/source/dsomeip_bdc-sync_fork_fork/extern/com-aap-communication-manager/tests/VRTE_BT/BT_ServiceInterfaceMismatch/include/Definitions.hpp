/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier app1app2ControllerInstance("1");
const ara::com::InstanceIdentifier app1app3ControllerInstance("2");

const ara::com::InstanceIdentifier serviceIdentifierInterface1("IPC:1:1");
const ara::com::InstanceIdentifier serviceIdentifierInterface4("IPC:1:2");

namespace TestControllerMsgs
{
struct FindService
{
    uint8_t serviceId;
};

struct Subscribe
{
    uint8_t eventId;
};

struct GetEventSamples
{
};

struct CallMethod
{
    uint8_t methodId;
};

struct CallFFMethod
{
    uint8_t methodId;
};

struct CheckMethodCallReturnValue
{
    uint8_t methodId;
};

struct SubscribeField
{
};

struct GetFieldSamples
{
};

struct CallFieldGetter
{
};

struct CallFieldSetter
{
};

struct CallWrongMethodComponent
{
};

struct TearDownSD
{
};

struct MsgReply
{
    uint8_t errorCode;
};

/** @brief Enum representing the message type. */
enum Type
{
    kFindService,
    kSubscribe,
    kGetEventSamples,
    kCallMethod,
    kCallFFMethod,
    kCheckMethodCallReturnValue,
    kSubscribeField,
    kGetFieldSamples,
    kCallFieldGetter,
    kCallFieldSetter,
    kCallWrongMethodComponent,
    kTearDownSD,
    kMsgReply,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<FindService,
                                        Subscribe,
                                        GetEventSamples,
                                        CallMethod,
                                        CallFFMethod,
                                        CheckMethodCallReturnValue,
                                        SubscribeField,
                                        GetFieldSamples,
                                        CallFieldGetter,
                                        CallFieldSetter,
                                        CallWrongMethodComponent,
                                        TearDownSD,
                                        MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
