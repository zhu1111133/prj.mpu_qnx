//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      E2EConfig_Proxy_Field_CT.cpp
/// @brief     This component test case is to check the E2E Proxy config for fields.
//==============================================================================

// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "ClientFlatConfig.cpp"
#include "Profile04_Checker.hpp"
#include "Profile04m_Checker.hpp"
#include "Profile04m_Protector.hpp"
#include "Profile05_Checker.hpp"
#include "Profile06_Checker.hpp"
#include "Profile07_Checker.hpp"
#include "Profile11_Checker.hpp"
#include "ProfileDisabled_Checker.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "com/testing/ct/e2e/testconfiginterface_proxy.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

/// @brief E2E Proxy Field Component Test
///
/// @page CT_E2EConfigProxyField
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigProxyField_CT
///     :id: TS_CT_E2EConfigProxyField
///     :status: accepted
///     :tests: SWS_CM_EXT_90402_1, SWS_CM_EXT_10460_1,
///             PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002,
///             SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that the E2E config is parsed correctly from the arxml files
///
///
///     **Test Design**
///
///         Testing that E2E fields use the same configuration as in arxmls
///
///     .. doxygenpage:: CT_E2EConfigProxyField_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class E2EConfigProxyField_CT : public ::testing::Test
{
public:
    using FieldImpl       = com::binding_pipc::FieldSubscriberSerialized<10U, uint8_t>;
    using EventSubscriber = com::binding_pipc::EventSubscriberSerialized<10U, uint8_t>;
    using Getter          = com::binding_pipc::MethodClientSerialized<uint8_t>;
    using Setter          = com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>;

    void SetUp() override
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process1"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerUser).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterUser).WillRepeatedly(Return());

        testConfigProxy = std::make_unique<proxy::TestConfigInterfaceProxy>(handle);
        ASSERT_TRUE(testConfigProxy);
    }

    const proxy::TestConfigInterfaceProxy::HandleType handle{com::DeploymentType::SOME_IP, 1U, 10U, 0U};
    ara::com::UniquePtr<proxy::TestConfigInterfaceProxy> testConfigProxy;
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_E2EConfigProxyField_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     E2EProfileConfiguration and End2EndEventProtectionProps for Checker of Notifier.                      The profiles have the same values as they were configured.
///     
///     2     E2EProfileConfiguration and End2EndMethodProtectionProps for Get                                      The profiles have the same values as they were configured.
///
///     3     E2EProfileConfiguration and End2EndMethodProtectionProps for Set                                      The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a field.
///     2. Get the notifier/getter/setter of the field.
///     3. Get the checker of the notifier/getter/setter.
///     4. Check the E2E profile configuration of the checker.
///
/// @endverbatim
/// @}
// clang-format on
namespace e2eprotectionprops
{
//@ID{[SWS_CM_EXT_90402_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(E2EConfigProxyField_CT, TestE2EConfigProxyFieldNotifier)
{
    // Profile04
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile4.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile04::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04);
            EXPECT_EQ(mConfig.dataId, 1);
            EXPECT_EQ(mConfig.minDataLength, 20);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 200); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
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

    // Profile05
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile5.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile05::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_05);
            EXPECT_EQ(mConfig.dataId, 2);
            EXPECT_EQ(mConfig.dataLength, 30); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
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

    // Profile06
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile6.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile06::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_06);
            EXPECT_EQ(mConfig.dataId, 3);
            EXPECT_EQ(mConfig.minDataLength, 40);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 400); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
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

    // Profile07
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile7.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile07::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_07);
            EXPECT_EQ(mConfig.dataId, 4);
            EXPECT_EQ(mConfig.minDataLength, 60);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 600); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }

        // state machine
        {
            auto& smConfig = checker_->m_stateMachine.m_config;
            EXPECT_EQ(smConfig.clearFromValidToInvalid, false);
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

    // Profile11
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile11.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile11::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);

        // E2E profile configuration
        {
            auto mConfig = checker_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 5);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::Lower12Bit);
            EXPECT_EQ(mConfig.dataLength, 70); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.crcOffset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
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

    // no Profile
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<EventSubscriber*>(pImpl->notifier.get());
        ASSERT_TRUE(notifier);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(notifier->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

//@ID{[SWS_CM_EXT_10460_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(E2EConfigProxyField_CT, TestE2EConfigProxyFieldGet)
{
    // Profile04m
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto getter = dynamic_cast<Getter*>(pImpl->getter.get());
        ASSERT_TRUE(getter);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(getter->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 100);
                EXPECT_EQ(mConfig.minDataLength, 20); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 40); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(getter->checker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 100);
                EXPECT_EQ(mConfig.minDataLength, 20); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 40); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }

            // state machine
            {
                auto& smConfig = checker_->m_stateMachine.m_config;
                EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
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
    }

    // no Profile
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto getter = dynamic_cast<Getter*>(pImpl->getter.get());
        ASSERT_TRUE(getter);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(getter->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(getter->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

//@ID{[SWS_CM_EXT_10460_1]}
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(E2EConfigProxyField_CT, TestE2EConfigProxyFieldSet)
{
    // Profile04m
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto setter = dynamic_cast<Setter*>(pImpl->setter.get());
        ASSERT_TRUE(setter);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(setter->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 200);
                EXPECT_EQ(mConfig.minDataLength, 30); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 60); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(setter->checker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 200);
                EXPECT_EQ(mConfig.minDataLength, 30); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 60); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }

            // state machine
            {
                auto& smConfig = checker_->m_stateMachine.m_config;
                EXPECT_EQ(smConfig.clearFromValidToInvalid, true);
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
    }

    // no Profile
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigProxy->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto setter = dynamic_cast<Setter*>(pImpl->setter.get());
        ASSERT_TRUE(setter);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(setter->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(setter->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}
} // namespace e2eprotectionprops
