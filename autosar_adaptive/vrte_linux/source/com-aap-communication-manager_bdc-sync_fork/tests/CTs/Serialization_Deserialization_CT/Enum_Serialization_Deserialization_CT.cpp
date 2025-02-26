#include "gtest/gtest.h"

#define UNIT_TESTING 1
#include "com/testing/ct/ser_der/iappct_serializer.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::ser_der::iappct_SD;

///
/// @defgroup CT_Enum_Serialization_Deserialization_tests Enum serialization/deserialization tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Enum_Serialization_Deserialization_CT
///     :id: TS_CT_Enum_Serialization_Deserialization
///     :status: accepted
///     :tests: PRS_SOMEIP_00705, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of serialization/deserialization of enum is working correctly.
///
///         .. doxygengroup:: CT_Enum_Serialization_Deserialization_Test_Cases
///             :project: VRTE
/// @endverbatim
class Enum_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Enum_Serialization_Deserialization_CT()
    {
    }

public:
    Serializer_enumDataCT serializer_;
    Deserializer_enumDataCT deserializer_;
};

TEST_F(Enum_Serialization_Deserialization_CT, ComputeSerializedSize0)
{
    // configured basetype is uint16_t
    enumData testData;
    EXPECT_EQ(serializer_.computeSerializedSize(&testData), 2);
}

/// @addtogroup CT_Enum_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of enum data**
///
/// **Test Steps**
///
///     #. Call serialize function with enum data
///     #. Check the buffer data after the serialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The buffer data after the serialization is correct
///
/// @endverbatim
TEST_F(Enum_Serialization_Deserialization_CT, SerializeTargetBufferOK4)
{
    enumData testData = enumData::yesterday;
    uint8_t buffer[2];
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 0);
    EXPECT_EQ(buffer[1], 0);
    testData = enumData::today;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 2);
    EXPECT_EQ(buffer[1], 2);
    testData = enumData::tomorrow;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 80);
    EXPECT_EQ(buffer[1], 78);
    testData = enumData::never;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 56);
    EXPECT_EQ(buffer[1], 16);
}

} // namespace testing
} // namespace templates
} // namespace com
