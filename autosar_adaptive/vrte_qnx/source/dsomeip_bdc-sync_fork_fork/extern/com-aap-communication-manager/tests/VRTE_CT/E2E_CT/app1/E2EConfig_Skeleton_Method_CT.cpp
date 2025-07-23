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
/// @file      E2EConfig_Skeleton_Method_CT.cpp
/// @brief     This component test case is to check the E2E Skeleton config for methods.
//==============================================================================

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
#include "com/testing/ct/e2e/testconfiginterface2_skeleton.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

class SkeletonImpl : public skeleton::TestConfigInterface2Skeleton
{
    using BaseClass = TestConfigInterface2Skeleton;

public:
    using BaseClass::BaseClass;

    virtual ara::core::Future<OutputMethodInOut_Profile4m> MethodInOut_Profile4m(const uint8_t) override
    {
        ara::core::Future<OutputMethodInOut_Profile4m> output;
        return output;
    };
    virtual ara::core::Future<OutputMethodOnlyOut_Profile4m> MethodOnlyOut_Profile4m(void) override
    {
        ara::core::Future<OutputMethodOnlyOut_Profile4m> output;
        return output;
    }
    virtual void MethodOnlyIn_Profile4m(const uint8_t) override
    {
    }
    virtual void Method_Profile4m(void) override
    {
    }
    virtual ara::core::Future<OutputMethod_NoProfile> Method_NoProfile(const uint8_t) override
    {
        ara::core::Future<OutputMethod_NoProfile> output;
        return output;
    }
    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode,
                                 ara::com::e2e::DataID,
                                 ara::com::e2e::MessageCounter) override
    {
    }
};

/// @brief E2E Skeleton Method Component Test
///
/// @page CT_E2EConfigSkeletonMethod
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonMethod_CT
///     :id: TS_CT_E2EConfigSkeletonMethod
///     :status: accepted
///     :tests: SWS_CM_EXT_10460_1, SWS_CM_EXT_90460_1, SWS_CM_EXT_10469,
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
///         Testing that E2E methods use the same configuration as in arxmls
///
///     .. doxygenpage:: CT_E2EConfigSkeletonMethod_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class E2EConfigSkeletonMethod_CT : public ::testing::Test
{
public:
    using MethodInOut_Profile4mImpl
        = com::binding_pipc::MethodServerSerialized<com::binding::MethodQueue<5U>, OutputMethodInOut_Profile4m, uint8_t>;
    using MethodOnlyOut_Profile4mImpl
        = com::binding_pipc::MethodServerSerialized<com::binding::MethodQueue<5U>, OutputMethodOnlyOut_Profile4m>;
    using MethodOnlyIn_Profile4mImpl
        = com::binding_pipc::MethodServerFireForgetSerialized<com::binding::MethodQueue<5U>, uint8_t>;
    using Method_Profile4mImpl = com::binding_pipc::MethodServerFireForget<com::binding::MethodQueue<5U>>;
    using Method_NoProfileImpl
        = com::binding_pipc::MethodServerSerialized<com::binding::MethodQueue<5U>, OutputMethod_NoProfile, uint8_t>;

    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).WillRepeatedly(Return());

        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process1"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).WillRepeatedly(Return());

        testConfigSkeleton = std::make_unique<SkeletonImpl>(testConfig_Instance,
                                                            ara::com::MethodCallProcessingMode::kPoll);
        ASSERT_TRUE(testConfigSkeleton);
    };

    const ara::com::InstanceIdentifier testConfig_Instance{"SOMEIP:2"};
    ara::com::UniquePtr<skeleton::TestConfigInterface2Skeleton> testConfigSkeleton;
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_E2EConfigSkeletonMethod_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     E2EProfileConfiguration and End2EndMethodProtectionProps for Method with input.                       The profiles have the same values as they were configured.
///     
///     2     E2EProfileConfiguration and End2EndMethodProtectionProps for Method without input                     The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector and the checker of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
namespace method
{
TEST_F(E2EConfigSkeletonMethod_CT, TestE2EConfigSkeletonMethodInOut)
{
    // Profile04m
    {
        MethodInOut_Profile4mImpl* pImpl = dynamic_cast<MethodInOut_Profile4mImpl*>(
            testConfigSkeleton->executerInstanceMethodInOut_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->outputProtector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 100);
                EXPECT_EQ(mConfig.minDataLength, 20); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 40); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 100);
                EXPECT_EQ(mConfig.minDataLength, 20); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 40); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(
            testConfigSkeleton->executerInstanceMethod_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

TEST_F(E2EConfigSkeletonMethod_CT, TestE2EConfigSkeletonMethodOnlyOut)
{
    // Profile04m
    {
        MethodOnlyOut_Profile4mImpl* pImpl = dynamic_cast<MethodOnlyOut_Profile4mImpl*>(
            testConfigSkeleton->executerInstanceMethodOnlyOut_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(pImpl->outputProtector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto& mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 101);
                EXPECT_EQ(mConfig.minDataLength, 21); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 41); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 101);
                EXPECT_EQ(mConfig.minDataLength, 21); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 41); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(
            testConfigSkeleton->executerInstanceMethod_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}
} // namespace method

// clang-format off
/// @page CT_E2EConfigSkeletonMethod_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     E2EProfileConfiguration and End2EndMethodProtectionProps for MethodFireForget with input.             The profiles have the same values as they were configured.
///     
///     2     E2EProfileConfiguration and End2EndMethodProtectionProps for MethodFireForget without input           The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the protector and the checker of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[PRS_E2E_EXT_00319_00001]}
namespace fireandforgetmethod
{
TEST_F(E2EConfigSkeletonMethod_CT, TestE2EConfigSkeletonMethodOnlyIn)
{
    // Profile04m
    {
        MethodOnlyIn_Profile4mImpl* pImpl = dynamic_cast<MethodOnlyIn_Profile4mImpl*>(
            testConfigSkeleton->executerInstanceMethodOnlyIn_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 102);
                EXPECT_EQ(mConfig.minDataLength, 22); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 42); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(
            testConfigSkeleton->executerInstanceMethod_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

/// @addtogroup CT_E2EConfigSkeletonMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for MethodFireForget without input**
///
/// **Test Steps**
///     1. Get a method.
///     2. Get the checker of the method.
///     3. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
//@ID{[SWS_CM_EXT_10460_1, SWS_CM_EXT_90460_1]}
//@ID{[PRS_E2E_EXT_00319_00001]}
TEST_F(E2EConfigSkeletonMethod_CT, TestE2EConfigSkeletonMethod)
{
    // Profile04m
    {
        Method_Profile4mImpl* pImpl = dynamic_cast<Method_Profile4mImpl*>(
            testConfigSkeleton->executerInstanceMethod_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(pImpl->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto& mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 103);
                EXPECT_EQ(mConfig.minDataLength, 23); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 43); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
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
        Method_NoProfileImpl* pImpl = dynamic_cast<Method_NoProfileImpl*>(
            testConfigSkeleton->executerInstanceMethod_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(pImpl->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}
} // namespace fireandforgetmethod

// clang-format off
/// @page CT_E2EConfigSkeletonMethod_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     Configuration for whether an E2E instance has method.                                                 ComException is thrown if has a E2EMethod.
///                                                                                                                 ComException is not thrown if has no E2EMethod.  
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Call the TestConfigInterface2Skeleton method which Method E2E is set.
///     2. Call the TestConfigInterface2Skeleton method which Method E2E is not set.
///
/// @endverbatim
/// @}
// clang-format on
namespace e2emethod
{
TEST_F(E2EConfigSkeletonMethod_CT, TestE2EConfig_hasE2EMethods)
{
    EXPECT_THROW(SkeletonImpl(testConfig_Instance, ara::com::MethodCallProcessingMode::kEvent), ara::com::ComException);
    const ara::com::InstanceIdentifier testConfig_ImplicitInstance{"IMPLICIT:2"};
    EXPECT_NO_THROW(SkeletonImpl(testConfig_ImplicitInstance, ara::com::MethodCallProcessingMode::kEvent));
}
} // namespace e2emethod
