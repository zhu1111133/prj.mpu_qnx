//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      E2EConfig_Proxy_Event_S2S_CT.cpp
/// @brief     This component test case is to check the E2E Proxy config for S2S events.
//==============================================================================

// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "Profile04_Checker.hpp"
#include "Profile05_Checker.hpp"
#include "Profile06_Checker.hpp"
#include "Profile07_Checker.hpp"
#include "Profile11_Checker.hpp"
#include "com/testing/ct/e2e/testconfiginterface_proxy.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

com::s2s::S2SE2ECheckerConfig* getS2S2ECheckerConfig(uint32_t startPosition,
                                                     std::vector<com::s2s::S2SE2ECheckerConfig>& checkers)
{
    for (auto& checker : checkers)
    {
        if (checker.startPosition == startPosition)
        {
            return &checker;
        }
    }
    return nullptr;
}

/// @brief E2E Proxy Event S2S Component Test
///
/// @page CT_E2EConfigProxyEventS2S
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigProxyEventS2S_CT
///     :id: TS_CT_E2EConfigProxyEventS2S
///     :status: accepted
///     :tests: SWS_CM_EXT_90402_1, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that the S2S E2E config is parsed correctly from the arxml files
///
///
///     **Test Design**
///
///         Testing that S2S E2E use the same configuration as in arxmls
///
///     .. doxygenpage:: CT_E2EConfigProxyEventS2S_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class E2EConfigProxyEventS2S_CT : public ::testing::Test
{
public:
    using S2SEventImpl = com::binding_pipc::S2SEventSubscriber<10U, StructS2S>;

    void SetUp() override
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process1"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerUser).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterUser).WillRepeatedly(Return());

        testConfigProxy = std::make_unique<proxy::TestConfigInterfaceProxy>(handle);
        ASSERT_TRUE(testConfigProxy);
        pImpl = dynamic_cast<S2SEventImpl*>(testConfigProxy->eventS2S.pImpl.get());
        std::cout << pImpl << std::endl;
        ASSERT_TRUE(pImpl);
    }

    const proxy::TestConfigInterfaceProxy::HandleType handle{com::DeploymentType::SOME_IP, 1U, 10U, 0U};
    ara::com::UniquePtr<proxy::TestConfigInterfaceProxy> testConfigProxy;
    pipc::transport::MsgDispatcher dispatcher;
    S2SEventImpl* pImpl;
};

// clang-format off
/// @page CT_E2EConfigProxyEventS2S_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     EndToEndTransformationISignalProps and EndToEndTransformationDescription for Checker of S2S Event.    The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a checker of S2S event.
///     2. Check the E2E profile configuration of the checker.
///
/// @endverbatim
/// @}
// clang-format on
namespace proxyevents2s
{
TEST_F(E2EConfigProxyEventS2S_CT, TestE2EConfigProxyEventS2S)
{
    ASSERT_EQ(pImpl->checkers_.size(), 5);

    // SignalGroup1 Profile04
    {
        auto ps2sE2ECheckerConfig = getS2S2ECheckerConfig(0, pImpl->checkers_);
        ASSERT_TRUE(ps2sE2ECheckerConfig);

        auto checker_ = dynamic_cast<::com::e2e::profile04::Checker*>(ps2sE2ECheckerConfig->checker.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto& mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04);
            EXPECT_EQ(mConfig.dataId, 101);
            EXPECT_EQ(mConfig.minDataLength, 12); // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 0);
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, false);
            EXPECT_EQ(smConfig.maxErrorStateInvalid, 6);
            EXPECT_EQ(smConfig.maxErrorStateInit, 7);
            EXPECT_EQ(smConfig.maxErrorStateValid, 8);
            EXPECT_EQ(smConfig.minOkStateValid, 9);
            EXPECT_EQ(smConfig.minOkStateInit, 10);
            EXPECT_EQ(smConfig.minOkStateInvalid, 11);
            EXPECT_EQ(smConfig.windowSizeInit, 30);
            EXPECT_EQ(smConfig.windowSizeInvalid, 31);
            EXPECT_EQ(smConfig.windowSizeValid, 32);
        }
    }

    // SignalGroup2 Profile05
    {
        auto ps2sE2ECheckerConfig = getS2S2ECheckerConfig(14, pImpl->checkers_);
        ASSERT_TRUE(ps2sE2ECheckerConfig);

        auto checker_ = dynamic_cast<::com::e2e::profile05::Checker*>(ps2sE2ECheckerConfig->checker.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto& mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_05);
            EXPECT_EQ(mConfig.dataId, 102);
            EXPECT_EQ(mConfig.dataLength, 7); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 2);
            EXPECT_EQ(mConfig.offset, 0);
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
            EXPECT_EQ(smConfig.maxErrorStateInvalid, 13);
            EXPECT_EQ(smConfig.maxErrorStateInit, 14);
            EXPECT_EQ(smConfig.maxErrorStateValid, 15);
            EXPECT_EQ(smConfig.minOkStateValid, 16);
            EXPECT_EQ(smConfig.minOkStateInit, 17);
            EXPECT_EQ(smConfig.minOkStateInvalid, 18);
            EXPECT_EQ(smConfig.windowSizeInit, 33);
            EXPECT_EQ(smConfig.windowSizeInvalid, 34);
            EXPECT_EQ(smConfig.windowSizeValid, 35);
        }
    }

    // SignalGroup3 Profile06
    {
        auto ps2sE2ECheckerConfig = getS2S2ECheckerConfig(23, pImpl->checkers_);
        ASSERT_TRUE(ps2sE2ECheckerConfig);

        auto checker_ = dynamic_cast<::com::e2e::profile06::Checker*>(ps2sE2ECheckerConfig->checker.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto& mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_06);
            EXPECT_EQ(mConfig.dataId, 103);
            EXPECT_EQ(mConfig.minDataLength, 5);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 3);
            EXPECT_EQ(mConfig.offset, 0);
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, false);
            EXPECT_EQ(smConfig.maxErrorStateInvalid, 14);
            EXPECT_EQ(smConfig.maxErrorStateInit, 15);
            EXPECT_EQ(smConfig.maxErrorStateValid, 16);
            EXPECT_EQ(smConfig.minOkStateValid, 17);
            EXPECT_EQ(smConfig.minOkStateInit, 18);
            EXPECT_EQ(smConfig.minOkStateInvalid, 19);
            EXPECT_EQ(smConfig.windowSizeInit, 35);
            EXPECT_EQ(smConfig.windowSizeInvalid, 36);
            EXPECT_EQ(smConfig.windowSizeValid, 37);
        }
    }

    // SignalGroup4 Profile07
    {
        auto ps2sE2ECheckerConfig = getS2S2ECheckerConfig(31, pImpl->checkers_);
        ASSERT_TRUE(ps2sE2ECheckerConfig);

        auto checker_ = dynamic_cast<::com::e2e::profile07::Checker*>(ps2sE2ECheckerConfig->checker.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto& mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_07);
            EXPECT_EQ(mConfig.dataId, 104);
            EXPECT_EQ(mConfig.minDataLength, 28); // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 4);
            EXPECT_EQ(mConfig.offset, 0);
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
            EXPECT_EQ(smConfig.maxErrorStateInvalid, 15);
            EXPECT_EQ(smConfig.maxErrorStateInit, 16);
            EXPECT_EQ(smConfig.maxErrorStateValid, 17);
            EXPECT_EQ(smConfig.minOkStateValid, 18);
            EXPECT_EQ(smConfig.minOkStateInit, 19);
            EXPECT_EQ(smConfig.minOkStateInvalid, 20);
            EXPECT_EQ(smConfig.windowSizeInit, 37);
            EXPECT_EQ(smConfig.windowSizeInvalid, 38);
            EXPECT_EQ(smConfig.windowSizeValid, 39);
        }
    }

    // SignalGroup5 Profile11
    {
        auto ps2sE2ECheckerConfig = getS2S2ECheckerConfig(59, pImpl->checkers_);
        ASSERT_TRUE(ps2sE2ECheckerConfig);

        auto checker_ = dynamic_cast<::com::e2e::profile11::Checker*>(ps2sE2ECheckerConfig->checker.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto& mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 105);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::Lower12Bit);
            EXPECT_EQ(mConfig.dataLength, 3); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 3);
            EXPECT_EQ(mConfig.crcOffset, 0);
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
            EXPECT_EQ(smConfig.maxErrorStateInvalid, 16);
            EXPECT_EQ(smConfig.maxErrorStateInit, 17);
            EXPECT_EQ(smConfig.maxErrorStateValid, 18);
            EXPECT_EQ(smConfig.minOkStateValid, 19);
            EXPECT_EQ(smConfig.minOkStateInit, 20);
            EXPECT_EQ(smConfig.minOkStateInvalid, 21);
            EXPECT_EQ(smConfig.windowSizeInit, 39);
            EXPECT_EQ(smConfig.windowSizeInvalid, 40);
            EXPECT_EQ(smConfig.windowSizeValid, 41);
        }
    }
}
} // namespace proxyevents2s
