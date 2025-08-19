//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/factory/PhmEcuCfgTranslator.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte;
using namespace bosch::vrte::saf::factory;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of PhmEcuCfgTranslator class
///
/// @page PhmEcuCfgTranslatorUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmEcuCfgTranslator Unit Test
///      :id: TS_CLASS_PHM-ECUCFG-TRANSLATOR
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_FACTORY
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of PhmEcuCfgTranslator class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for PhmEcuCfgTranslator class.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmEcuCfgTranslatorUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class PhmEcuCfgTranslator_Fixture : public ::testing::Test
{
public:
    PhmEcuCfgTranslator_Fixture()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~PhmEcuCfgTranslator_Fixture()
    {
    }
};

/// @page PhmEcuCfgTranslatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify toComInstanceSpecifier method by passing valid input**
///
/// ========= ============================================================= ============================================
/// Test Step Description                                                       toComInstanceSpecifier()
/// ========= ============================================================= ============================================
///     1     "$stm_fake_process$stm_fake_rootSwCompProto$                  | success:
///                                                    pp_RecoveryHandler$" | "stm_fake_process/stm_fake_rootSwCompProto
///                                                                         | /pp_RecoveryHandler"
/// ========= ============================================================= ============================================
///
/// @endverbatim
/// @}
TEST_F(PhmEcuCfgTranslator_Fixture, ValidatetoComInstanceSpecifier)
{
    const char* iRefContextKey_p = "$stm_fake_process$stm_fake_rootSwCompProto$pp_RecoveryHandler$";
    ara::core::String returnedInstanceSpecifier;
    bool returnedStatus;

    returnedStatus = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey_p, returnedInstanceSpecifier);

    EXPECT_EQ(returnedStatus, true);
    EXPECT_STREQ(returnedInstanceSpecifier.c_str(), "stm_fake_process/stm_fake_rootSwCompProto/pp_RecoveryHandler");
}

/// @page PhmEcuCfgTranslatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify toComInstanceSpecifier method by passing invalid input**
///
/// ========= ================================================================== ========================
/// Test Step Description                                                        toComInstanceSpecifier()
/// ========= ================================================================== ========================
///     1     "$$stm_fake_process$stm_fake_rootSwCompProto$pp_RecoveryHandler$"  Success
///     2     "//stm_fake_process@stm_fake_rootSwCompProto#$pp_RecoveryHandler"  failed
///     3     "ExecutableRootSwComponentCheckptstatus"                           failed
///     4     "$"                                                                failed
///     5     "$$"                                                               failed
/// ========= ================================================================== ========================
///
/// @endverbatim
/// @}

TEST_F(PhmEcuCfgTranslator_Fixture, ValidatetoComInstanceSpecifierInvalidInputs)
{
    const char* iRefContextKey1_p = "$$stm_fake_process$stm_fake_rootSwCompProto$$pp_RecoveryHandler$";
    ara::core::String returnedInstanceSpecifier_1;
    bool returnedStatus_1;

    const char* iRefContextKey2_p = "//stm_fake_process@stm_fake_rootSwCompProto#$pp_RecoveryHandler";
    ara::core::String returnedInstanceSpecifier_2;
    bool returnedStatus_2;

    const char* iRefContextKey3_p = "ExecutableRootSwComponentCheckptstatus";
    ara::core::String returnedInstanceSpecifier_3;
    bool returnedStatus_3;

    const char* iRefContextKey4_p = "$";
    ara::core::String returnedInstanceSpecifier_4;
    bool returnedStatus_4;

    const char* iRefContextKey5_p = "$$";
    ara::core::String returnedInstanceSpecifier_5;
    bool returnedStatus_5;

    returnedStatus_1 = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey1_p, returnedInstanceSpecifier_1);

    EXPECT_EQ(returnedStatus_1, true);

    returnedStatus_2 = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey2_p, returnedInstanceSpecifier_2);

    EXPECT_EQ(returnedStatus_2, false);

    returnedStatus_3 = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey3_p, returnedInstanceSpecifier_3);

    EXPECT_EQ(returnedStatus_3, false);

    returnedStatus_4 = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey4_p, returnedInstanceSpecifier_4);

    EXPECT_EQ(returnedStatus_4, false);

    returnedStatus_5 = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey5_p, returnedInstanceSpecifier_5);

    EXPECT_EQ(returnedStatus_5, false);
}

/// @page PhmEcuCfgTranslatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify toComInstanceSpecifier method by passing nullptr**
///
/// ========= ================================================================== ========================
/// Test Step Description                                                        toComInstanceSpecifier()
/// ========= ================================================================== ========================
///     1     No string value (nullptr)                                          failed
/// ========= ================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(PhmEcuCfgTranslator_Fixture, ValidatetoComInstanceSpecifierNullPtr)
{
    const char* iRefContextKey_p = nullptr;
    ara::core::String returnedInstanceSpecifier;
    bool returnedStatus;

    returnedStatus = PhmEcuCfgTranslator::toComInstanceSpecifier(iRefContextKey_p, returnedInstanceSpecifier);

    EXPECT_EQ(returnedStatus, false);
    EXPECT_STREQ(returnedInstanceSpecifier.c_str(), "");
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
    // Run all tests
    retval = RUN_ALL_TESTS();
    return retval;
}