/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef BT_SD_DEFINITIONS_HPP
#define BT_SD_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

using InstanceIdentifier = ara::com::InstanceIdentifier;

const InstanceIdentifier appInstance("4919");
const InstanceIdentifier anyInstance(InstanceIdentifier::Any);
  
namespace TestControllerMsgs
{
/// @brief Define all your variants here.
struct OfferService
{
};

struct StopOfferService
{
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
using Msg = pipc::utils::TrivialVariant<OfferService,
                                        StopOfferService,
                                        MsgReply>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
