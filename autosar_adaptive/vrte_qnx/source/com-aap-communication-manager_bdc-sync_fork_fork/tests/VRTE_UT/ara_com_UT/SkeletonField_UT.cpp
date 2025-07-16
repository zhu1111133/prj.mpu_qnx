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

#include "mocks/ara/com/Mock_ISkeletonField.hpp"

#include "gtest/gtest.h"

#define private public
#include "ara/com/SkeletonField.hpp"
#undef private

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

/// @defgroup SkeletonField_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonField_UT
///     :id: TS_UT_SkeletonField
///     :status: accepted
///     :tests: SWS_CM_EXT_00114_1, SWS_CM_EXT_00116_1
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Unit tests for SkeletonField.
///
///     **Test Design**
///
///       Check the various member functions of SkeletonField.
///
///         .. doxygengroup:: SkeletonField_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

/// @addtogroup SkeletonField_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the signature of RegisterGetHandler & RegisterSetHandler is as expected**
///
/// **Test Steps**
///   1. Check the function signature of RegisterGetHandler.
///   2. Check the function signature of RegisterSetHandler.
///
/// **Expected Result:**
///  1. The return type is ara::core::Result<void> and argument type is std::function<ara::core::Future<FieldType>()>.
///  2. The return type is ara::core::Result<void> and argument type is std::function<ara::core::Future<FieldType>(const
///     FieldType&)>.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00114_1]}
// @ID{[SWS_CM_EXT_00116_1]}
TEST(SkeletonField_UT, RegisterHandler_Signatures)
{
    EXPECT_TRUE((std::is_same<decltype(std::declval<::ara::com::SkeletonField<FieldType>>().RegisterGetHandler(
                                  std::declval<std::function<ara::core::Future<FieldType>()>>())),
                              ::ara::core::Result<void>>::value));

    EXPECT_TRUE((std::is_same<decltype(std::declval<::ara::com::SkeletonField<FieldType>>().RegisterSetHandler(
                                  std::declval<std::function<ara::core::Future<FieldType>(const FieldType&)>>())),
                              ::ara::core::Result<void>>::value));
}

/// @addtogroup SkeletonField_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that function calls are redirected as expected**
///
/// **Test Steps**
///  1. Call the Field's API functions.
///
/// **Expected Result**
///  The impl mock is called.
///
/// @endverbatim
TEST(SkeletonField_UT, FunctionRedirection)
{
    // Move a mock into the front end and test it
    ara::com::UniquePtr<::ara::com::testing::Mock_ISkeletonField<SampleType>> tmp(
        new ::ara::com::testing::Mock_ISkeletonField<SampleType>());
    auto mockISkeletonField = tmp.get();
    ::ara::com::SkeletonField<SampleType> skeletonField(std::move(tmp));

    EXPECT_CALL(*mockISkeletonField, RegisterGetHandler(_))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    ::ara::core::Result<void> result = skeletonField.RegisterGetHandler(std::function<ara::core::Future<FieldType>()>{});
    EXPECT_TRUE(result.HasValue());

    EXPECT_CALL(*mockISkeletonField, RegisterSetHandler(_))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    result = skeletonField.RegisterSetHandler(std::function<ara::core::Future<FieldType>(const FieldType& value)>{});
    EXPECT_TRUE(result.HasValue());

    EXPECT_CALL(*mockISkeletonField, Update(_)).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    result = skeletonField.Update(42);
    EXPECT_TRUE(result.HasValue());
}

/**
 * @test Compile-time test for method existence
 *
 * This is a compile-time check to test whether methods are really absent when not configured.
 *
 * @remark This test relies on the condition that the class is really using its internal API
 * to conditionally compile the methods. It is not possible to directly check for the existence
 * of the methods, because the decltype operator required in the checker template would need to
 * explicitly define the enabler condition.
 */
using FieldNoGetter = ara::com::SkeletonField<SampleType, false, true, true>;
static_assert(FieldNoGetter::HasAllocate(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoGetter::HasRegisterGetHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasRegisterSetHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasUpdate(), "Method's existence doesn't match expectation.");

using FieldNoSetter = ara::com::SkeletonField<SampleType, true, false, true>;
static_assert(FieldNoSetter::HasAllocate(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasRegisterGetHandler(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoSetter::HasRegisterSetHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasUpdate(), "Method's existence doesn't match expectation.");

using FieldNoNotifier = ara::com::SkeletonField<SampleType, true, true, false>;
static_assert(!FieldNoNotifier::HasAllocate(), "Method's existence doesn't match expectation.");
static_assert(FieldNoNotifier::HasRegisterGetHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoNotifier::HasRegisterSetHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoNotifier::HasUpdate(), "Method's existence doesn't match expectation.");

} // namespace testing
} // namespace com
