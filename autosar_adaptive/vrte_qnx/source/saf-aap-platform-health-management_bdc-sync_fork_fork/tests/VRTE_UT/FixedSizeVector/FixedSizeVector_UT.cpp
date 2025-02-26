//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//================================================================================

#include "FixedSizeVector.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{
namespace fixedsizevector_ut
{
using namespace bosch::vrte::saf;

// clang-format off
/// @brief Unit Test of FixedSizeVector class
///
/// @page FixedSizeVectorUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FixedSizeVector_UT
///     :id: TS_CT_TS_UT_COMMON-FixedSizeVector
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///        Verify the behaviour of the FixedSizeVector interface.
///
///     **Test Design**
///
///        Google test for FixedSizeVector class.
///
///     **Test Method Rationales**
///
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | Method                  | Test Method     | Details                           | Test case reference                                             |
///        +=========================+=================+===================================+=================================================================+
///        | FixedSizeVector(length) | Boundary,       | | - min: 1                        | | `VerifyFixedSizeVectorConstructionWithVectorLength`_          |
///        |                         | Fault Injection,| | - mid: 100                      | | `VerifyFixedSizeVectorConstructionWithVectorLength`_          |
///        |                         | Interface       | | - max: (exemplary) 1.000.000    | | `VerifyFixedSizeVectorConstructionWithVectorLength`_          |
///        |                         |                 | | - Error: Pass through exception | | `VerifyFixedSizeVectorExceptionPassThrough`_                  |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | FixedSizeVector(&&)     | Interface       | | - FixedSizeVector               | | `VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector`_   |
///        |                         |                 | | - ara::core::Vector             | | `VerifyFixedSizeVectorMoveConstructionWithAraCoreVector`_     |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | operator=(&&)           | Interface       | | - FixedSizeVector               | | `VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector`_     |
///        |                         |                 | |                                 | | `VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget`_ |
///        |                         |                 | | - ara::core::Vector             | | `VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector`_       |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | clear()                 | Interface       | | - No details                    | | `VerifyFixedSizeVectorBufferClear`_                           |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | emplace_back(&&)        | Equivalence,    | | - success                       | |                                                               |
///        |                         | Interface,      | |   - POD type                    | | `VerifyFixedSizeVectorEmplaceBack`_                           |
///        |                         | Fault Injection | |   - Non-POD type: 1 arg         | | `VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction`_     |
///        |                         |                 | |   - Non-POD type: multiple arg  | | `VerifyFixedSizeVectorWithNonPODType`_                        |
///        |                         |                 | | - Error: Vector is full         | | `VerifyFixedSizeVectorEmplaceBackBeyondSize`_                 |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | push_back(&)            | Equivalence,    | | - success                       | |                                                               |
///        |                         | Interface,      | |   - POD type                    | | `VerifyFixedSizeVectorPushBackWithLValues`_                   |
///        |                         | Fault Injection | |   - Non-POD type                | | `VerifyFixedSizeVectorWithNonPODType`_                        |
///        |                         |                 | | - Error: Vector is full         | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | push_back(&&)           | Interface,      | | - success                       | | `VerifyFixedSizeVectorPushBackWithRValueReferences`_          |
///        |                         | Fault Injection | | - Error: Vector is full         | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | front()                 | Equivalence,    | | - Empty Vector                  | | `VerifyFixedSizeVectorAccessEmptyBuffer`_                     |
///        |                         | Interface       | | - Non-Empty Vector              | | `VerifyFixedSizeVectorCallToFront`_ ,                         |
///        |                         |                 | |                                 | | `VerifyFixedSizeVectorCallToFrontWithConst`_                  |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | back()                  | Equivalence,    | | - Empty Vector                  | | `VerifyFixedSizeVectorAccessEmptyBuffer`_                     |
///        |                         | Interface       | | - Non-Empty Vector              | | `VerifyFixedSizeVectorCallToBack`_ ,                          |
///        |                         |                 | |                                 | | `VerifyFixedSizeVectorCallToBackWithConst`_                   |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | operator[]              | Equivalence,    | | - Empty Vector                  | | `VerifyFixedSizeVectorAccessEmptyBuffer`_                     |
///        |                         | Interface       | | - Non-Empty Vector              | | `VerifyFixedSizeVectorBufferIterators`_ ,                     |
///        |                         |                 | |                                 | | `VerifyFixedSizeVectorAccessWithConst`_                       |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | iterators               | Equivalence,    | | - Empty Vector                  | | `VerifyFixedSizeVectorAccessEmptyBuffer`_                     |
///        |                         | Interface       | | - Non-Empty Vector              | | `VerifyFixedSizeVectorBufferIterators`_ ,                     |
///        |                         |                 | |                                 | | `VerifyFixedSizeVectorConstBufferIterators`_                  |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | size()                  | Boundary,       | | - min: 1                        | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        |                         | Interface       | | - mid: 100                      | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        |                         |                 | | - max: (exemplary) 1.000.000    | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | capacity()              | Boundary,       | | - min: 1                        | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        |                         | Interface       | | - mid: 100                      | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        |                         |                 | | - max: (exemplary) 1.000.000    | | `VerifyFixedSizeVectorPushBackBeyondSize`_                    |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///
///     Additional testing with non-POD types:
///         - `VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction`_
///
///     As there are no dedicated requirements for this data structure, requirements based testing method is not
///     applicable.
///
///     .. doxygenpage:: FixedSizeVectorUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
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

    TestClassNoCopy(TestClassNoCopy&& f_input_r) noexcept
    {
        *this = std::move(f_input_r);
    }
    TestClassNoCopy& operator=(TestClassNoCopy&& f_input_r) noexcept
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

class FixedSizeVector_UT : public ::testing::Test
{
};

// start_VerifyFixedSizeVectorExceptionPassThrough
static_assert(std::is_nothrow_constructible<common::FixedSizeVector<int>>::value == false,
              "FixedSizeVector constructor is not noexcept(false)");
// end_VerifyFixedSizeVectorExceptionPassThrough

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorExceptionPassThrough`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorExceptionPassThrough
///        :end-before: end_VerifyFixedSizeVectorExceptionPassThrough
///
///
/// All parameterized tests (TEST_P(FixedSizeVector_UT_paramSize ...)) are using the following Vector length:
///     - 1
///     - 100
///     - 1.000.000
///
/// @endverbatim
/// @}

class FixedSizeVector_UT_paramSize : public ::testing::WithParamInterface<size_t>, public FixedSizeVector_UT
{
};

INSTANTIATE_TEST_SUITE_P(Boundary, FixedSizeVector_UT_paramSize, testing::Values(1, 100, 1000000),
                         [](const ::testing::TestParamInfo<FixedSizeVector_UT_paramSize::ParamType>& info) {
                             const std::string name{std::to_string(info.param)};
                             return name;
                         });

// start_VerifyFixedSizeVectorConstructionWithVectorLength
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorConstructionWithVectorLength)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    ASSERT_TRUE(testBuffer.emplace_back(100));
    if (testBufferCapacity >= 3)
    {
        ASSERT_TRUE(testBuffer.emplace_back(200));
        ASSERT_TRUE(testBuffer.emplace_back(300));
    }

    ASSERT_EQ(testBuffer.front(), 100);
    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testBuffer.back(), 300);
        ASSERT_EQ(testBuffer[1], 200);
        ASSERT_EQ(testBuffer.size(), 3);
    }
    else
    {
        ASSERT_EQ(testBuffer.back(), 100);
        ASSERT_EQ(testBuffer[0], 100);
        ASSERT_EQ(testBuffer.size(), 1);
    }

    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
}
// end_VerifyFixedSizeVectorConstructionWithVectorLength

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorConstructionWithVectorLength`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorConstructionWithVectorLength
///        :end-before: end_VerifyFixedSizeVectorConstructionWithVectorLength
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    testBuffer.emplace_back(100);
    if (testBufferCapacity >= 3)
    {
        testBuffer.emplace_back(200);
        testBuffer.emplace_back(300);
    }
    common::FixedSizeVector<int> testMoveBuffer(std::move(testBuffer));

    ASSERT_EQ(testBuffer.size(), 0);
    ASSERT_EQ(testMoveBuffer.capacity(), testBufferCapacity);
    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testMoveBuffer.size(), 3);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 300);
    }
    else
    {
        ASSERT_EQ(testMoveBuffer.size(), 1);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 100);
    }
}
// end_VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector
///        :end-before: end_VerifyFixedSizeVectorMoveConstructionWithFixedSizeVector
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    testBuffer.emplace_back(100);
    if (testBufferCapacity >= 3)
    {
        testBuffer.emplace_back(200);
        testBuffer.emplace_back(300);
    }

    common::FixedSizeVector<int> testMoveBuffer = std::move(testBuffer);
    ASSERT_EQ(testBuffer.size(), 0);
    ASSERT_EQ(testMoveBuffer.capacity(), testBufferCapacity);

    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testMoveBuffer.size(), 3);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 300);
    }
    else
    {
        ASSERT_EQ(testMoveBuffer.size(), 1);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 100);
    }
}
// end_VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector
///        :end-before: end_VerifyFixedSizeVectorMoveAssignmentWithFixedSizeVector
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    testBuffer.emplace_back(100);
    if (testBufferCapacity >= 3)
    {
        testBuffer.emplace_back(200);
        testBuffer.emplace_back(300);
    }

    testBuffer = std::move(testBuffer);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);

    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testBuffer.size(), 3);
        ASSERT_EQ(testBuffer.front(), 100);
        ASSERT_EQ(testBuffer.back(), 300);
    }
    else
    {
        ASSERT_EQ(testBuffer.size(), 1);
        ASSERT_EQ(testBuffer.front(), 100);
        ASSERT_EQ(testBuffer.back(), 100);
    }
}
// end_VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget
///        :end-before: end_VerifyFixedSizeVectorMoveAssignmentWithSameSourceAndTarget
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorMoveConstructionWithAraCoreVector
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorMoveConstructionWithAraCoreVector)
{
    size_t testBufferCapacity = GetParam();
    ara::core::Vector<int> testVector{};
    testVector.reserve(testBufferCapacity);
    testVector.emplace_back(100);
    if (testBufferCapacity >= 3)
    {
        testVector.emplace_back(200);
        testVector.emplace_back(300);
    }

    common::FixedSizeVector<int> testMoveBuffer(std::move(testVector));
    ASSERT_EQ(testVector.size(), 0);
    ASSERT_EQ(testMoveBuffer.capacity(), testBufferCapacity);

    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testMoveBuffer.size(), 3);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 300);
    }
    else
    {
        ASSERT_EQ(testMoveBuffer.size(), 1);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 100);
    }
}
// end_VerifyFixedSizeVectorMoveConstructionWithAraCoreVector

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorMoveConstructionWithAraCoreVector`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorMoveConstructionWithAraCoreVector
///        :end-before: end_VerifyFixedSizeVectorMoveConstructionWithAraCoreVector
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector)
{
    size_t testBufferCapacity = GetParam();
    ara::core::Vector<int> testVector{};
    testVector.reserve(testBufferCapacity);
    testVector.emplace_back(100);
    if (testBufferCapacity >= 3)
    {
        testVector.emplace_back(200);
        testVector.emplace_back(300);
    }

    common::FixedSizeVector<int> testMoveBuffer = std::move(testVector);
    ASSERT_EQ(testVector.size(), 0);
    ASSERT_EQ(testMoveBuffer.capacity(), testBufferCapacity);

    if (testBufferCapacity >= 3)
    {
        ASSERT_EQ(testMoveBuffer.size(), 3);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 300);
    }
    else
    {
        ASSERT_EQ(testMoveBuffer.size(), 1);
        ASSERT_EQ(testMoveBuffer.front(), 100);
        ASSERT_EQ(testMoveBuffer.back(), 100);
    }
}
// end_VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector
///        :end-before: end_VerifyFixedSizeVectorMoveAssignmentWithAraCoreVector
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorCallToFront
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToFront)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    ASSERT_EQ(testBuffer.front(), 100);

    testBuffer.front() = 300;
    ASSERT_EQ(testBuffer[0], 300);
}
// end_VerifyFixedSizeVectorCallToFront

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorCallToFront`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorCallToFront
///        :end-before: end_VerifyFixedSizeVectorCallToFront
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorCallToBack
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToBack)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    ASSERT_EQ(testBuffer.back(), 200);

    testBuffer.back() = 500;
    ASSERT_EQ(testBuffer[1], 500);
}
// end_VerifyFixedSizeVectorCallToBack

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorCallToBack`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorCallToBack
///        :end-before: end_VerifyFixedSizeVectorCallToBack
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorCallToFrontWithConst
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToFrontWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer.front(), 100);
}
// end_VerifyFixedSizeVectorCallToFrontWithConst

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorCallToFrontWithConst`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorCallToFrontWithConst
///        :end-before: end_VerifyFixedSizeVectorCallToFrontWithConst
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorCallToBackWithConst
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToBackWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer.back(), 200);
}
// end_VerifyFixedSizeVectorCallToBackWithConst

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorCallToBackWithConst`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorCallToBackWithConst
///        :end-before: end_VerifyFixedSizeVectorCallToBackWithConst
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorAccessEmptyBuffer
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToFrontWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer.front());
}

TEST(FixedSizeVector_UT, VerifyFixedSizeVectorCallToBackWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer.back());
}

TEST(FixedSizeVector_UT, VerifyFixedSizeVectorAccessWithEmptyBuffer)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    EXPECT_NO_THROW(testBuffer[0]);
}

TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorBufferIteratorsWithEmptyBuffer)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);

    // For empty buffers, begin iterator should be equal to end iterator
    ASSERT_EQ(testBuffer.begin(), testBuffer.end());
    ASSERT_EQ(testBuffer.cbegin(), testBuffer.cend());
}
// end_VerifyFixedSizeVectorAccessEmptyBuffer

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorAccessEmptyBuffer`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorAccessEmptyBuffer
///        :end-before: end_VerifyFixedSizeVectorAccessEmptyBuffer
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorAccessWithConst
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorAccessWithConst)
{
    common::FixedSizeVector<int> testBuffer(TEST_BUFFER_CAPACITY);
    testBuffer.push_back(100);
    testBuffer.push_back(200);
    const common::FixedSizeVector<int> constTestBuffer(std::move(testBuffer));
    ASSERT_EQ(constTestBuffer[0], 100);
}
// end_VerifyFixedSizeVectorAccessWithConst

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorAccessWithConst`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorAccessWithConst
///        :end-before: end_VerifyFixedSizeVectorAccessWithConst
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorBufferClear
TEST(FixedSizeVector_UT, VerifyFixedSizeVectorBufferClear)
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
// end_VerifyFixedSizeVectorBufferClear

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorBufferClear`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorBufferClear
///        :end-before: end_VerifyFixedSizeVectorBufferClear
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorPushBackWithLValues
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorPushBackWithLValues)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    int inputData = 0;

    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        inputData = static_cast<int>(i);
        ASSERT_EQ(testBuffer.push_back(inputData), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), testBufferCapacity - 1);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4], 4);
    }
    else
    {
        ASSERT_EQ(testBuffer[0], 0);
    }
}
// end_VerifyFixedSizeVectorPushBackWithLValues

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorPushBackWithLValues`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorPushBackWithLValues
///        :end-before: end_VerifyFixedSizeVectorPushBackWithLValues
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorPushBackWithRValueReferences
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorPushBackWithRValueReferences)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);

    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.push_back(static_cast<int>(i)), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), testBufferCapacity - 1);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4], 4);
    }
    else
    {
        ASSERT_EQ(testBuffer[0], 0);
    }
}
// end_VerifyFixedSizeVectorPushBackWithRValueReferences

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorPushBackWithRValueReferences`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorPushBackWithRValueReferences
///        :end-before: end_VerifyFixedSizeVectorPushBackWithRValueReferences
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorPushBackBeyondSize
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorPushBackBeyondSize)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.push_back(static_cast<int>(i)), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);

    // push lvalue beyond size returns false, while size and capacity are unchanged
    int inputData = 100;
    ASSERT_EQ(testBuffer.push_back(inputData), false);
    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);

    // push rvalue beyond size returns false, size and capacity are unchanged
    ASSERT_EQ(testBuffer.push_back(std::move(inputData)), false);
    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
}
// end_VerifyFixedSizeVectorPushBackBeyondSize

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorPushBackBeyondSize`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorPushBackBeyondSize
///        :end-before: end_VerifyFixedSizeVectorPushBackBeyondSize
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorEmplaceBack
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorEmplaceBack)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(i), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.front(), 0);
    ASSERT_EQ(testBuffer.back(), testBufferCapacity - 1);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4], 4);
    }
    else
    {
        ASSERT_EQ(testBuffer[0], 0);
    }
}
// end_VerifyFixedSizeVectorEmplaceBack

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorEmplaceBack`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorEmplaceBack
///        :end-before: end_VerifyFixedSizeVectorEmplaceBack
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorWithNonPODType
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorWithNonPODType)
{
    size_t testBufferCapacity = GetParam();
    TestClassX inputTestClassX(0, 0);
    common::FixedSizeVector<TestClassX> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        inputTestClassX.setDataA(10 * static_cast<int>(i));
        inputTestClassX.setDataB(20 * static_cast<int>(i));
        ASSERT_EQ(testBuffer.push_back(inputTestClassX), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.begin()->getDataA(), 0);
    auto lastElement = testBuffer.end() - 1;
    ASSERT_EQ(lastElement->getDataA(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(lastElement->getDataB(), (testBufferCapacity - 1) * 20);
    ASSERT_EQ(testBuffer.front().getDataA(), 0);
    ASSERT_EQ(testBuffer.front().getDataB(), 0);
    ASSERT_EQ(testBuffer.back().getDataA(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(testBuffer.back().getDataB(), (testBufferCapacity - 1) * 20);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4].getDataA(), 40);
        ASSERT_EQ(testBuffer[4].getDataB(), 80);
    }
    else
    {
        ASSERT_EQ(testBuffer[0].getDataA(), 0);
        ASSERT_EQ(testBuffer[0].getDataB(), 0);
    }
}

TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorWithNonPODTypeEmplaceBack)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<TestClassX> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        int dataA{10 * static_cast<int>(i)};
        int dataB{20 * static_cast<int>(i)};
        ASSERT_EQ(testBuffer.emplace_back(dataA, dataB), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.begin()->getDataA(), 0);
    auto lastElement = testBuffer.end() - 1;
    ASSERT_EQ(lastElement->getDataA(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(lastElement->getDataB(), (testBufferCapacity - 1) * 20);
    ASSERT_EQ(testBuffer.front().getDataA(), 0);
    ASSERT_EQ(testBuffer.front().getDataB(), 0);
    ASSERT_EQ(testBuffer.back().getDataA(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(testBuffer.back().getDataB(), (testBufferCapacity - 1) * 20);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4].getDataA(), 40);
        ASSERT_EQ(testBuffer[4].getDataB(), 80);
    }
    else
    {
        ASSERT_EQ(testBuffer[0].getDataA(), 0);
        ASSERT_EQ(testBuffer[0].getDataB(), 0);
    }
}
// end_VerifyFixedSizeVectorWithNonPODType

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorWithNonPODType`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorWithNonPODType
///        :end-before: end_VerifyFixedSizeVectorWithNonPODType
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<TestClassNoCopy> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(testBuffer.begin()->getData(), 0);
    auto lastElement = testBuffer.end() - 1;
    ASSERT_EQ(lastElement->getData(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(testBuffer.front().getData(), 0);
    ASSERT_EQ(testBuffer.back().getData(), (testBufferCapacity - 1) * 10);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(testBuffer[4].getData(), 40);
    }
    else
    {
        ASSERT_EQ(testBuffer[0].getData(), 0);
    }
}
// end_VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction
///        :end-before: end_VerifyFixedSizeVectorWithNonPODWithoutCopyConstruction
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<TestClassNoCopy> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    const common::FixedSizeVector<TestClassNoCopy> constTestBuffer(std::move(testBuffer));

    ASSERT_EQ(constTestBuffer.size(), testBufferCapacity);
    ASSERT_EQ(constTestBuffer.capacity(), testBufferCapacity);
    ASSERT_EQ(constTestBuffer.cbegin()->getData(), 0);
    auto lastConstElement = constTestBuffer.cend() - 1;
    ASSERT_EQ(lastConstElement->getData(), (testBufferCapacity - 1) * 10);
    ASSERT_EQ(constTestBuffer.front().getData(), 0);
    ASSERT_EQ(constTestBuffer.back().getData(), (testBufferCapacity - 1) * 10);
    if (testBufferCapacity >= 5)
    {
        ASSERT_EQ(constTestBuffer[4].getData(), 40);
    }
    else
    {
        ASSERT_EQ(constTestBuffer[0].getData(), 0);
    }
}
// end_VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction
///        :end-before: end_VerifyFixedSizeVectorConstAccessWithNonPODWithoutCopyConstruction
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorEmplaceBackBeyondSize
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorEmplaceBackBeyondSize)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(10 * i), true);
    }

    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);

    // push beyond size leads to return value as false, while size and capacity are unchanged
    ASSERT_EQ(testBuffer.emplace_back(100), false);
    ASSERT_EQ(testBuffer.size(), testBufferCapacity);
    ASSERT_EQ(testBuffer.capacity(), testBufferCapacity);
}
// end_VerifyFixedSizeVectorEmplaceBackBeyondSize

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorEmplaceBackBeyondSize`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorEmplaceBackBeyondSize
///        :end-before: end_VerifyFixedSizeVectorEmplaceBackBeyondSize
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorBufferIterators
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorBufferIterators)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer.emplace_back(i), true);
    }
    for (common::FixedSizeVector<int>::BufferIterator iterator = testBuffer.begin(); iterator != testBuffer.end();
         iterator++)
    {
        *iterator = 125;
    }
    for (size_t i = 0; i < testBufferCapacity; i++)
    {
        ASSERT_EQ(testBuffer[i], 125);
    }
}
// end_VerifyFixedSizeVectorBufferIterators

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorBufferIterators`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorBufferIterators
///        :end-before: end_VerifyFixedSizeVectorBufferIterators
///
/// @endverbatim
/// @}

// start_VerifyFixedSizeVectorConstBufferIterators
TEST_P(FixedSizeVector_UT_paramSize, VerifyFixedSizeVectorConstBufferIterators)
{
    size_t testBufferCapacity = GetParam();
    common::FixedSizeVector<int> testBuffer(testBufferCapacity);
    for (size_t i = 0; i < testBufferCapacity; i++)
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
    ASSERT_EQ(countItems, testBufferCapacity);
}
// end_VerifyFixedSizeVectorConstBufferIterators

/// @page FixedSizeVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyFixedSizeVectorConstBufferIterators`
///
///     .. literalinclude:: ../FixedSizeVector/FixedSizeVector_UT.cpp
///        :language: cpp
///        :start-after: start_VerifyFixedSizeVectorConstBufferIterators
///        :end-before: end_VerifyFixedSizeVectorConstBufferIterators
///
/// @endverbatim
/// @}

}  // namespace fixedsizevector_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
