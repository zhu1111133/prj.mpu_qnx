/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_FIELD_NOTIFICATION_DEFINITIONS_HPP
#define BT_FIELD_NOTIFICATION_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier fieldTest_1_Instance("23232");
const ara::com::InstanceIdentifier fieldTest_2_Instance("23233");
const ara::com::InstanceIdentifier fieldTest_3_Instance("23234");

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

struct WaitForNotification
{
    SERVICETYPE service;
    uint16_t count;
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

struct MsgReply
{
    uint8_t errorCode;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kOfferService = 0,
    kStopOfferService,
    kFindAndSubscribe,
    kCallUpdateForField,
    kWaitForNotification,
    kInitializeField,
    kCallFieldGet,
    kCallFieldSet,
    kMsgReply,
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
                                        WaitForNotification,
                                        InitializeField,
                                        CallFieldGet,
                                        CallFieldSet,
                                        MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
