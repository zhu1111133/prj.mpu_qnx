//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef BT_SD_DEFINITIONS_HPP
#define BT_SD_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

using InstanceIdentifier = ara::com::InstanceIdentifier;

const InstanceIdentifier appInstance("SOMEIP:4919:3");
const InstanceIdentifier appInstance2("SOMEIP:4920:3");
const InstanceIdentifier appInstance3("SOMEIP:4:4");
const InstanceIdentifier anyInstance("SOMEIP:ANY");

enum InstanceId : uint8_t
{
    kInstance1 = 0,
    kInstance2,
};

namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct OfferService
{
    uint8_t instanceId;
};

struct StopOfferService
{
    uint8_t instanceId;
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
    kMsgReply
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<OfferService, StopOfferService, MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
