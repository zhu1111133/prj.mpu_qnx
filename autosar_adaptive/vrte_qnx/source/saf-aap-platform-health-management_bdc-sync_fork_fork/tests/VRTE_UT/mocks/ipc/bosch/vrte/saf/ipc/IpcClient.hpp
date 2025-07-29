//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef MOCK_IPC_CLIENT_HPP_INCLUDED
#define MOCK_IPC_CLIENT_HPP_INCLUDED

#include <iostream>

#include "ara/core/string.h"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

template <class Payload, size_t MaxNumberElements>
class IpcClient
{
public:
    MOCK_METHOD(bool, sendEmplace, (std::uint64_t timestamp, std::uint32_t checkpointId), ());
    MOCK_METHOD(bool, init, (const ara::core::String&), ());
};

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif