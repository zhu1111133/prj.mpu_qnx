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

/// @file       Mock_IChannelMessage.hpp
/// @brief      Mock for IChannelMessage
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef MOCKS_MOCK_ICHANNELMESSAGE_HPP_INCLUDED
#define MOCKS_MOCK_ICHANNELMESSAGE_HPP_INCLUDED

#include "gmock/gmock.h"
#include "utils/IChannelMessage.hpp"

namespace exm
{
namespace testing
{

class Mock_IChannelMessage : public IChannelMessage
{
public:
    MOCK_METHOD0(GetHeaderBuffer, uint8_t*());
    MOCK_CONST_METHOD0(GetHeaderSize, uint32_t());
    MOCK_METHOD0(ParseHeader, StdReturnType());
    MOCK_METHOD0(GetPayloadBuffer, uint8_t*());
    MOCK_CONST_METHOD0(GetPayloadSize, uint32_t());
    MOCK_METHOD0(ParsePayload, StdReturnType());
    MOCK_CONST_METHOD0(GetMessage, const uint8_t*());
    MOCK_CONST_METHOD0(GetMessageSize, uint32_t());
    MOCK_METHOD0(PrepareMessage, StdReturnType());
};

} // namespace testing
} // namespace exm
#endif
