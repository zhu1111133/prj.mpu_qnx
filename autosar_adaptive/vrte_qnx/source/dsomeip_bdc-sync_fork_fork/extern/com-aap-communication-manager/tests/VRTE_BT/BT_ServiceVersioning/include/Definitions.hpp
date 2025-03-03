//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef BT_DEFINITIONS_HPP
#define BT_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

const ara::com::InstanceIdentifier FindBehaviorExactOKInstance("SOMEIP:65532");
const ara::com::InstanceIdentifier FindBehaviorMinOKInstance("SOMEIP:65533");
const ara::com::InstanceIdentifier MinorAllOKInstance("SOMEIP:65534");
const ara::com::InstanceIdentifier InstanceAllOKInstance("SOMEIP:32768");
const ara::com::InstanceIdentifier InstanceAllOKInstanceAll("SOMEIP:all");
const ara::com::InstanceIdentifier MajorDiffNGInstance("SOMEIP:1");
const ara::com::InstanceIdentifier FindBehaviorExactNGInstance("SOMEIP:2");
const ara::com::InstanceIdentifier FindBehaviorMinNGInstance("SOMEIP:3");
const ara::com::InstanceIdentifier BlacklistNGInstance("SOMEIP:4");
const ara::com::InstanceIdentifier EmptyFindServiceConfigInstance("SOMEIP:62:62");

namespace TestControllerMsgs
{
enum RequestType : uint8_t
{
    kOfferService = 0,
    kStopOfferService,
    kSendData,
};

enum ServiceType : uint8_t
{
    kFindBehaviorExactOK = 0,
    kFindBehaviorMinOK,
    kMinorAllOK,
    kInstanceAllOK,
    kMajorDiffNG,
    kFindBehaviorExactNG,
    kFindBehaviorMinNG,
    kBlacklistNG,
    kEmptyFindServiceBehaviorConfig,
};

/// @brief Define all your variants here.
struct MsgRequest
{
    uint8_t reqType;
    uint8_t serviceType;
};

struct MsgReply
{
    uint8_t errorCode;
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kMsgRequest = 0,
    kMsgReply,
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<MsgRequest, MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
