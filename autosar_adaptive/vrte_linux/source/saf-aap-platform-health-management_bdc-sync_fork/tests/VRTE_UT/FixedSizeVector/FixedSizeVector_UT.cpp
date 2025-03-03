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
/// @file      FixedSizeVector_UT.cpp
/// @brief     This unit test case is to verify the FixedSizeVector implementation.
//=============================================================================

#include "FixedSizeVector.hpp"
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

/// @brief Non-POD type for testing the FixedSizeVector
class TestClassX
{
public:
    TestClassX(int f_input1, int f_input2) : dataA(f_input1), dataB(f_input2)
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
    void setDataA(int f_input)
    {
        dataA = f_input;
    }
    void setDataB(int f_input)
    {
        dataB = f_input;
    }

private:
    int dataA;
    int dataB;
};

/// @brief Non-POD type that disallows copying
class TestClassNoCopy
{
public:
    TestClassNoCopy(int f_input1) : data(f_input1)
    {
    }
    int getData(void)
    {
        return data;
    }
    int getData(void) const
    {
        return data;
    }
    void setData(int f_input)
    {
        data = f_input;
    }

    TestClassNoCopy(TestClassNoCopy&& f_input_r)
    {
        *this = std::move(f_input_r);
    }
    TestClassNoCopy& operator=(TestClassNoCopy&& f_input_r)
    {
        this->data = f_input_r.data;
        f_input_r.data = 0;
        return *this;
    }
    /// @brief No default constructor
    TestClassNoCopy() = delete;
    /// @brief No copy constructor
    TestClassNoCopy(const TestClassNoCopy&) = delete;
    /// @brief No copy assignment
    TestClassNoCopy operator=(const TestClassNoCopy&) = delete;

private:
    int data;
};
}  // namespace

TEST(FixedSizeVector_UT, VerifyConstructionWithVectorLength)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.emplace_back(100);
    testBuffer.emplace_back(200);
    testBuffer.emplace_back(300);

    ASSERT_EQ(testBuffer.front(), 100);
    ASSERT_EQ(testBuffer.back(), 300);
    ASSERT_EQ(testBuffer[1], 200);
    ASSERT_EQ(testBuffer.size(), 3);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
}

TEST(FixedSizeVector_UT, VerifyMoveConstructionWithFixedSizeVector)
{
    TEST_BUFFER_CAPACITY = 5;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.emplace_back(100);
    testBuffer.emplace_back(200);
    testBuffer.emplace_back(300);
    common::FixedSizeVector<int> testMoveBuffer(std::move(testBuffer));

    ASSERT_EQ(testBuffer.size(), 0);
    ASSERT_EQ(testMoveBuffer.size(), 3);
    ASSERT_EQ(testMoveBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testMoveBuffer.front(), 100);
    ASSERT_EQ(testMoveBuffer.back(), 300);
}

TEST(FixedSizeVector_UT, VerifyMoveAssignmentWithFixedSizeVector)
{
    TEST_BUFFER_CAPACITY = 5;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.emplace_back(100);
    testBuffer.emplace_back(200);
    testBuffer.emplace_back(300);
    common::FixedSizeVector<int> testMoveBuffer = std::move(testBuffer);
    ASSERT_EQ(testBuffer.size(), 0);
    ASSERT_EQ(testMoveBuffer.size(), 3);
    ASSERT_EQ(testMoveBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testMoveBuffer.front(), 100);
    ASSERT_EQ(testMoveBuffer.back(), 300);
}

TEST(FixedSizeVector_UT, VerifyMoveAssignmentWithSameSourceAndTarget)
{
    TEST_BUFFER_CAPACITY = 5;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.emplace_back(100);
    testBuffer.emplace_back(200);
    testBuffer.emplace_back(300);

    testBuffer = std::move(testBuffer);
    ASSERT_EQ(testBuffer.size(), 3);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.front(), 100);
    ASSERT_EQ(testBuffer.back(), 300);
}

TEST(FixedSizeVector_UT, VerifyMoveConstructionWithAraCoreVector)
{
    TEST_BUFFER_CAPACITY = 5;
    ara::core::Vector<int> testVector{};
    testVector.reserve(TEST_BUFFER_CAPACITY);
    testVector.emplace_back(100);
    testVector.emplace_back(200);
    testVector.emplace_back(300);
    common::FixedSizeVector<int> testMoveBuffer(std::move(testVector));
    ASSERT_EQ(testVector.size(), 0);
    ASSERT_EQ(testMoveBuffer.size(), 3);
    ASSERT_EQ(testMoveBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testMoveBuffer.front(), 100);
    ASSERT_EQ(testMoveBuffer.back(), 300);
}

TEST(FixedSizeVector_UT, VerifyMoveAssignmentWithAraCoreVector)
{
    TEST_BUFFER_CAPACITY = 5;
    ara::core::Vector<int> testVector{};
    testVector.reserve(TEST_BUFFER_CAPACITY);
    testVector.emplace_back(100);
    testVector.emplace_back(200);
    testVector.emplace_back(300);
    common::FixedSizeVector<int> testMoveBuffer = std::move(testVector);
    ASSERT_EQ(testVector.size(), 0);
    ASSERT_EQ(testMoveBuffer.size(), 3);
    ASSERT_EQ(testMoveBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testMoveBuffer.front(), 100);
    ASSERT_EQ(testMoveBuffer.back(), 300);
}

TEST(FixedSizeVector_UT, VerifyCallToFront)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    ASSERT_EQ(testBuffer.front(), 100);

    testBuffer.front() = 300;
    ASSERT_EQ(testBuffer[0], 300);
}

TEST(FixedSizeVector_UT, VerifyCallToBack)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    ASSERT_EQ(testBuffer.back(), 200);

    testBuffer.back() = 500;
    ASSERT_EQ(testBuffer[1], 500);
}

TEST(FixedSizeVector_UT, VerifyCallToFrontWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer.front(), 100);
}

TEST(FixedSizeVector_UT, VerifyCallToBackWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer.back(), 200);
}

TEST(FixedSizeVector_UT, VerifyCallToFrontWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer.front());
}

TEST(FixedSizeVector_UT, VerifyCallToBackWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer.back());
}

TEST(FixedSizeVector_UT, VerifyVectorAccessWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer[0]);
}

TEST(FixedSizeVector_UT, VerifyVectorAccessWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer[0], 100);
}

TEST(FixedSizeVector_UT, VerifyBufferClear)
{
    TEST_BUFFER_CAPACITY = 10;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        testBuffer.emplace_back(10 * i);
    }

    testBuffer.clear();
    ASSERT_EQ(testBuffer.size(), 0);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
}

TEST(FixedSizeVector_UT, VerifyPushBackWithLValues)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    int inputData = 0;

    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        inputData = 10 * static_cast<int>(i);
        ASSERT_EQ(testBuffer.push_back(inputData), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), 90);
    ASSERT_EQ(testBuffer[4], 40);
}

TEST(FixedSizeVector_UT, VerifyPushBackWithRValueReferences)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    int inputData = 10;

    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.push_back(inputData * static_cast<int>(i)), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), 90);
    ASSERT_EQ(testBuffer[4], 40);
}

TEST(FixedSizeVector_UT, VerifyPushBackBeyondSize)
{
    size_t TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    int inputData = 10;
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.push_back(inputData * static_cast<int>(i)), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);

    // push lvalue beyond size returns false, while size and capacity are unchanged
    inputData = 100;
    ASSERT_EQ(testBuffer.push_back(inputData), false);
    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);

    // push rvalue beyond size returns false, size and capacity are unchanged
    ASSERT_EQ(testBuffer.push_back(std::move(inputData)), false);
    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
}

TEST(FixedSizeVector_UT, VerifyEmplaceBack)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), 90);
    ASSERT_EQ(testBuffer[4], 40);
}

TEST(FixedSizeVector_UT, VerifyWithNonPODType)
{
    TEST_BUFFER_CAPACITY = 10U;
    TestClassX inputTestClassX(0, 0);
    common::FixedSizeVector<TestClassX> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        inputTestClassX.setDataA(10 * static_cast<int>(i));
        inputTestClassX.setDataB(20 * static_cast<int>(i));
        ASSERT_EQ(testBuffer.push_back(inputTestClassX), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.begin()->getDataA(), 0);
    auto lastElement = testBuffer.end() - 1;
    ASSERT_EQ(lastElement->getDataA(), 90);
    ASSERT_EQ(lastElement->getDataB(), 180);
    ASSERT_EQ(testBuffer.front().getDataA(), 0);
    ASSERT_EQ(testBuffer.front().getDataB(), 0);
    ASSERT_EQ(testBuffer.back().getDataA(), 90);
    ASSERT_EQ(testBuffer.back().getDataB(), 180);
    ASSERT_EQ(testBuffer[4].getDataA(), 40);
    ASSERT_EQ(testBuffer[4].getDataB(), 80);
}

TEST(FixedSizeVector_UT, VerifyWithNonPODWithoutCopyConstruction)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<TestClassNoCopy> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.begin()->getData(), 0);
    auto lastElement = testBuffer.end() - 1;
    ASSERT_EQ(lastElement->getData(), 90);
    ASSERT_EQ(testBuffer.front().getData(), 0);
    ASSERT_EQ(testBuffer.back().getData(), 90);
    ASSERT_EQ(testBuffer[4].getData(), 40);
}

TEST(FixedSizeVector_UT, VerifyConstAccessWithNonPODWithoutCopyConstruction)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<TestClassNoCopy> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    const common::FixedSizeVector<TestClassNoCopy> constTestBuffer(std::move(testBuffer));

    ASSERT_EQ(constTestBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(constTestBuffer.capacity(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(constTestBuffer.cbegin()->getData(), 0);
    auto lastConstElement = constTestBuffer.cend() - 1;
    ASSERT_EQ(lastConstElement->getData(), 90);
    ASSERT_EQ(constTestBuffer.front().getData(), 0);
    ASSERT_EQ(constTestBuffer.back().getData(), 90);
    ASSERT_EQ(constTestBuffer[4].getData(), 40);
}

TEST(FixedSizeVector_UT, VerifyEmplaceBackBeyondSize)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);

    // push beyond size leads to return value as false, while size and capacity are unchanged
    ASSERT_EQ(testBuffer.emplace_back(100), false);
    ASSERT_EQ(testBuffer.size(), TEST_BUFFER_CAPACITY);
    ASSERT_EQ(testBuffer.capacity(), TEST_BUFFER_CAPACITY);
}

TEST(FixedSizeVector_UT, VerifyBufferIterators)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(i), true);
    }
    for (common::FixedSizeVector<int>::BufferIterator iterator = testBuffer.begin(); iterator != testBuffer.end();
         iterator++)
    {
        *iterator = 125;
    }
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer[i], 125);
    }
}

TEST(FixedSizeVector_UT, VerifyConstBufferIterators)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    for (size_t i = 0; i < TEST_BUFFER_CAPACITY; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(125), true);
    }
    int countItems = 0;  // verify if all elements are visited using the iterator
    for (common::FixedSizeVector<int>::ConstBufferIterator constIterator = testBuffer.cbegin();
         constIterator != testBuffer.cend(); constIterator++)
    {
        ASSERT_EQ(*constIterator, 125);
        countItems++;
    }
    ASSERT_EQ(countItems, TEST_BUFFER_CAPACITY);
}

TEST(FixedSizeVector_UT, VerifyBufferIteratorsWithEmptyBuffer)
{
    TEST_BUFFER_CAPACITY = 10U;
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);

    // For empty buffers, begin iterator should be equal to end iterator
    ASSERT_EQ(testBuffer.begin(), testBuffer.end());
    ASSERT_EQ(testBuffer.cbegin(), testBuffer.cend());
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
