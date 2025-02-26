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
/// @file      E2EConfig_Skeleton_Field_CT.cpp
/// @brief     This component test case is to check the E2E Skeleton config for fields.
//==============================================================================

// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "ClientFlatConfig.cpp"
#include "Profile04_Protector.hpp"
#include "Profile04m_Checker.hpp"
#include "Profile04m_Protector.hpp"
#include "Profile05_Protector.hpp"
#include "Profile06_Protector.hpp"
#include "Profile07_Protector.hpp"
#include "Profile11_Protector.hpp"
#include "ProfileDisabled_Checker.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "com/testing/ct/e2e/testconfiginterface_skeleton.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

/// @brief E2E Skeleton Field Component Test
///
/// @page CT_E2EConfigSkeletonField
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonField_CT
///     :id: TS_CT_E2EConfigSkeletonField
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
///     .. doxygenpage:: CT_E2EConfigSkeletonField_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class E2EConfigSkeletonField_CT : public ::testing::Test
{
public:
    using FieldImpl = com::binding_pipc::FieldPublisherSerialized<1U, uint8_t>;
    using Notifier  = FieldImpl::Notifier;
    using Getter    = FieldImpl::Getter<com::binding::MethodQueue<4U>>;
    using Setter    = FieldImpl::Setter<com::binding::MethodQueue<4U>>;

    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).WillRepeatedly(Return());

        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process1"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).WillRepeatedly(Return());

        testConfigSkeleton
            = std::make_unique<skeleton::TestConfigInterfaceSkeleton>(testConfig_Instance,
                                                                      ara::com::MethodCallProcessingMode::kPoll);
        ASSERT_TRUE(testConfigSkeleton);
    };

    const ara::com::InstanceIdentifier testConfig_Instance{"SOMEIP:1"};
    ara::com::UniquePtr<skeleton::TestConfigInterfaceSkeleton> testConfigSkeleton;
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_E2EConfigSkeletonField_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected serialize() result
/// ========= ================================================================================================== ========================================================================================
///     1     E2EProfileConfiguration and End2EndEventProtectionProps for Protector of Notifier.                    The profiles have the same values as they were configured.
///     
///     2     E2EProfileConfiguration and End2EndMethodProtectionProps for Get                                      The profiles have the same values as they were configured.
///
///     3     E2EProfileConfiguration and End2EndMethodProtectionProps for Set                                      The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a field.
///     2. Get the notifier/getter/setter of the field.
///     3. Get the protector of the notifier/getter/setter.
///     4. Check the E2E profile configuration of the protector.
///
/// @endverbatim
/// @}
// clang-format on
namespace e2eProtectionProps
{
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(E2EConfigSkeletonField_CT, TestE2EConfigSkeletonFieldNotifier)
{
    // Profile04
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile4.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile04::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04);
            EXPECT_EQ(mConfig.dataId, 1);
            EXPECT_EQ(mConfig.minDataLength, 20);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 200); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile05
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile5.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile05::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_05);
            EXPECT_EQ(mConfig.dataId, 2);
            EXPECT_EQ(mConfig.dataLength, 30); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile06
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile6.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile06::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_06);
            EXPECT_EQ(mConfig.dataId, 3);
            EXPECT_EQ(mConfig.minDataLength, 40);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 400); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile07
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile7.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile07::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_07);
            EXPECT_EQ(mConfig.dataId, 4);
            EXPECT_EQ(mConfig.minDataLength, 60);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 600); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile11
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile11.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile11::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 5);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::Lower12Bit);
            EXPECT_EQ(mConfig.dataLength, 70); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.crcOffset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // no Profile
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto notifier = dynamic_cast<Notifier*>(pImpl->notifier_.get());
        ASSERT_TRUE(notifier);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(notifier->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
    }
}

//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(E2EConfigSkeletonField_CT, TestE2EConfigSkeletonFieldGet)
{
    // Profile04m
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto getter = dynamic_cast<Getter*>(pImpl->getter_.get());
        ASSERT_TRUE(getter);

        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(getter->outputProtector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto mConfig = protector_->mConfig;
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
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(getter->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto mConfig = checker_->mConfig;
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
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto getter = dynamic_cast<Getter*>(pImpl->getter_.get());
        ASSERT_TRUE(getter);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(getter->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(getter->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}

//@ID{[PRS_E2E_EXT_00319_00001, PRS_E2E_EXT_00319_00002]}
TEST_F(E2EConfigSkeletonField_CT, TestE2EConfigSkeletonFieldSet)
{
    // Profile04m
    {
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_Profile4m.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto setter = dynamic_cast<Setter*>(pImpl->setter_.get());
        ASSERT_TRUE(setter);
        // protector
        {
            auto protector_ = dynamic_cast<::com::e2e::profile04m::Protector*>(setter->outputProtector_.get());
            ASSERT_TRUE(protector_);

            // E2E profile configuration
            {
                auto mConfig = protector_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 200);
                EXPECT_EQ(mConfig.minDataLength, 30); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 60); // in byte
                EXPECT_EQ(mConfig.sourceId, 0);
                EXPECT_EQ(mConfig.maxDeltaCounter, 1);
                EXPECT_EQ(mConfig.offset, 0);
            }
        }

        // checker
        {
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(setter->argsChecker_.get());
            ASSERT_TRUE(checker_);

            // E2E profile configuration
            {
                auto mConfig = checker_->mConfig;
                EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04M);
                EXPECT_EQ(mConfig.dataId, 200);
                EXPECT_EQ(mConfig.minDataLength, 30); // in byte
                EXPECT_EQ(mConfig.maxDataLength, 60); // in byte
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
        FieldImpl* pImpl = dynamic_cast<FieldImpl*>(testConfigSkeleton->Field_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto setter = dynamic_cast<Setter*>(pImpl->setter_.get());
        ASSERT_TRUE(setter);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(setter->outputProtector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
        auto checker_ = dynamic_cast<::com::e2e::profile_disabled::Checker*>(setter->argsChecker_.get());
        ASSERT_TRUE(checker_);
        EXPECT_EQ(checker_->getE2EHeaderLength(), 0);
    }
}
} // namespace e2eProtectionProps
