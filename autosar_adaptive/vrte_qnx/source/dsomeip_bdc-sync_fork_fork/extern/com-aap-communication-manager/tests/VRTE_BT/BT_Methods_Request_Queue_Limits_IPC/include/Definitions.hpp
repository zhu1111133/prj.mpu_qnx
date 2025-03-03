//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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

#include <com/Types.hpp>

const ara::com::InstanceIdentifier ipcImplicitInstanceId("32500");
const ara::com::InstanceIdentifier app3IPC_testController_implicit("2");
const std::chrono::seconds timeout{100};

namespace TestControllerMsgs
{
struct Ok
{
};

struct OfferService
{
};

struct ProcessNextMethodCall
{
    uint8_t expectedNrOfCalls;
};

struct ProcessNextMethodCallCount
{
    uint8_t checkCounter;
};

struct ResetCounter
{
};

struct MsgReplyGeneralErrorCode
{
    uint8_t errorCode;
};

enum Type
{
    kOk = 0,
    kOfferService,
    kProcessNextMethodCall,
    kProcessNextMethodCallCount,
    kResetCounter,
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
                                        ProcessNextMethodCall,
                                        ProcessNextMethodCallCount,
                                        ResetCounter,
                                        MsgReplyGeneralErrorCode>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
