//==================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==================================================================================

#include <type_traits>

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::Eq;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of IfAppl_DataStructures definitions
///
/// @page IfAppl_DataStructuresUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IfAppl_DataStructures_UT
///      :id: TS_UT_IFAPPL_DATASTRUCTURES
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///      :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_fault_inj,
///         no_test_req_based,
///         test_interface
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of IfAppl_DataStructures definitions.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test Method Rationales**
///
///        +-------------------------------------+------------------+-------------------------------------+-----------------------------------------------------------+
///        | Data Structure                      | Test Method      | Details                             | Test case reference                                       |
///        +=====================================+==================+=====================================+===========================================================+
///        | k_maxCheckpointBufferElements       | Interface        | | /                                 | | `VerifyMaxCheckpointBufferElementsDefinition`_          |
///        +-------------------------------------+------------------+-------------------------------------+-----------------------------------------------------------+
///        | CheckpointBufferElement             | Boundary,        | | - empty construction              | | `VerifyConstructionOfCheckpointBufferElement`_          |
///        |                                     | Interface,       | | - construct with values           | | `VerifyConstructionOfCheckpointBufferElement`_          |
///        |                                     | Equivalence      | |   - timestamp: [0, UINT64_MAX]    | |                                                         |
///        |                                     |                  | |   - checkpointId: [0, UINT32_MAX] | |                                                         |
///        +-------------------------------------+------------------+-------------------------------------+-----------------------------------------------------------+
///        | CheckpointIpcServer                 | Interface        | | /                                 | | `VerifyDefinitionOfCheckpointIpcServer`_                |
///        +-------------------------------------+------------------+-------------------------------------+-----------------------------------------------------------+
///
///          As there are no dedicated requirements for these data structures, requirements based testing method is not
///          applicable. No failures have been identified, hence no fault injection testing is applied.
///
///      **Test cases**
///
///      .. doxygenpage:: IfAppl_DataStructuresUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class IfAppl_DataStructures_UT : public ::testing::Test
{
};

/// @page IfAppl_DataStructuresUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction of CheckpointBufferElement**
///
/// _`VerifyConstructionOfCheckpointBufferElement`
///
/// ========= ===================================================================== ==================================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ==================================
///     1     Construct with default initialization                                 zero initialized values
///     2     Construct with constructor and minimum values                         Values correctly applied to object
///           Timestamp: 0, checkpointId: 0
///     3     Construct with constructor and medium values                          Values correctly applied to object
///           Timestamp: 1, checkpointId: 2
///     4     Construct with constructor and maximum values                         Values correctly applied to object
///           Timestamp: UINT64_MAX, checkpointId: UINT32_MAX
/// ========= ===================================================================== ==================================
///
/// @endverbatim
/// @}
TEST_F(IfAppl_DataStructures_UT, VerifyConstructionOfCheckpointBufferElement)
{
    // 1
    bosch::vrte::saf::ifappl::CheckpointBufferElement defaultInitialized{};
    ASSERT_THAT(defaultInitialized.checkpointId, Eq(0));
    ASSERT_THAT(defaultInitialized.timestamp, Eq(0));

    // 2
    bosch::vrte::saf::ifappl::CheckpointBufferElement constructorInitializedMin(0, 0);
    ASSERT_THAT(constructorInitializedMin.timestamp, Eq(0));
    ASSERT_THAT(constructorInitializedMin.checkpointId, Eq(0));

    // 3
    bosch::vrte::saf::ifappl::CheckpointBufferElement constructorInitializedMid(1, 2);
    ASSERT_THAT(constructorInitializedMid.timestamp, Eq(1));
    ASSERT_THAT(constructorInitializedMid.checkpointId, Eq(2));

    // 4
    const auto timestampMax = std::numeric_limits<bosch::vrte::saf::timers::NanoSecondType>::max();
    const auto checkpointMax = std::numeric_limits<uint32_t>::max();
    bosch::vrte::saf::ifappl::CheckpointBufferElement constructorInitializedMax(timestampMax, checkpointMax);
    ASSERT_THAT(constructorInitializedMax.timestamp, Eq(timestampMax));
    ASSERT_THAT(constructorInitializedMax.checkpointId, Eq(checkpointMax));
}

/// @page IfAppl_DataStructuresUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify existence and value of k_maxCheckpointBufferElements constant**
///
/// _`VerifyMaxCheckpointBufferElementsDefinition`
///
/// ========= ===================================================================== ==================================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ==================================
///     1     Read the value of k_maxCheckpointBufferElements                       512
/// ========= ===================================================================== ==================================
///
/// @endverbatim
/// @}
TEST_F(IfAppl_DataStructures_UT, VerifyMaxCheckpointBufferElementsDefinition)
{
    ASSERT_EQ(bosch::vrte::saf::ifappl::k_maxCheckpointBufferElements, 512U);
}

/// @page IfAppl_DataStructuresUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the definition of CheckpointIpcServer type**
///
/// _`VerifyDefinitionOfCheckpointIpcServer`
///
/// ========= ===================================================================== ==================================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ==================================
///     1     Check the type of the Payload template parameter of                   CheckpointBufferElement type
///           CheckpointIpcServer
///     2     Check the value of the MaxNumberElements template parameter of        k_maxCheckpointBufferElements
///           CheckpointIpcServer
/// ========= ===================================================================== ==================================
///
/// @endverbatim
/// @}
TEST_F(IfAppl_DataStructures_UT, VerifyDefinitionOfCheckpointIpcServer)
{
    static_assert(std::is_same<bosch::vrte::saf::ifappl::CheckpointIpcServer::PayloadParam,
                               bosch::vrte::saf::ifappl::CheckpointBufferElement>::value,
                  "Expected CheckpointIpcServer to use CheckpointBufferElement as payload");
    static_assert(bosch::vrte::saf::ifappl::CheckpointIpcServer::MaxNumberElementsParam::value ==
                      bosch::vrte::saf::ifappl::k_maxCheckpointBufferElements,
                  "Expected CheckpointIpcServer to support k_maxCheckpointBufferElements elements");
}

}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    return retval;
}
