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

#ifndef BT_FIELD_NOTIFICATION_DEFINITIONS_HPP
#define BT_FIELD_NOTIFICATION_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier fieldTest_1_Instance("SOMEIP:23232");
const ara::com::InstanceIdentifier fieldTest_2_Instance("SOMEIP:23233");
const ara::com::InstanceIdentifier fieldTest_3_Instance("SOMEIP:23234");
const ara::com::InstanceIdentifier fieldTest_4_Instance("SOMEIP:23235");

constexpr size_t NUMBER_OF_ELEMENTS_TEST1 = 4000;
constexpr size_t NUMBER_OF_ELEMENTS_TEST2 = 2000;
constexpr size_t NUMBER_OF_ELEMENTS_TEST3 = 50;
constexpr size_t NUMBER_OF_ELEMENTS_TEST4 = 200;

constexpr uint16_t TESTDATA_TEST1   = 0x00FF;
constexpr uint16_t TESTDATA_TEST2   = 0x00AA;
constexpr uint16_t TESTDATA_TEST3   = 0x1111;
constexpr uint16_t TESTDATA_TEST4_1 = 0x1234;
constexpr uint16_t TESTDATA_TEST4_2 = 0x4321;

enum SERVICETYPE
{
    POLLING = 0,
    SINGLETHREAD,
};

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct OfferService
{
};

struct StopOfferService
{
};

struct FindAndSubscribe
{
    SERVICETYPE service;
};

struct CallUpdateForField
{
    uint16_t count;
};

struct ResetNotificationSemaphores
{
};

struct WaitForNotification
{
    SERVICETYPE service;
    uint16_t count;
};

struct ExpectNoNotification
{
    SERVICETYPE service;
    uint16_t secondsToWait;
};

struct WaitForSubscriptionState
{
    SERVICETYPE service;
    uint16_t seconds;
    ::ara::com::SubscriptionState state;
};

struct InitializeField
{
};

struct CallFieldGet
{
    SERVICETYPE service;
    uint16_t count;
};

struct CallFieldSet
{
    SERVICETYPE service;
    uint16_t count;
};

struct TriggerFieldStructUpdate
{
};

struct MsgReply
{
    uint8_t errorCode;
};

struct ResponseDelay
{
    bool isDelay;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOfferService = 0,
    kStopOfferService,
    kFindAndSubscribe,
    kCallUpdateForField,
    kResetNotificationSemaphores,
    kWaitForNotification,
    kExpectNoNotification,
    kWaitForSubscriptionState,
    kInitializeField,
    kCallFieldGet,
    kCallFieldSet,
    kTriggerFieldStructUpdate,
    kMsgReply,
    kResponseDelay,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<OfferService,
                                        StopOfferService,
                                        FindAndSubscribe,
                                        CallUpdateForField,
                                        ResetNotificationSemaphores,
                                        WaitForNotification,
                                        ExpectNoNotification,
                                        WaitForSubscriptionState,
                                        InitializeField,
                                        CallFieldGet,
                                        CallFieldSet,
                                        TriggerFieldStructUpdate,
                                        MsgReply,
                                        ResponseDelay>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
