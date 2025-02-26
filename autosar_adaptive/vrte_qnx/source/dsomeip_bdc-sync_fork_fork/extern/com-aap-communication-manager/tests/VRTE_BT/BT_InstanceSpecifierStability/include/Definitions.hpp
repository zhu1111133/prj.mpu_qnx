//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_INSTANCESPECIFIERSTABILITY_DEFINITIONS_HPP
#define BT_INSTANCESPECIFIERSTABILITY_DEFINITIONS_HPP

#include "com/Types.hpp"
#include "pipc/utils/TrivialVariant.hpp"

using TestData = uint8_t;

const com::InstanceSpecifier instanceSpecifierServiceARequired{"app1/App1_RootSwComponentPrototype/rp_app1_ServiceA"};
const com::InstanceSpecifier instanceSpecifierServiceAProvided{"app2/App2_RootSwComponentPrototype/pp_app2_ServiceA"};
const com::InstanceSpecifier instanceSpecifierServiceBRequired{"app1/App1_RootSwComponentPrototype/rp_app1_ServiceB"};
const com::InstanceSpecifier instanceSpecifierServiceBProvided{"app3/App3_RootSwComponentPrototype/pp_app3_ServiceB"};

const com::InstanceSpecifier instanceTestControllerApp2{
    "app1/App1_RootSwComponentPrototype/rp_app1_TestController_APP2"};
const com::InstanceSpecifier instanceTestControllerApp3{
    "app1/App1_RootSwComponentPrototype/rp_app1_TestController_APP3"};
const com::InstanceSpecifier instanceTestControllerApp2Provided{
    "app2/App2_RootSwComponentPrototype/pp_app2_TestController"};
const com::InstanceSpecifier instanceTestControllerApp3Provided{
    "app3/App3_RootSwComponentPrototype/pp_app3_TestController"};
namespace TestControllerMsgs
{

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

struct UpdateField
{
    uint8_t value;
};

struct MsgReplyUpdateField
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
    kSendUint8Event,
    kMsgReplySendUint8Event,
    kUpdateField,
    kMsgReplyUpdateField,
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
                                        SendUint8Event,
                                        MsgReplySendUint8Event,
                                        UpdateField,
                                        MsgReplyUpdateField,
                                        MsgReplyGeneralErrorCode>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
