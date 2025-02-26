/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

ara::com::InstanceIdentifier app1Uint8NotificationInstance("802");
ara::com::InstanceIdentifier app3Uint8NotificationInstance("17");
ara::com::InstanceIdentifier app3MethodInstance("32500");
ara::com::InstanceIdentifier app3FieldInstance("23232");
ara::com::InstanceIdentifier app1FieldInstance("11111");
ara::com::InstanceIdentifier app1StringNotificationInstance("803");
ara::com::InstanceIdentifier app3StringNotificationInstance("18");
ara::com::InstanceIdentifier app1app2ControllerInstance("controllerApp1App2");
ara::com::InstanceIdentifier app1app3ControllerInstance("controllerApp1App3");

enum FindServiceType : uint8_t
{
    kFindServiceUint8,
    kFindServiceString
};

enum FieldTriggerCase : uint8_t
{
    kField,
    kFieldNoSet,
    kFieldNoGet,
    kFieldGet
};

namespace TestControllerMsgs
{

struct PerformFindService
{
    FindServiceType serviceType;
};

struct ClearFieldEventCache
{
};

struct ResetFieldData
{
};

struct VerifyFieldUpdate
{
    bool inverted;
};

struct VerifyOnlyInMethod
{
};

struct TriggerFieldUpdate
{
    FieldTriggerCase fieldCase;
};

struct MsgReply
{
    uint8_t errorCode;
};

/** @brief Enum representing the message type. */
enum Type
{
    kPerformFindService,
    kClearFieldEventCache,
    kResetFieldData,
    kVerifyFieldUpdate,
    kVerifyOnlyInMethod,
    kTriggerFieldUpdate,
    kMsgReply,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<PerformFindService,
                                        ClearFieldEventCache,
                                        ResetFieldData,
                                        VerifyFieldUpdate,
                                        VerifyOnlyInMethod,
                                        TriggerFieldUpdate,
                                        MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
