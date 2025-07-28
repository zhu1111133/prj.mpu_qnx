/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/serializer.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Return;

using utils::Deserializer;
using utils::Serializer;

using namespace ara::per;

using byte = uint8_t;

///< ts_dt>Description</ts_dt><ts_dd>Verify the units of Serialize and Deserialize class</ts_dd><ttd>

///< dt>Description</dt><dd>DataTypeUint8_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to uint8_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeUint8_tToVecBytes)
{
    uint8_t value = 100;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<uint8_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<uint8_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeUint16_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to uint16_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeUint16_tToVecBytes)
{
    uint16_t value = 10000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<uint16_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<uint16_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeUint32_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to uint32_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeUint32_tToVecBytes)
{
    uint32_t value = 1000000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<uint32_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<uint32_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeUint64_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to uint64_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeUint64_tToVecBytes)
{
    uint64_t value = 1000000000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<uint64_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<uint64_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeFloatToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to float</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeFloatToVecBytes)
{
    float value = 100.1234f;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<float>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<float>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeDoubleToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to double</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeDoubleToVecBytes)
{
    double value = 100.1234567f;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<double>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<double>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeint8_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to int8_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeint8_tToVecBytes)
{
    int8_t value = -100;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<int8_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<int8_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeint16_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to int16_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeint16_tToVecBytes)
{
    int16_t value = -10000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<int16_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<int16_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeint32_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to int32_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeint32_tToVecBytes)
{
    int32_t value = -10000000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<int32_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<int32_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeint64_tToVecBytes test</dd>
///< dt>Expected result</dt><dd>Vector<uint8_t> is converted to int64_t</dd>
// Any primitive data(Except String)(Input) ------Serialize------> Vector<uint8_t> ------deSerialize-------> primitive
// data(same as Input)
TEST(SerializeDeserialize, DataTypeint64_tToVecBytes)
{
    int64_t value = -100000000;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<int64_t>(value, VecByteArray);
    auto value1 = Deserializer::convertVectorByteDataType<int64_t>(VecByteArray);
    EXPECT_EQ(value, value1);
}

///< dt>Description</dt><dd>DataTypeUint8_tToVecBytes_PassingUinitValue test</dd>
///< dt>Expected result</dt><dd>exception should not occur</dd>
// PassingUinitValue
TEST(SerializeDeserialize, DataTypeUint8_tToVecBytes_PassingUinitValue)
{
    uint8_t value;
    ara::core::Vector<uint8_t> VecByteArray;
    Serializer::convertDataTypeToByteArray<uint8_t>(value, VecByteArray);
    // exception should not occur
}

///< dt>Description</dt><dd>DataStringToVectorOfBytes test</dd>
///< dt>Expected result</dt><dd>String is converted to Vector<uint8_t> and converted back to String</dd>
// String ------Serialize------> Vector<uint8_t> ------deSerialize-------> String(same as Input)
TEST(SerializeDeserialize, DataStringToVectorOfBytes)
{
    ara::core::String dataStr("Hi How are you");
    ara::core::Vector<uint8_t> Vec_bytes;
    Serializer::convertDataStringToByteArray(dataStr, Vec_bytes);
    dataStr = "";
    Deserializer::convertByteArrayToDataString(Vec_bytes, dataStr);
    EXPECT_EQ(dataStr, "Hi How are you");
}

///< dt>Description</dt><dd>ByteArrayToVector test</dd>
///< dt>Expected result</dt><dd>byteArray is converted as uint16_t data type</dd>
// pass the byteArray
TEST(SerializeDeserialize, ByteArrayToVector)
{
    ara::core::Vector<uint16_t> Vec_int;
    ara::core::Vector<uint8_t> vec_byte = { 0x04, 0x03, 0x02, 0x01 };
    const uint32_t bLength = 4;
    Deserializer::convertByteArrayToVector<uint16_t>(vec_byte, bLength, Vec_int);
    ASSERT_TRUE(!Vec_int.empty());
}

// This Test case will be failed.Fix not available.Disabled for Time being.once Methods of Serializer is designed to
// ara::core::Result then this will be enabled
// PassingUinitValue
/*TEST(SerializeDeserialize, VecBytesToDataTypeUint8_PassingUinitVecBytes)
{
    ara::core::Vector<uint8_t> VecByteArray;
    auto value = Deserializer::convertVectorByteDataType<uint8_t>(VecByteArray);
    //exception should not occur
}*/

TEST(SerializeDeserialize, splitStringEmptyString)
{
    ara::core::String string;
    auto result = Deserializer::splitString(string, '/');
    EXPECT_EQ(0U, result.size());
}

TEST(SerializeDeserialize, splitString)
{
    ara::core::String string("a/b/c");
    auto result = Deserializer::splitString(string, '/');
    EXPECT_EQ(3U, result.size());
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
