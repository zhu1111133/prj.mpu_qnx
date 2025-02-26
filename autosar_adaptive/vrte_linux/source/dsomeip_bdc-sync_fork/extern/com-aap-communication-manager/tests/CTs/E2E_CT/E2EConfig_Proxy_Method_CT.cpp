//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "Profile04m_Checker.hpp"
#include "Profile04m_Protector.hpp"
#include "ProfileDisabled_Checker.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "com/testing/ct/e2e/testconfiginterface2_proxy.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

///
/// @defgroup CT_E2EConfigProxyMethod_tests E2EConfig Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigProxyMethod_CT
///     :id: TS_CT_E2EConfigProxyMethod
///     :status: verified
///     :tests: SWS_CM_10460, SWS_CM_90474, SWS_CM_10463, SWS_CM_90486, SWS_CM_90496
///
///         **Test Design**
///            Testing that E2E methods use the same configuration as in arxmls
///
///         .. doxygengroup:: CT_E2EConfigProxyMethod_Test_Cases
///             :project: VRTE
/// @endverbatim
class E2EConfigProxyMethod_CT : public ::testing::Test
{
public:
    using MethodInOut_Profile4mImpl   = com::binding_pipc::MethodClientSerialized<OutputMethodInOut_Profile4m, uint8_t>;
    using MethodOnlyOut_Profile4mImpl = com::binding_pipc::MethodClientSerialized<OutputMethodOnlyOut_Profile4m>;
    using MethodOnlyIn_Profile4mImpl  = com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>;
    using Method_Profile4mImpl        = com::binding_pipc::MethodClientFireForget<void>;
    using Method_NoProfileImpl        = com::binding_pipc::MethodClientSerialized<OutputMethod_NoProfile, uint8_t>;

    void SetUp() override
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("E2E_Process1"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerUser).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterUser).WillRepeatedly(Return());

        testConfigProxy = std::make_unique<proxy::TestConfigInterface2Proxy>(handle);
        ASSERT_TRUE(testConfigProxy);
    }

    const proxy::TestConfigInterface2Proxy::HandleType handle{com::DeploymentType::SOME_IP, 2U, 0U};
    ara::com::UniquePtr<proxy::TestConfigInterface2Proxy> testConfigProxy;
    pipc::transport::MsgDispatcher dispatcher;
};

/// @addtogroup CT_E2EConfigProxyMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for Method with input**
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector and the checker of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
///
/// @endverbatim
//@ID{[SWS_CM_10460, SWS_CM_90474, SWS_CM_10463, SWS_CM_90486, SWS_CM_90496]}
TEST_F(E2EConfigProxyMethod_CT, TestE2EConfigProxyMethodInOut)
{
    // Profile04m
    {
        MethodInOut_Profile4mImpl* pImpl = dynamic_cast<MethodInOut_Profile4mImpl*>(
            testConfigProxy->MethodInOut_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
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
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->checker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(testConfigProxy->Method_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

/// @addtogroup CT_E2EConfigProxyMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for Method without input**
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector and the checker of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
///
/// @endverbatim
//@ID{[SWS_CM_10460, SWS_CM_90474, SWS_CM_10463, SWS_CM_90486, SWS_CM_90496]}
TEST_F(E2EConfigProxyMethod_CT, TestE2EConfigProxyMethodOnlyOut)
{
    // Profile04m
    {
        MethodOnlyOut_Profile4mImpl* pImpl = dynamic_cast<MethodOnlyOut_Profile4mImpl*>(
            testConfigProxy->MethodOnlyOut_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 101);
                EXPECT_EQ(mConfig.minDataLength, 21); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 41); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->checker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 101);
                EXPECT_EQ(mConfig.minDataLength, 21); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 41); // in byte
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(testConfigProxy->Method_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

/// @addtogroup CT_E2EConfigProxyMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for MethodFireForget with input**
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
///
/// @endverbatim
//@ID{[SWS_CM_10460, SWS_CM_10463, SWS_CM_90486]}
TEST_F(E2EConfigProxyMethod_CT, TestE2EConfigProxyMethodOnlyIn)
{
    // Profile04m
    {
        MethodOnlyIn_Profile4mImpl* pImpl = dynamic_cast<MethodOnlyIn_Profile4mImpl*>(
            testConfigProxy->MethodOnlyIn_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 102);
                EXPECT_EQ(mConfig.minDataLength, 22); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 42); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }
    }

    // no Profile
    {
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(testConfigProxy->Method_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

/// @addtogroup CT_E2EConfigProxyMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for MethodFireForget without input**
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
///
/// @endverbatim
//@ID{[SWS_CM_10460, SWS_CM_10463, SWS_CM_90486]}
TEST_F(E2EConfigProxyMethod_CT, TestE2EConfigProxyMethod)
{
    // Profile04m
    {
        Method_Profile4mImpl* pImpl = dynamic_cast<Method_Profile4mImpl*>(testConfigProxy->Method_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->protector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 103);
                EXPECT_EQ(mConfig.minDataLength, 23); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 43); // in byte
                EXPECT_EQ(mConfig.sourceId, 201);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }
    }

    // no Profile
    {
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(testConfigProxy->Method_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->checker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}
