#include <gtest/gtest.h>
#define private public
#define protected public
#include "Buffer.h"

TEST(BufferTest, ReadableBytesTest)
{
    Buffer buffer;
    EXPECT_EQ(buffer.readableBytes(), 0);

    buffer.hasWritten(10);
    EXPECT_EQ(buffer.readableBytes(), 10);
}

TEST(BufferTest, WritableBytesTest)
{
    Buffer buffer;
    int initialWritable = buffer.writableBytes();

    buffer.hasWritten(10);
    EXPECT_EQ(buffer.writableBytes(), initialWritable - 10);
}

TEST(BufferTest, RetrieveTest)
{
    Buffer buffer;
    buffer.hasWritten(10);
    buffer.retrieve(5);
    EXPECT_EQ(buffer.readableBytes(), 5);
}