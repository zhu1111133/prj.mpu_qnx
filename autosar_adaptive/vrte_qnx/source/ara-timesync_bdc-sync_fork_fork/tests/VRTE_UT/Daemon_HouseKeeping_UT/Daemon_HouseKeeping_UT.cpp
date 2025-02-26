// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) 2024 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================

#include <gtest/gtest.h>

#include "SignalMock.h"
#include <memory>

#define sigaction Mock_sigaction
#define sigemptyset Mock_sigemptyset
#define raise Mock_raise
#define private public
#include "daemon/HouseKeeping.cpp"
#undef private
#undef raise
#undef sigemptyset
#undef sigaction

using  ara::tsync::HouseKeeping;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::HasSubstr;

namespace testing {
namespace daemon_housekeeping_ut {

class DaemonHouseKeepingFixture : public ::testing::Test {

public:
    DaemonHouseKeepingFixture()
    {
    }
    void SetUp() override
    {
        exitFlag = 0;
        signalInProgress = 0;
    }

    void TearDown() override
    {   
    }
protected:
};

TEST_F(DaemonHouseKeepingFixture, InitSignals_OnRegisterSigactionFailure_Fails)
{   
    Mock_Signal mockSignal;
    g_mockSignalPtr = &mockSignal;
    EXPECT_CALL(mockSignal, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(mockSignal, sigaction(_, _, _)).Times(2).WillRepeatedly(Return(1));
    std::shared_ptr<HouseKeeping> p_houseKeeping = std::make_shared<HouseKeeping>();
    p_houseKeeping->InitSignals();
}

TEST_F(DaemonHouseKeepingFixture, InitSignals_OnRegisterSigactionSuccess_Succeeds)
{   
    Mock_Signal mockSignal;
    g_mockSignalPtr = &mockSignal;

    EXPECT_CALL(mockSignal, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(mockSignal, sigaction(_, _, _)).Times(2).WillRepeatedly(Return(0));

    std::shared_ptr<HouseKeeping> p_houseKeeping = std::make_shared<HouseKeeping>();
    p_houseKeeping->InitSignals();
}

TEST_F(DaemonHouseKeepingFixture, SignalHandler_HandleMultiSignals_Succeeds)
{   
    Mock_Signal mockSignal;
    g_mockSignalPtr = &mockSignal;

    EXPECT_CALL(mockSignal, raise(_)).Times(1).WillRepeatedly(Return(0));
    SignalHandler(SIGINT);
    SignalHandler(SIGTERM);
    SignalHandler(SIGABRT);
}

}  // namespace daemon_housekeeping_ut
}  // namespace testing
