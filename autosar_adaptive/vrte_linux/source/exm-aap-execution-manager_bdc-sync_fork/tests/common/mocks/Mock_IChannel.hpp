//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Mock_IChannel.hpp
/// @brief      Mock for IChannel
/// @copyright  Robert Bosch GmbH  2020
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
    MOCK_METHOD2(Init, StdReturnType (FileDesc fd_read, FileDesc fd_write));
    MOCK_METHOD3(Init, StdReturnType (FileDesc fd_read, FileDesc fd_write, bool isBlocking));
    MOCK_METHOD1(SendMessage, StdReturnType(IChannelMessage* const message));
    MOCK_METHOD1(ReadNextMessage, StdReturnType (IChannelMessage* const message));
    MOCK_METHOD1(WaitForNewData, StdReturnType(const uint32_t timeInMs));
};

} // namespace testing
} // namespace exm
#endif
