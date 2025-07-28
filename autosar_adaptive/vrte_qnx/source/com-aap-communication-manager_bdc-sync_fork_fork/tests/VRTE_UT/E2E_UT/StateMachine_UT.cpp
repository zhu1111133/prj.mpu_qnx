//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <sstream>

// Unit under Test
#define private public
#include "StateMachine.cpp"
#undef private

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace testing
{
using namespace com::e2e;
using namespace ara::com::e2e;

/// @defgroup E2E_UT_StateMachine_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateMachine_UT
///     :id: TS_UT_E2E_StateMachine
///     :status: accepted
///     :tests: PRS_E2E_00466, PRS_E2E_00467, PRS_E2E_00607, PRS_E2E_00669, PRS_E2E_CONSTR_03176,
///             PRS_E2E_CONSTR_03177, PRS_E2E_CONSTR_03178, PRS_E2E_CONSTR_06301, PRS_E2E_CONSTR_06302,
///             SWS_CM_EXT_90413, SWS_CM_EXT_90417, SWS_CM_EXT_90422_1, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E StateMachine.
///
///     **Test Design**
///
///         Check the check function of StateMachine.
///
///         .. doxygengroup:: E2E_UT_StateMachine_Test_Cases
///             :project: VRTE
///
/// @endverbatim

void SMtest(StateMachine& sm,
            InternalProfileCheckStatus addStatus,
            SMState expectedState,
            uint8_t expectedOk,
            uint8_t expectedError)
{
    uint8_t beforeIndex = sm.m_windowTopIndex;
    SMState beforeState = sm.m_State;
    EXPECT_EQ(sm.check(addStatus), expectedState);
    EXPECT_EQ(sm.m_State, expectedState);
    EXPECT_EQ(sm.m_okCount, expectedOk);
    EXPECT_EQ(sm.m_errorCount, expectedError);
    if (sm.m_config.clearFromValidToInvalid && sm.m_State == SMState::kInvalid && beforeState != SMState::kInvalid)
    {
        EXPECT_EQ(sm.m_windowTopIndex, 0);
        for (uint32_t i = 0; i < sm.m_profileStatusWindow.size(); i++)
        {
            EXPECT_EQ(sm.m_profileStatusWindow[i], InternalProfileCheckStatus::kNotAvailable);
        }
    }
    else if (beforeState != SMState::kInit && beforeState != SMState::kValid && beforeState != SMState::kInvalid)
    {
        EXPECT_EQ(sm.m_windowTopIndex, beforeIndex);
        EXPECT_EQ(sm.m_profileStatusWindow[beforeIndex], InternalProfileCheckStatus::kNotAvailable);
    }
    else if (beforeIndex == sm.m_profileStatusWindow.size() - 1)
    {
        EXPECT_EQ(sm.m_windowTopIndex, 0);
        EXPECT_EQ(sm.m_profileStatusWindow[beforeIndex], addStatus);
    }
    else
    {
        EXPECT_EQ(sm.m_windowTopIndex, beforeIndex + 1);
        EXPECT_EQ(sm.m_profileStatusWindow[beforeIndex], addStatus);
    }
}

void SMRandomTest(StateMachine& sm, uint32_t numOfTimes, uint32_t performCheck)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    for (uint32_t i = 0; i < numOfTimes; i++)
    {
        InternalProfileCheckStatus randomStatus = static_cast<InternalProfileCheckStatus>(std::rand() % 7);
        sm.check(randomStatus);
        if (i % performCheck == 0)
        {
            uint8_t okCount     = 0;
            uint8_t errorCount  = 0;
            uint8_t oldestIndex = sm.getOldestIndex();

            do
            {
                if (sm.m_profileStatusWindow[oldestIndex] == InternalProfileCheckStatus::kOk)
                {
                    okCount++;
                }
                else if (sm.m_profileStatusWindow[oldestIndex] == InternalProfileCheckStatus::kError)
                {
                    errorCount++;
                }

                oldestIndex++;
                if (oldestIndex == sm.m_profileStatusWindow.size())
                {
                    oldestIndex = 0;
                }
            } while (oldestIndex != sm.m_windowTopIndex);

            EXPECT_EQ(okCount, sm.m_okCount);
            EXPECT_EQ(errorCount, sm.m_errorCount);
        }
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine with valid config**
///
/// **Test Steps**
///  1. Create StateMachineConfig.
///
/// **Expected Result**
///  StateMachineConfig is valid.
///
/// @endverbatim
TEST(StateMachine_UT, TestSMConfigOk)
{
    {
        StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), true);
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine config with WindowSizeError**
///
/// **Test Steps**
///  1. Create StateMachineConfig.
///
/// **Expected Result**
///  StateMachineConfig is invalid.
///
/// @endverbatim
// @ID{[PRS_E2E_CONSTR_03176]}
// @ID{[PRS_E2E_CONSTR_06301]}
// @ID{[PRS_E2E_CONSTR_06302]}
TEST(StateMachine_UT, TestSMConfigWindowSizeError)
{
    {
        StateMachineConfig config{0, 9, 8, false, 4, 4, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{9, 10, 8, false, 4, 4, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{9, 8, 10, false, 4, 4, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine config with MaxErrorStateError**
///
/// **Test Steps**
///  1. Create StateMachineConfig.
///
/// **Expected Result**
///  StateMachineConfig is invalid.
///
/// @endverbatim
// @ID{[PRS_E2E_CONSTR_03177]}
TEST(StateMachine_UT, TestSMConfigMaxErrorStateError)
{
    {
        StateMachineConfig config{10, 9, 8, false, 5, 5, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{10, 9, 8, false, 4, 5, 5, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine config with MinOkStateError**
///
/// **Test Steps**
///  1. Create StateMachineConfig.
///
/// **Expected Result**
///  StateMachineConfig is invalid.
///
/// @endverbatim
// @ID{[PRS_E2E_CONSTR_03178]}
TEST(StateMachine_UT, TestSMConfigMinOkStateError)
{
    {
        StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 0, 0, 0};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 2, 2, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 2, 2};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine config with WindowSizeValidError**
///
/// **Test Steps**
///  1. Create StateMachineConfig.
///
/// **Expected Result**
///  StateMachineConfig is invalid.
///
/// @endverbatim
// @ID{[PRS_E2E_CONSTR_03178]}
TEST(StateMachine_UT, TestSMConfigWindowSizeValidError)
{
    {
        StateMachineConfig config{10, 9, 8, false, 6, 1, 7, 5, 1, 6};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }

    {
        StateMachineConfig config{10, 9, 8, false, 7, 6, 7, 6, 5, 6};
        EXPECT_EQ(StateMachine::isConfigValid(config), false);
    }
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine construction**
///
/// **Test Steps**
///  1. Create StateMachine.
///
/// **Expected Result**
///  StateMachine parameters and expectations are satisfied.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
TEST(StateMachine_UT, TestSMConstructor)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    EXPECT_EQ(sm.m_dataId, 0x11223344);
    EXPECT_EQ(sm.m_profileStatusWindow.size(), config.windowSizeValid);
    for (uint32_t i = 0; i < sm.m_profileStatusWindow.size(); i++)
    {
        EXPECT_EQ(sm.m_profileStatusWindow[i], InternalProfileCheckStatus::kNotAvailable);
    }
    EXPECT_EQ(sm.m_State, SMState::kNoData);
    EXPECT_EQ(sm.m_windowTopIndex, 0);
    EXPECT_EQ(sm.m_currentWindowSize, 0);
    EXPECT_EQ(sm.m_okCount, 0);
    EXPECT_EQ(sm.m_errorCount, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine check function with kNoData state**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check.
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State is as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMNoDataStateToInit)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kNotAvailable), SMState::kNoData);
    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kNoNewData), SMState::kNoData);
    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kError), SMState::kNoData);

    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kOk), SMState::kInit);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine counts are counted correctly**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest)
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00466]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMOverflowVector)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);        // m_okCounter = 1
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);        // m_okCounter = 2
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 1);     // m_errorCounter = 1
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 2);     // m_errorCounter = 2
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 3);     // m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 2, 3); // m_okCounter = 2, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 2, 3); // m_okCounter = 2, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 2, 3); // m_okCounter = 2, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 1, 3); // m_okCounter = 1, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 0, 3); // m_okCounter = 0, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 0, 2); // m_okCounter = 0, m_errorCounter = 2
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInit, 0, 1); // m_okCounter = 0, m_errorCounter = 1
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);        // m_okCounter = 1, m_errorCounter = 0
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);        // m_okCounter = 2, m_errorCounter = 0
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 1);     // m_okCounter = 2, m_errorCounter = 1
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 2);     // m_okCounter = 2, m_errorCounter = 2
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 3);     // m_okCounter = 2, m_errorCounter = 3
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 2, 4);     // m_okCounter = 2, m_errorCounter = 4
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 2, 5);  // m_okCounter = 2, m_errorCounter = 5
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kInit to kValid**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest)
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMInitToValid)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kInit to kInvalid with no clear counts**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///  Counts are not cleared when state changes kInit to kInvalid.
///
/// @endverbatim
// @ID{[PRS_E2E_00607]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMInitToInvalidNoClear)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 5);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kInit to kInvalid with clear counts**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///  Counts are cleared when state changes kInit to kInvalid.
///
/// @endverbatim
// @ID{[PRS_E2E_00467]}
// @ID{[PRS_E2E_00607]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMInitToInvalidWithClear)
{
    StateMachineConfig config{10, 9, 8, true, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kValid to kInvalid with no clear counts**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///  Counts are not cleared when state changes kValid to kInvalid.
///
/// @endverbatim
// @ID{[PRS_E2E_00607]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMValidToInvalidNoClear)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 3, 5);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kValid to kInvalid with clear counts**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///  Counts are cleared when state changes kValid to kInvalid.
///
/// @endverbatim
// @ID{[PRS_E2E_00467]}
// @ID{[PRS_E2E_00607]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMValidToInvalidWithClear)
{
    StateMachineConfig config{10, 9, 8, true, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kValid, 3, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine state changes kInvalid to kValid**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00607]}
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMInvalidToValid)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 5);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInvalid, 1, 5);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInvalid, 2, 5);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInvalid, 3, 5);
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInvalid, 3, 5);
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kValid, 3, 4);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine check function with other profile state**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMCheckWithOtherProfileValues)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kNotAvailable, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kCheckDisabled, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kWrongSequence, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kWrongSequence, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kWrongSequence, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kWrongSequence, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kRepeated, SMState::kInvalid, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kRepeated, SMState::kInvalid, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kRepeated, SMState::kInvalid, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kRepeated, SMState::kInvalid, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInvalid, 1, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine ok count is counted correctly**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values. State and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMCheckOnlyOk)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 4, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 5, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 6, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 7, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 8, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 9, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 10, 0);
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kValid, 9, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine error count is counted correctly**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values, and state and counts are as expected.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestSMCheckOnlyError)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 1);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 2);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 3);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInit, 0, 4);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 5);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 6);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 7);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 8);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kError, SMState::kInvalid, 0, 9);
    SMtest(sm, InternalProfileCheckStatus::kNoNewData, SMState::kInvalid, 0, 8);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine check function 100000 times with random state and all the same windows parameter**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check with random state 100000 times (SMRandomTest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values 100000 times, counts are counted correctly.
///
/// @endverbatim
TEST(StateMachine_UT, TestSM100000RandomChecksAllWindowsEqual)
{
    StateMachineConfig config{100, 100, 100, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine check function 100000 times with random state and WindowsInit larger than
/// WindowsInvalid**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check with random state 100000 times (SMRandomTest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values 100000 times, counts are counted correctly.
///
/// @endverbatim
TEST(StateMachine_UT, TestSM100000RandomChecksInitLargerThanInvalid)
{
    StateMachineConfig config{100, 60, 80, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine check function 100000 times with random state and WindowsInvalid larger than
/// WindowsInit**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check with random state 100000 times (SMRandomTest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values 100000 times, counts are counted correctly.
///
/// @endverbatim
TEST(StateMachine_UT, TestSM100000RandomChecksInvalidLargerThanInit)
{
    StateMachineConfig config{100, 80, 60, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine check function with kStateMDisabled and undefined state**
///
/// **Test Steps**
///  1. Create StateMachine.
///  2. Call check, validate m_okCount and m_errorCount (SMtest).
///
/// **Expected Result**
///  StateMachine check function verifies the input values and does not change state.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestCheckWithInvalidState)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    sm.m_State = SMState::kStateMDisabled;
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kStateMDisabled, 0, 0);

    sm.m_State = static_cast<SMState>(0xFF);
    SMtest(sm, InternalProfileCheckStatus::kOk, static_cast<SMState>(0xFF), 0, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine changeState with kNoData, kStateMDisabled and undefined state**
///
/// **Test Steps**
///  1. Call changeState with different states.
///
/// **Expected Result**
///  StateMachine changeState function verifies the input values and does not change parameter.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
// @ID{[SWS_CM_EXT_90417]}
TEST(StateMachine_UT, TestChangeStateWithInvalidNextState)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    sm.changeState(SMState::kNoData);
    EXPECT_EQ(sm.m_currentWindowSize, 0);

    sm.changeState(SMState::kStateMDisabled);
    EXPECT_EQ(sm.m_currentWindowSize, 0);

    sm.changeState(static_cast<SMState>(0xFF));
    EXPECT_EQ(sm.m_currentWindowSize, 0);
}

/// @addtogroup E2E_UT_StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check StateMachine Members Exist**
///
/// **Test Steps**
///  1. Call StateMachine members.
///
/// **Expected Result**
///  The code compiles, meaning m_profileStatusWindow, m_windowTopIndex, m_okCount,
///  m_errorCount and m_State are present.
///
/// @endverbatim
// @ID{[PRS_E2E_00669]}
TEST(StateMachine_UT, TestCheckMembersExist)
{
    static_cast<void>(decltype(std::declval<StateMachine>().m_profileStatusWindow)());
    static_cast<void>(decltype(std::declval<StateMachine>().m_windowTopIndex)());
    static_cast<void>(decltype(std::declval<StateMachine>().m_okCount)());
    static_cast<void>(decltype(std::declval<StateMachine>().m_errorCount)());
    static_cast<void>(decltype(std::declval<StateMachine>().m_State)());
}
} // namespace testing
} // namespace e2e
} // namespace com
