/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_SLOW_EVENT_RECEIVER_DEFINITIONS_HPP
#define BT_SLOW_EVENT_RECEIVER_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier app1Uint8NotificationInstance("ipc:802");
const ara::com::InstanceIdentifier app1app2ControllerInstance("1");
const ara::com::InstanceIdentifier app1app3ControllerInstance("2");
const ara::com::InstanceIdentifier app1app4ControllerInstance("3");
const ara::com::InstanceIdentifier app1app5ControllerInstance("4");
const ara::com::InstanceIdentifier app1app6ControllerInstance("5");
const ara::com::InstanceIdentifier app1app7ControllerInstance("7");

constexpr uint8_t GET_PROXY_SUCCESSFUL        = 0;
constexpr uint8_t EVENT_VALUE_CORRECT = 127;
constexpr uint8_t EVENT_VALUE_INCORRECT = 128;
constexpr uint8_t FREE_SAMPLE_COUNT_CORRECT = 129;
constexpr uint8_t FREE_SAMPLE_COUNT_INCORRECT = 130;

enum FindServiceType : uint8_t
{
    kFindServiceUint8
};

namespace TestControllerMsgs
{
struct PerformFindService
{
    uint8_t maxSampleCount;
};

struct PollSamples
{
};

struct CheckValue
{
    uint8_t expectedValue;
    uint8_t valueIdx;
};

struct CheckFreeSampleCount
{
    uint8_t freeSampleCount;
};

struct ResetProxy
{
};

struct MsgReply
{
    uint8_t errorCode;
};

/** @brief Enum representing the message type. */
enum Type
{
    kPerformFindService,
    kPollSamples,
    kCheckValue,
    kCheckFreeSampleCount,
    kResetProxy,
    kMsgReply,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg
    = pipc::utils::TrivialVariant<PerformFindService, PollSamples, CheckValue, CheckFreeSampleCount, ResetProxy, MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
