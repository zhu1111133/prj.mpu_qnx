//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Proxy_Mocks_UT.cpp
/// @brief     Test cases for proxy-side mock classes
/// @author    crg2fe
//=============================================================================

#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "mocks/ara/com/Mock_ISkeletonField.hpp"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"

#include "gtest/gtest.h"
#include <memory>
#include <stdlib.h>
#include <string>

namespace com
{
namespace testing
{
using SampleType = uint8_t;
using namespace ::testing;

// Test types/functions for proxy/skeleton method mocks
using Arg0Type   = uint8_t;
using Arg1Type   = bool;
using OutputType = uint8_t;

void DoMagicIn1(Arg0Type arg0)
{
    arg0++;
}

void DoMagicIn2(Arg0Type arg0, Arg1Type arg1)
{
    if (arg1)
    {
        arg0++;
    }
}

ara::core::Future<OutputType> DoMagicInOut1(Arg0Type arg0)
{
    ::ara::core::Promise<OutputType> p;
    p.set_value(arg0++);
    return p.get_future();
}

ara::core::Future<OutputType> DoMagicInOut2(Arg0Type arg0, Arg1Type arg1)
{
    ::ara::core::Promise<OutputType> p;
    if (arg1)
    {
        arg0++;
    }
    p.set_value(arg0);
    return p.get_future();
}

TEST(Mock_ISkeletonEvent, BasicTest)
{
    // Instantiate a mock and call a basic method on it
    ::ara::com::testing::Mock_ISkeletonEvent<SampleType> mockISkeletonEvent;
    EXPECT_CALL(mockISkeletonEvent, Send(An<const SampleType&>()));
    mockISkeletonEvent.Send(42);
}

TEST(Mock_ISkeletonField, BasicTest)
{
    // Instantiate a mock and call a basic method on it
    ::ara::com::testing::Mock_ISkeletonField<SampleType> mockISkeletonField;
    EXPECT_CALL(mockISkeletonField, Update(An<const SampleType&>()));
    mockISkeletonField.Update(42);
}

// Instantiate Mock_ISkeletonMethodFireForget and see if everything builds & runs..
TEST(Mock_ISkeletonMethodFireForget, BasicTest)
{
    // One argument
    {
        ::ara::com::testing::Mock_ISkeletonMethodFireForgetArg1<Arg0Type> mockISkeletonMethod;
        std::function<void(Arg0Type)> func = DoMagicIn1;
        EXPECT_CALL(mockISkeletonMethod, RegisterProcessingFunction(_));
        mockISkeletonMethod.RegisterProcessingFunction(std::bind(func, std::placeholders::_1));
    }

    // Two arguments
    {
        ::ara::com::testing::Mock_ISkeletonMethodFireForgetArg2<Arg0Type, Arg1Type> mockISkeletonMethod;
        std::function<void(Arg0Type, Arg1Type)> func = DoMagicIn2;
        EXPECT_CALL(mockISkeletonMethod, RegisterProcessingFunction(_));
        mockISkeletonMethod.RegisterProcessingFunction(std::bind(func, std::placeholders::_1, std::placeholders::_2));
    }
}

// Instantiate Mock_ISkeletonMethod and see if everything builds & runs..
TEST(Mock_ISkeletonMethod, BasicTest)
{
    // One argument
    {
        ::ara::com::testing::Mock_ISkeletonMethodArg1<OutputType, Arg0Type> mockISkeletonMethod;
        std::function<ara::core::Future<OutputType>(Arg0Type)> func = DoMagicInOut1;
        EXPECT_CALL(mockISkeletonMethod, RegisterProcessingFunction(_));
        mockISkeletonMethod.RegisterProcessingFunction(std::bind(func, std::placeholders::_1));
    }

    // Two arguments
    {
        ::ara::com::testing::Mock_ISkeletonMethodArg2<OutputType, Arg0Type, Arg1Type> mockISkeletonMethod;
        std::function<ara::core::Future<OutputType>(Arg0Type, Arg1Type)> func = DoMagicInOut2;
        EXPECT_CALL(mockISkeletonMethod, RegisterProcessingFunction(_));
        mockISkeletonMethod.RegisterProcessingFunction(std::bind(func, std::placeholders::_1, std::placeholders::_2));
    }
}

} // namespace testing
} // namespace com