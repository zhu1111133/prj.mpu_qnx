//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      LockedVector_UT.cpp
/// @brief     This unit test case is to verify the FixedSizeVector implementation.
//=============================================================================

#include "LockedVector.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{
namespace fixedsizebuffer_ut
{

using namespace bosch::vrte::saf;

namespace
{
size_t TEST_BUFFER_CAPACITY = 10U;

class TestClassA
{
public:
    TestClassA(int f_input1, int f_input2) : dataA(f_input1), dataB(f_input2)
    {
    }
    int getDataA(void)
    {
        return dataA;
    }
    int getDataB(void)
    {
        return dataB;
    }

private:
    int dataA;
    int dataB;
};
}  // namespace

TEST(LockedVector_UT, VerifyConstructionWithFixedSizeVector)
{
    common::FixedSizeVector<int> inputBuffer(TEST_BUFFER_CAPACITY);
    ASSERT_EQ(inputBuffer.emplace_back(100), true);
    ASSERT_EQ(inputBuffer.emplace_back(200), true);
    ASSERT_EQ(inputBuffer.emplace_back(300), true);

    common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.size(), 3);
    ASSERT_EQ(testBuffer.front(), 100);
    ASSERT_EQ(testBuffer.back(), 300);
}

TEST(LockedVector_UT, VerifyConstructionWithAraCoreVector)
{
    TEST_BUFFER_CAPACITY = 5;
    ara::core::Vector<int> inputBuffer{};
    inputBuffer.reserve(TEST_BUFFER_CAPACITY);
    inputBuffer.emplace_back(100);
    inputBuffer.emplace_back(200);
    inputBuffer.emplace_back(300);

    common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.size(), 3);
    ASSERT_EQ(testBuffer.front(), 100);
    ASSERT_EQ(testBuffer.back(), 300);
}

TEST(LockedVector_UT, VerifyCallToFront)
{
    TEST_BUFFER_CAPACITY = 5;
    ara::core::Vector<int> inputBuffer{};
    inputBuffer.reserve(TEST_BUFFER_CAPACITY);
    inputBuffer.emplace_back(100);
    inputBuffer.emplace_back(200);
    inputBuffer.emplace_back(300);

    common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.front(), 100);
    testBuffer.front() = 1000;
    ASSERT_EQ(testBuffer.front(), 1000);
}

TEST(LockedVector_UT, VerifyCallToBack)
{
    TEST_BUFFER_CAPACITY = 5;
    ara::core::Vector<int> inputBuffer{};
    inputBuffer.reserve(TEST_BUFFER_CAPACITY);
    inputBuffer.emplace_back(100);
    inputBuffer.emplace_back(200);
    inputBuffer.emplace_back(300);

    common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.back(), 300);
    testBuffer.back() = 500;
    ASSERT_EQ(testBuffer.back(), 500);
}

TEST(LockedVector_UT, VerifyCallToFrontWithConst)
{
    common::FixedSizeVector<int> inputBuffer(10);
    inputBuffer.push_back(100);
    inputBuffer.push_back(200);

    const common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.front(), 100);
}

TEST(LockedVector_UT, VerifyCallToBackWithConst)
{
    common::FixedSizeVector<int> inputBuffer(10);
    inputBuffer.push_back(100);
    inputBuffer.push_back(200);
    const common::LockedVector<int> testBuffer(std::move(inputBuffer));
    ASSERT_EQ(testBuffer.back(), 200);
}

TEST(LockedVector_UT, VerifyBufferIterators)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> inputBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(inputBuffer.emplace_back(125), true);
    }

    common::LockedVector<int> testBuffer(std::move(inputBuffer));
    for (common::LockedVector<int>::BufferIterator iterator = testBuffer.begin(); iterator != testBuffer.end();
         iterator++)
    {
        *iterator = 125;
    }
    ASSERT_EQ(testBuffer.front(), 125);
    ASSERT_EQ(testBuffer.back(), 125);
}

TEST(LockedVector_UT, VerifyConstBufferIterators)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> inputBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(inputBuffer.emplace_back(125), true);
    }

    const common::LockedVector<int> testBuffer(std::move(inputBuffer));
    int countItems = 0;  // verify if all elements are visited using the iterator
    for (common::LockedVector<int>::ConstBufferIterator constIterator = testBuffer.cbegin();
         constIterator != testBuffer.cend(); constIterator++)
    {
        ASSERT_EQ(*constIterator, 125);
        countItems++;
    }
    ASSERT_EQ(countItems, TEST_BUFFER_CAPACITY);
}

TEST(LockedVector_UT, VerifyBufferIteratorsWithEmptyBuffer)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> inputBuffer(TEST_BUFFER_CAPACITY);
    const common::LockedVector<int> testBuffer(std::move(inputBuffer));

    // For empty buffers, begin iterator should be equal to end iterator
    ASSERT_EQ(testBuffer.cbegin(), testBuffer.cend());
}

TEST(LockedVector_UT, VerifyMultipleLockedVectors)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> inputBufferA(TEST_BUFFER_CAPACITY);
    inputBufferA.push_back(100);
    inputBufferA.push_back(200);
    inputBufferA.push_back(300);
    common::FixedSizeVector<int> inputBufferB(TEST_BUFFER_CAPACITY);
    inputBufferB.push_back(1);
    inputBufferB.push_back(2);
    inputBufferB.push_back(3);
    const common::LockedVector<int> testBufferA(std::move(inputBufferA));
    const common::LockedVector<int> testBufferB(std::move(inputBufferB));

    // For empty buffers, begin iterator should be equal to end iterator
    ASSERT_EQ(testBufferA.front(), 100);
    ASSERT_EQ(testBufferA.back(), 300);
    ASSERT_EQ(testBufferB.front(), 1);
    ASSERT_EQ(testBufferB.back(), 3);
}

}  // namespace fixedsizebuffer_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
