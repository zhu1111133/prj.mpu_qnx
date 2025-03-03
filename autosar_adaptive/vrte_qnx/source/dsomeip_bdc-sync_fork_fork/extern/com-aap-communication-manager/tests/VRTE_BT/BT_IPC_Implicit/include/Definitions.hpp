//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

ara::com::InstanceIdentifier app1Uint8NotificationInstance("802");
ara::com::InstanceIdentifier app3Uint8NotificationInstance("17");
ara::com::InstanceIdentifier app3MethodInstance("32500");
ara::com::InstanceIdentifier app3FieldInstance("23232");
ara::com::InstanceIdentifier app3FieldOverflowInstance("23231");
ara::com::InstanceIdentifier app1FieldInstance("11111");
ara::com::InstanceIdentifier app3EmptyStructFieldInstance("23233");
ara::com::InstanceIdentifier app1StringNotificationInstance("803");
ara::com::InstanceIdentifier app3StringNotificationInstance("18");
ara::com::InstanceIdentifier app1ManyEventsInstance("999");
ara::com::InstanceIdentifier app1EmptyInstance("804");
ara::com::InstanceIdentifier app1app2ControllerInstance("1");
ara::com::InstanceIdentifier app1app3ControllerInstance("2");
ara::com::InstanceIdentifier app1EmptyStructNotificationInstance("805");
ara::com::InstanceIdentifier app3EmptyStructNotificationInstance("806");

enum FindServiceType : uint8_t
{
    kFindServiceUint8,
    kFindServiceString,
    kFindServiceEmpty,
    kFindServiceEmptyStruct
};

enum FieldTriggerCase : uint8_t
{
    kField,
    kFieldNoSet,
    kFieldNoGet,
    kFieldGet,
    kFieldOverflow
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

struct ResponseDelay
{
    bool isDelay;
};

struct FieldResponseDelay
{
    bool isDelay;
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
    kResponseDelay,
    kFieldResponseDelay,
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
                                        MsgReply,
                                        ResponseDelay,
                                        FieldResponseDelay>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
