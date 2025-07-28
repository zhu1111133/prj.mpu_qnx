//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Mock_IChannelMessage.hpp
/// @brief      Mock for IChannelMessage
/// @copyright  Robert Bosch GmbH  2019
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
