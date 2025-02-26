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

#include "LockedVector.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{
using namespace bosch::vrte::saf;

// clang-format off
/// @brief Unit Test of LockedVector class
///
/// @page LockedVectorUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LockedVector_UT
///     :id: TS_CT_TS_UT_COMMON-LockedVector
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         no_test_fault_inj
///
///     **Test Scope**
///
///         Verify the behaviour of the LockedVector interface.
///
///      **Test Design**
///    
///          Google test with actual interfaces for LockedVector class.
///
///      **Test Method Rationales**
///   
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | Function            | Test Method     | Type,Partition,Values               | Test case reference                                            |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | LockedVector(&&)    | Equivalence,    | | - FixedSizeVector                 | | `VerifyLockedVectorMoveConstructionWithFixedSizeVector`_     |
///        |                     | Interface       | |   - empty:{}                      | |                                                              |
///        |                     |                 | |   - non-empty:{10,20,30}          | |                                                              |
///        |                     |                 | | - ara::core::Vector               | | `VerifyLockedVectorMoveConstructionWithAraCoreVector`_ and   |
///        |                     |                 | |   - empty:{}                      | | `VerifyMultipleLockedVectors`_                               |
///        |                     |                 | |   - non-empty:{10,20,30}          | |                                                              |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | front()             | Equivalence,    | | - empty Vector:{}                 | | `VerifyLockedVectorCallToFrontBack`_ and                     |
///        |                     | Interface       | | - vector with size 1:{10}         | | `VerifyLockedVectorCallToFrontBackConst`_                    |
///        |                     |                 | | - vector with size 3:{10,20,30}   | |                                                              |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | back()              | Equivalence,    | | - empty Vector:{}                 | | `VerifyLockedVectorCallToFrontBack`_ and                     |
///        |                     | Interface       | | - vector with size 1:{10}         | | `VerifyLockedVectorCallToFrontBackConst`_                    |
///        |                     |                 | | - vector with size 3:{10,20,30}   | |                                                              |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | iterators           | Equivalence,    | | - empty Vector:{}                 | | `VerifyLockedVectorBufferIterators`_ and                     |
///        |                     | Interface       | | - non-empty Vector:{10,20,30}     | | `VerifyLockedVectorConstBufferIterators`_                    |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | size()              | Equivalence,    | | - empty: 0                        | | `VerifyLockedVectorMoveConstructionWithFixedSizeVector`_ and |
///        |                     | Boundary,       | | - min: 1                          | | `VerifyLockedVectorMoveConstructionWithAraCoreVector`_       |
///        |                     | Interface       | | - mid: 100                        | |                                                              |
///        |                     |                 | | - max: (exemplary) 1'000'000      | |                                                              |
///        +---------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///
///        .. note::
///
///            - As there are no dedicated requirements for this data structure, requirements based testing method is not applicable.
///            - Construction with empty vector is not seen as fault, in the interface description it is specified no guarantees are given
///              for front()/back() in this case, therefore fault injection is seen as not applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: LockedVectorUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class LockedVector_UT : public ::testing::Test
{
};

class LockedVector_UT_parameterized
    : public ::testing::WithParamInterface<std::tuple<std::string, ara::core::Vector<int>, size_t, int, int>>,
      public LockedVector_UT
{
};

INSTANTIATE_TEST_SUITE_P(
    LockedVectorTests, LockedVector_UT_parameterized,
    testing::Values(std::make_tuple(/*testname*/ "VectorSizeEmpty", ara::core::Vector<int>({}), /*size*/ 0U,
                                    /*front*/ -1,
                                    /*back*/ -1),
                    std::make_tuple(/*testname*/ "VectorSizeMin", ara::core::Vector<int>({10}), /*size*/ 1U,
                                    /*front*/ 10,
                                    /*back*/ 10),
                    std::make_tuple(/*testname*/ "VectorSize3", ara::core::Vector<int>({10, 20, 30}), /*size*/ 3U,
                                    /*front*/ 10, /*back*/ 30),
                    std::make_tuple(/*testname*/ "VectorSizeMid", ara::core::Vector<int>(100, 1), /*size*/ 100U,
                                    /*front*/ 1, /*back*/ 1),
                    std::make_tuple(/*testname*/ "VectorSizeMax", ara::core::Vector<int>(1'000'000, 10),
                                    /*size*/ 1'000'000U,
                                    /*front*/ 10, /*back*/ 10)),
    [](const ::testing::TestParamInfo<LockedVector_UT_parameterized::ParamType>& info)
    { return std::get<0>(info.param); });

/// @page LockedVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyLockedVectorMoveConstructionWithFixedSizeVector`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Create input FixedSizeVector with given vector      | Test LockedVector is created and its size is as
///           | values. Create test LockedVector using above        | specified. After creation of LockedVector
///           | input FixedSizeVector.                              | object, input FixedSizeVector's size is 0.
///   Run 1   | vector:{} (empty)                                   | Test LockedVector's size = 0
///   Run 2   | vector:{10}                                         | Test LockedVector's size = 1
///   Run 3   | vector:{10, 20, 30}                                 | Test LockedVector's size = 3
///   Run 4   | vector:{100 elements with value = 1}                | Test LockedVector's size = 100
///   Run 5   | vector:{1'000'000 elements with value = 10}         | Test LockedVector's size = 1'000'000
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorMoveConstructionWithFixedSizeVector)
{
    // prepare input vector
    ara::core::Vector<int> inputAraVector(std::get<1>(GetParam()));
    common::FixedSizeVector<int> inputFixedVector(std::move(inputAraVector));

    // create locked vector
    common::LockedVector<int> testLockedVector(std::move(inputFixedVector));
    ASSERT_EQ(testLockedVector.size(), std::get<2>(GetParam()));
    ASSERT_EQ(inputFixedVector.size(), 0);
}

/// @page LockedVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyLockedVectorMoveConstructionWithAraCoreVector`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Create input ara::core::Vector with given vector    | Test LockedVector is created and its size is as
///           | values. Create test LockedVector using above        | specified. After creation of LockedVector
///           | input ara::core::Vector.                            | object, input ara::core::Vector's size is 0.
///   Run 1   | vector:{} (empty)                                   | Test LockedVector's size = 0
///   Run 2   | vector:{10}                                         | Test LockedVector's size = 1
///   Run 3   | vector:{10, 20, 30}                                 | Test LockedVector's size = 3
///   Run 4   | vector:{100 elements with value = 1}                | Test LockedVector's size = 100
///   Run 5   | vector:{1'000'000 elements with value = 10}         | Test LockedVector's size = 1'000'000
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorMoveConstructionWithAraCoreVector)
{
    // prepare input vector
    ara::core::Vector<int> inputAraVector(std::get<1>(GetParam()));

    // create locked vector
    common::LockedVector<int> testLockedVector(std::move(inputAraVector));
    ASSERT_EQ(testLockedVector.size(), std::get<2>(GetParam()));
    ASSERT_EQ(inputAraVector.size(), 0);
}

/// @page LockedVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyLockedVectorCallToFrontBack`
/// _`VerifyLockedVectorCallToFrontBackConst`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Create input ara::core::Vector with given vector    | Front and back elements are verified for all
///           | values. Create test LockedVector using above        | non-empty vectors.
///           | input ara::core::Vector.                            |
///   Run 1   | vector:{} (empty)                                   | front:-, back:-
///   Run 2   | vector:{10}                                         | front:10, back:10
///   Run 3   | vector:{10, 20, 30}                                 | front:10, back:30
///   Run 4   | vector:{100 elements with value = 1}                | front:1, back:1
///   Run 5   | vector:{1'000'000 elements with value = 10}         | front:10, back:10
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorCallToFrontBack)
{
    ara::core::Vector<int> inputAraVector{std::get<1>(GetParam())};

    common::LockedVector<int> testLockedVector(std::move(inputAraVector));
    size_t vectorSize{std::get<2>(GetParam())};
    if (vectorSize > 0U)
    {
        ASSERT_EQ(testLockedVector.front(), std::get<3>(GetParam()));
        ASSERT_EQ(testLockedVector.back(), std::get<4>(GetParam()));
    }
}

TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorCallToFrontBackConst)
{
    ara::core::Vector<int> inputAraVector{std::get<1>(GetParam())};

    const common::LockedVector<int> testLockedVector(std::move(inputAraVector));
    size_t vectorSize{std::get<2>(GetParam())};
    if (vectorSize > 0U)
    {
        ASSERT_EQ(testLockedVector.front(), std::get<3>(GetParam()));
        ASSERT_EQ(testLockedVector.back(), std::get<4>(GetParam()));
    }
}

/// @page LockedVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyLockedVectorBufferIterators`
/// _`VerifyLockedVectorConstBufferIterators`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Create input ara::core::Vector with given vector    |
///           | values. Create test LockedVector using above        |
///           | input ara::core::Vector.                            |
///   Run 1   | vector:{} (empty)                                   | Begin and end iterators are same.
///   Run 2   | vector:{10}                                         | All iterated values are same as input vector.
///   Run 3   | vector:{10, 20, 30}                                 | All iterated values are same as input vector.
///   Run 4   | vector:{100 elements with value = 1}                | All iterated values are same as input vector.
///   Run 5   | vector:{1'000'000 elements with value = 10}         | All iterated values are same as input vector.
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorBufferIterators)
{
    ara::core::Vector<int> inputAraVector{std::get<1>(GetParam())};
    // copied here to verify vector values after move operation
    ara::core::Vector<int> testAraVectorExpected{inputAraVector};

    common::LockedVector<int> testLockedVector(std::move(inputAraVector));

    size_t vectorSize{std::get<2>(GetParam())};
    if (vectorSize == 0U)
    {
        ASSERT_EQ(testLockedVector.begin(), testLockedVector.end());
        ASSERT_EQ(0U, testAraVectorExpected.size());
    }
    else
    {
        size_t counterIteration{0U};
        ASSERT_TRUE(std::all_of(testLockedVector.begin(), testLockedVector.end(),
                                [&counterIteration, &testAraVectorExpected](int testValue)
                                { return (testValue == testAraVectorExpected.at(counterIteration++)); }));
        ASSERT_EQ(counterIteration, testAraVectorExpected.size());
    }
    ASSERT_EQ(testLockedVector.size(), testAraVectorExpected.size());
}

TEST_P(LockedVector_UT_parameterized, VerifyLockedVectorConstBufferIterators)
{
    ara::core::Vector<int> inputAraVector{std::get<1>(GetParam())};
    // copied here to verify vector values after move operation
    ara::core::Vector<int> testAraVectorExpected{inputAraVector};

    const common::LockedVector<int> testLockedVector(std::move(inputAraVector));

    size_t vectorSize{std::get<2>(GetParam())};
    if (vectorSize == 0U)
    {
        ASSERT_EQ(testLockedVector.cbegin(), testLockedVector.cend());
        ASSERT_EQ(0U, testAraVectorExpected.size());
    }
    else
    {
        size_t counterIteration{0U};
        ASSERT_TRUE(std::all_of(testLockedVector.cbegin(), testLockedVector.cend(),
                                [&counterIteration, &testAraVectorExpected](int testValue)
                                { return (testValue == testAraVectorExpected.at(counterIteration++)); }));
        ASSERT_EQ(counterIteration, testAraVectorExpected.size());
    }
    ASSERT_EQ(testLockedVector.size(), testAraVectorExpected.size());
}

/// @page LockedVectorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyMultipleLockedVectors`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | a) Create first input ara::core::Vector with given  |
///           | vector values. b) Create second input               |
///           | ara::core::Vector with offset 5.                    |
///           | c) Create two test LockedVector objects using       |
///           | above input vectors of ara::core::Vector.           |
///   Run 1   | vector1:{}                                          | vector1: front:-, back:-
///           | vector2:{}                                          | vector2: front:-, back:-
///   Run 2   | vector1:{10}                                        | vector1: front:10, back:10
///           | vector2:{15}                                        | vector2: front:15, back:15
///   Run 3   | vector1:{10, 20, 30}                                | vector1: front:10, back:30
///           | vector2:{15, 25, 35}                                | vector2: front:15, back:35
///   Run 4   | vector1:{100 elements with value = 1}               | vector1: front:1, back:1
///           | vector2:{100 elements with value = 6}               | vector2: front:6, back:6
///   Run 5   | vector1:{1'000'000 elements with value = 10}        | vector1: front:10, back:10
///           | vector2:{1'000'000 elements with value = 15}        | vector2: front:15, back:15
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(LockedVector_UT_parameterized, VerifyMultipleLockedVectors)
{
    ara::core::Vector<int> inputAraVector1{std::get<1>(GetParam())};
    ara::core::Vector<int> inputAraVector2(std::get<2>(GetParam()), -1);  // fill dummy value -1
    std::transform(std::begin(inputAraVector1), std::end(inputAraVector1), std::begin(inputAraVector2),
                   [](int x) { return (x + 5); });

    const common::LockedVector<int> testLockedVector1(std::move(inputAraVector1));
    const common::LockedVector<int> testLockedVector2(std::move(inputAraVector2));

    size_t vectorSize{std::get<2>(GetParam())};
    if (vectorSize > 0U)
    {
        ASSERT_EQ(testLockedVector1.front(), std::get<3>(GetParam()));
        ASSERT_EQ(testLockedVector1.back(), std::get<4>(GetParam()));
        ASSERT_EQ(testLockedVector2.front(), (std::get<3>(GetParam()) + 5));
        ASSERT_EQ(testLockedVector2.back(), (std::get<4>(GetParam()) + 5));
    }
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
