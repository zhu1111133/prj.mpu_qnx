//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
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

/// @defgroup SkeletonEvent_UT_Test SkeletonEvent UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonEvent_UT
///     :id: TS_UT_SkeletonEvent
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SkeletonEvent.
///
///     **Test Design**
///
///         Construct a new SkeletonEvent instance and call the various member functions.
///
///     .. doxygengroup:: SkeletonEvent_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim

/// @addtogroup SkeletonEvent_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Function redirection of the skeleton event front end to the implementation.**
///
/// **Test Steps**
///  1. Create a SkeletonEvent
///  2. Send a sample value
///  3. Send a SampleAllocateePtr
///  4. Call allocate
///
/// **Expected Result**
///  1. Step 2: Expect the result to have a value
///  2. Step 3: Expect the result to have a value
///  3. Step 4: Expect the result to have a value
///
/// @endverbatim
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
