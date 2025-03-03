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

void SMtest(StateMachine& sm,
            InternalProfileCheckStatus addStatus,
            SMState expectedState,
            uint8_t expectedOk,
            uint8_t expectedError)
{
    EXPECT_EQ(sm.check(addStatus), expectedState);
    EXPECT_EQ(sm.m_okCount, expectedOk);
    EXPECT_EQ(sm.m_errorCount, expectedError);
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

TEST(StateMachine_UT, TestSMConfigOk)
{
    {
        StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
        EXPECT_EQ(StateMachine::isConfigValid(config), true);
    }
}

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

TEST(StateMachine_UT, TestSMNoDataStateToInit)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kNotAvailable), SMState::kNoData);
    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kNoNewData), SMState::kNoData);
    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kError), SMState::kNoData);

    EXPECT_EQ(sm.check(InternalProfileCheckStatus::kOk), SMState::kInit);
}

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

TEST(StateMachine_UT, TestSMInitToValid)
{
    StateMachineConfig config{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
    StateMachine sm(config, 0x11223344);

    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 0, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 1, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kInit, 2, 0);
    SMtest(sm, InternalProfileCheckStatus::kOk, SMState::kValid, 3, 0);
}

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

TEST(StateMachine_UT, TestSM100000RandomChecksAllWindowsEqual)
{
    StateMachineConfig config{100, 100, 100, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

TEST(StateMachine_UT, TestSM100000RandomChecksInitLargerThanInvalid)
{
    StateMachineConfig config{100, 60, 80, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

TEST(StateMachine_UT, TestSM100000RandomChecksInvalidLargerThanInit)
{
    StateMachineConfig config{100, 80, 60, false, 14, 14, 14, 14, 14, 14};
    StateMachine sm(config, 0x11223344);

    SMRandomTest(sm, 100000, 20);
}

} // namespace testing
} // namespace e2e
} // namespace com
