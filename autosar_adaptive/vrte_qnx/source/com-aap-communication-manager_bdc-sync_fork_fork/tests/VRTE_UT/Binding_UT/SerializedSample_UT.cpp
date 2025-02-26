//==============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// COM Mocks
#include "mocks/com/serializer/Mock_IDeserializer.hpp"

// Unit Under Test
#include "binding/SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace binding
{
namespace testing
{
using namespace ::testing;
using namespace ::com::serializer;
using namespace ::com::serializer::testing;

/// @defgroup SerializedSample_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SerializedSample_UT
///     :id: TS_UT_SerializedSample
///     :status: accepted
///     :tests: SC_COM_BINDING
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SerializedSample.
///
///     **Test Design**
///
///         Check the size limit for shifting the acquired data position.
///
///     .. doxygengroup:: SerializedSample_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class SerializedSample_UT : public ::testing::Test
{
};

/// @addtogroup SerializedSample_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call function to get data at the specified position when data position maxsize over.**
///
/// **Test Steps**
///  1. Create object of SerializedSample.
///  2. Call function to get data at the specified position when data position maxsize over.
///
/// **Expected Result**
///  Returned data pointer is nullptr.
///
/// @endverbatim
TEST_F(SerializedSample_UT, getDataAtTheSpecifiedPositionMaxsizeOver)
{
    binding::SerializedSample sample;
    uint8_t* data = sample.data(std::numeric_limits<size_t>::max());

    EXPECT_EQ(nullptr, data);
}

/// @addtogroup SerializedSample_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call function to get const data at the specified position when data position maxsize over.**
///
/// **Test Steps**
///  1. Create const object of SerializedSample.
///  2. Call function to get const data at the specified position when data position maxsize over.
///
/// **Expected Result**
///  Returned const data pointer is nullptr.
///
/// @endverbatim
TEST_F(SerializedSample_UT, getConstDataAtTheSpecifiedPositionMaxsizeOver)
{
    const binding::SerializedSample constSample;
    const uint8_t* constData = constSample.data(std::numeric_limits<size_t>::max());

    EXPECT_EQ(nullptr, constData);
}

} // namespace testing
} // namespace binding
} // namespace com
