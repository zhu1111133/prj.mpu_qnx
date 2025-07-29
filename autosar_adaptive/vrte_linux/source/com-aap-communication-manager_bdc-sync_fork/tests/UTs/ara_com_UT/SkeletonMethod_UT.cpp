//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      SkeletonMethod_UT.cpp
/// @brief     test cases for SkeletonMethod classes
/// @author    huy7si
//=============================================================================

#include "ara/com/SkeletonMethod.hpp"
#include "ara/core/promise.h"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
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

// Good case test for SkeletonMethodFireForget
TEST(SkeletonMethodFireForget, BasicTest)
{
    // One argument
    {
        auto mockISkeletonMethod = std::unique_ptr<::ara::com::testing::Mock_ISkeletonMethodFireForgetArg1<Arg0Type>>(
            new ::ara::com::testing::Mock_ISkeletonMethodFireForgetArg1<Arg0Type>());
        EXPECT_CALL(*mockISkeletonMethod, RegisterProcessingFunction(_));
        ::ara::com::SkeletonMethodFireForget<Arg0Type> method(std::move(mockISkeletonMethod));
        method.RegisterProcessingFunction(std::bind(DoMagicIn1, std::placeholders::_1));
    }

    // Two arguments
    {
        auto mockISkeletonMethod
            = std::unique_ptr<::ara::com::testing::Mock_ISkeletonMethodFireForgetArg2<Arg0Type, Arg1Type>>(
                new ::ara::com::testing::Mock_ISkeletonMethodFireForgetArg2<Arg0Type, Arg1Type>());
        EXPECT_CALL(*mockISkeletonMethod, RegisterProcessingFunction(_));
        ::ara::com::SkeletonMethodFireForget<Arg0Type, Arg1Type> method(std::move(mockISkeletonMethod));
        method.RegisterProcessingFunction(std::bind(DoMagicIn2, std::placeholders::_1, std::placeholders::_2));
    }
}

// Good case test for SkeletonMethod
TEST(SkeletonMethod, BasicTest)
{
    // One argument
    {
        auto mockISkeletonMethod = std::unique_ptr<::ara::com::testing::Mock_ISkeletonMethodArg1<OutputType, Arg0Type>>(
            new ::ara::com::testing::Mock_ISkeletonMethodArg1<OutputType, Arg0Type>());
        EXPECT_CALL(*mockISkeletonMethod, RegisterProcessingFunction(_));
        ::ara::com::SkeletonMethod<OutputType, Arg0Type> method(std::move(mockISkeletonMethod));
        method.RegisterProcessingFunction(std::bind(DoMagicInOut1, std::placeholders::_1));
    }

    // Two arguments
    {
        auto mockISkeletonMethod
            = std::unique_ptr<::ara::com::testing::Mock_ISkeletonMethodArg2<OutputType, Arg0Type, Arg1Type>>(
                new ::ara::com::testing::Mock_ISkeletonMethodArg2<OutputType, Arg0Type, Arg1Type>());
        EXPECT_CALL(*mockISkeletonMethod, RegisterProcessingFunction(_));
        ::ara::com::SkeletonMethod<OutputType, Arg0Type, Arg1Type> method(std::move(mockISkeletonMethod));
        method.RegisterProcessingFunction(std::bind(DoMagicInOut2, std::placeholders::_1, std::placeholders::_2));
    }
}

} // namespace testing
} // namespace com
