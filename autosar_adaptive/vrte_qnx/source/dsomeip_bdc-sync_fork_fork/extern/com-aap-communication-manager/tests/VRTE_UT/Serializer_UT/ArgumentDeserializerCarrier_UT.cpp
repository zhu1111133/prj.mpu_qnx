//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// Unit Under Test
#include "ArgumentDeserializerCarrier.hpp"

// COM Mocks
#include "mocks/com/serializer/Mock_IDeserializer.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
/// @defgroup UT_ArgumentDeserializerCarrier_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ArgumentDeserializerCarrier_UT
///     :id: TS_ArgumentDeserializerCarrierUT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Test that ArgumentDeserializerCarrier is correct.
///
///     **Test Design**
///
///         Call ArgumentDeserializerCarrier constructor, and check that the instance is correctly created.
///
///         .. doxygengroup:: ArgumentDeserializerCarrier_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ArgumentDeserializerCarrier_UT : public ::testing::Test
{
public:
};

/// @addtogroup ArgumentDeserializerCarrier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ArgumentDeserializerCarrier constructor is correctly create instance**
///
/// **Test Steps**
///  1. Create ArgumentDeserializerCarrier instance.
///
/// **Expected Result**
///  1. Instance is created.
///
/// @endverbatim
TEST_F(ArgumentDeserializerCarrier_UT, ArgumentDeserializerCarrierCtor)
{
    auto deserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next         = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    auto adc          = UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>>{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(deserializer), std::move(next))};

    ASSERT_NE(adc, nullptr);
}

} // namespace testing
} // namespace serializer
} // namespace com
