//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file       Mock_IChannelP.hpp
/// @brief      Mock for IChannelP
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Andreea Matis

#ifndef MOCKS_MOCK_ICHANNEL_P_HPP_INCLUDED
#define MOCKS_MOCK_ICHANNEL_P_HPP_INCLUDED

#include "gmock/gmock.h"
#include "utils/IChannelP.hpp"

namespace exm
{
namespace testing
{

class Mock_IChannel : public IChannelP
{
public:
    MOCK_METHOD2(Init, StdReturnType(const char* name_server, const char* name_client));
    MOCK_METHOD1(SendMessage, StdReturnType(const PipcMessage& message));
    MOCK_METHOD1(ReadNextMessage, StdReturnType(PipcMessage& message));
    MOCK_METHOD1(WaitForNewData, StdReturnType(const uint32_t timeInMs));
};

} // namespace testing
} // namespace exm
#endif
