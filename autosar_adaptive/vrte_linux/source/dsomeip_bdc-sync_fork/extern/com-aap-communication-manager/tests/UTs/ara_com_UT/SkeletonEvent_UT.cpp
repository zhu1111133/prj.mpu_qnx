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

#include "ara/com/SkeletonEvent.hpp"
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"

#include "gtest/gtest.h"
#include <memory>
#include <stdlib.h>
#include <string>

namespace com
{
namespace testing
{
using SampleType         = uint8_t;
using FieldType          = SampleType;
using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;
using namespace ::testing;

/** \test Function redirection of the skeleton event front end to the implementation */
TEST(SkeletonEvent, FunctionRedirection)
{
    // Move a mock into the front end and test it
    ara::com::UniquePtr<::ara::com::testing::Mock_ISkeletonEvent<SampleType>> tmp(
        new ::ara::com::testing::Mock_ISkeletonEvent<SampleType>());
    auto mockISkeletonEvent = tmp.get();
    ::ara::com::SkeletonEvent<SampleType> skeletonEvent(std::move(tmp));

    EXPECT_CALL(*mockISkeletonEvent, Send(An<const SampleType&>()))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    ::ara::core::Result<void> result = skeletonEvent.Send(42);
    EXPECT_TRUE(result.HasValue());

    EXPECT_CALL(*mockISkeletonEvent, Send(An<SampleAllocateePtr>()))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    result = skeletonEvent.Send(SampleAllocateePtr());
    EXPECT_TRUE(result.HasValue());

    // Allocate method is stubbed instead of mocked
    auto allocateResult = skeletonEvent.Allocate();
    EXPECT_TRUE(allocateResult.HasValue());
}

} // namespace testing
} // namespace com
