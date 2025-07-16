/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "pipc/utils/TrivialVariant.hpp"

ara::com::InstanceIdentifier IMethodApp3Instance("32500");
ara::com::InstanceIdentifier IMethodApp1Instance("255");

namespace TestControllerMsgs
{
/// @brief Define all your variants here.

struct InOut
{
};

struct InOutU8
{
};

struct In
{
};

struct InU8
{
};

struct Out
{
};

struct OutU8
{
};

/// @brief It is important that the sequence of enums corresponds exactly to the sequence of structs before.
enum Type
{
    kInOut = 0U,
    kInOutU8,
    kIn,
    kInU8,
    kOut,
    kOutU8
};

/**
 * @brief Container with all possible message types.
 *
 * It is important that the sequence of template parameters is exactly in the order
 * as the above enum.
 */
using Msg = pipc::utils::TrivialVariant<InOut, InOutU8, In, InU8, Out, OutU8>;
} // namespace TestControllerMsgs

using TestControllerMsg = TestControllerMsgs::Msg;

#endif
