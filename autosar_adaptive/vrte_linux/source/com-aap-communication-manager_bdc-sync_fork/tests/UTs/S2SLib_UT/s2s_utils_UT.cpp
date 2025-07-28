#include "s2s_utils.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace s2s
{
namespace testing
{
TEST(ValidateS2SUtils, TestGetNewPosition)
{
    PduPosition position;
    position = getNewPosition(7, 8, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 0);
    position = getNewPosition(7, 16, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 0);
    position = getNewPosition(7, 24, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 0);
    position = getNewPosition(7, 32, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 3 && position.PduBit == 0);
    position = getNewPosition(15, 8, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 0);
    position = getNewPosition(15, 16, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 0);
    position = getNewPosition(7, 7, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 1);
    position = getNewPosition(15, 3, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 8, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 6);
    position = getNewPosition(5, 7, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(5, 9, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 10, ByteOrderEnum::mostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 4);

    position = getNewPosition(0, 8, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 7);
    position = getNewPosition(0, 16, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(0, 24, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 7);
    position = getNewPosition(0, 32, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 3 && position.PduBit == 7);
    position = getNewPosition(8, 8, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(8, 16, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 7);
    position = getNewPosition(0, 7, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 6);
    position = getNewPosition(8, 3, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 2);
    position = getNewPosition(5, 8, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 4);
    position = getNewPosition(5, 7, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 3);
    position = getNewPosition(5, 9, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 10, ByteOrderEnum::mostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 6);
}
} // namespace testing
} // namespace s2s
} // namespace com
