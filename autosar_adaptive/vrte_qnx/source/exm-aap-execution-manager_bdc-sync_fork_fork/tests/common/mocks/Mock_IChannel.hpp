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

/// @file       Mock_IChannel.hpp
/// @brief      Mock for IChannel
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Yohan Pistor

#ifndef MOCKS_MOCK_ICHANNEL_HPP_INCLUDED
#define MOCKS_MOCK_ICHANNEL_HPP_INCLUDED

#include "gmock/gmock.h"
#include "utils/IChannel.hpp"

namespace exm
{
namespace testing
{

class Mock_IChannel : public IChannel
{
public:
    MOCK_METHOD2(Init, StdReturnType(FileDesc fd_read, FileDesc fd_write));
    MOCK_METHOD3(Init, StdReturnType(FileDesc fd_read, FileDesc fd_write, bool isBlocking));
    MOCK_METHOD1(SendMessage, StdReturnType(IChannelMessage* const message));
    MOCK_METHOD1(ReadNextMessage, StdReturnType(IChannelMessage* const message));
    MOCK_METHOD1(WaitForNewData, StdReturnType(const uint32_t timeInMs));
};

} // namespace testing
} // namespace exm
#endif
