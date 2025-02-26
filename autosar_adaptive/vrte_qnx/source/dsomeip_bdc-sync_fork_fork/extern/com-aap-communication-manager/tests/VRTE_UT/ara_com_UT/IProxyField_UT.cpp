//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/com/types.h"
#include "mocks/ara/com/Mock_IProxyField.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock-spec-builders.h>

namespace com
{
namespace testing
{
using SampleType          = uint8_t;
using SamplePointer       = ara::com::SamplePtr<const SampleType>;
using GetSampleReturnCode = ara::com::testing::Mock_IProxyField<SampleType>::GetSampleReturnCode;

using namespace ::testing;

/// @defgroup IProxyField_UT_Test IProxyField UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IProxyField_UT
///     :id: TS_UT_IProxyField
///     :status: draft
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of IProxyField.
///
///     **Test Design**
///
///         Construct a new Mock_IProxyField instance, which is derived from IProxyField, and call the various member
///         functions.
///
///     .. doxygengroup:: IProxyField_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class IProxyField_UT : public testing::Test
{
public:
    ::ara::com::testing::Mock_IProxyField<SampleType> mockIProxyField;
};

/// @addtogroup IProxyField_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call GetNewSamples.**
///
/// **Test Steps**
///  1. Mock GetSubscriptionState to return kSubscribed
///  2. Mock GetSample to return an error (kNoSample)
///
/// **Expected Result**
///  1. Expect the result to have a value of 0
///
/// @endverbatim
TEST_F(IProxyField_UT, GetNewSamples)
{
    // Call GetNewSamples and return 0 samples
    {
        EXPECT_CALL(mockIProxyField, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyField, GetSample(_))
            .WillOnce(Return(ByMove(
                ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyField.GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0U);
    }
}

} // namespace testing
} // namespace com
