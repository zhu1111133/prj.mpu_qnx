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

///
/// @defgroup CT_E2EConfigSkeletonField_tests E2EConfig Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonField_CT
///     :id: TS_CT_E2EConfigSkeletonField
///     :status: verified
///     :tests: SWS_CM_90402, SWS_CM_10460
///
///         **Test Design**
///            Testing that E2E fields use the same configuration as in arxmls
///
///         .. doxygengroup:: CT_E2EConfigSkeletonField_Test_Cases
///             :project: VRTE
/// @endverbatim
class E2EConfigSkeletonField_CT : public ::testing::Test
{
public:
    using FieldImpl      = com::binding_pipc::FieldPublisherSerialized<uint8_t>;
    using Notifier       = FieldImpl::Notifier;
    using Getter         = FieldImpl::Getter;
    using Setter         = FieldImpl::Setter;

    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).WillRepeatedly(Return());

        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("E2E_Process2"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).WillRepeatedly(Return());

        testConfigSkeleton
            = std::make_unique<skeleton::TestConfigInterfaceSkeleton>(testConfig_Instance,
                                                                      ara::com::MethodCallProcessingMode::kPoll);
        ASSERT_TRUE(testConfigSkeleton);
    };

    const ara::com::InstanceIdentifier testConfig_Instance{"1"};
    ara::com::UniquePtr<skeleton::TestConfigInterfaceSkeleton> testConfigSkeleton;
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    pipc::transport::MsgDispatcher dispatcher;
};

/// @addtogroup CT_E2EConfigSkeletonField_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndEventProtectionProps for Protector of Notifier**
///
/// **Test Steps**
///     1. Get a field.
///     2. Get the notifier of the field.
///     3. Get the protector of the notifier.
///     4. Check the E2E profile configuration of the protector.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
//@ID{[SWS_CM_90402]}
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
            auto& mConfig = protector_->mConfig;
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
            auto& mConfig = protector_->mConfig;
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
            auto& mConfig = protector_->mConfig;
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
            auto& mConfig = protector_->mConfig;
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
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 5);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::LOWER_12_BIT);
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

/// @addtogroup CT_E2EConfigSkeletonField_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for Get**
///
/// **Test Steps**
///     1. Get a field.
///     2. Get the getter of the field.
///     3. Get the protector and the checker of the getter.
///     4. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
//@ID{[SWS_CM_10460]}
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
            auto checker_ = dynamic_cast<::com::e2e::profile04m::Checker*>(getter->argsChecker_.get());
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

/// @addtogroup CT_E2EConfigSkeletonField_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndMethodProtectionProps for Set**
///
/// **Test Steps**
///     1. Get a field.
///     2. Get the setter of the field.
///     3. Get the protector and the checker of the setter.
///     4. Check the E2E profile configuration of the protector and the checker.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
//@ID{[SWS_CM_10460]}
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
                auto& mConfig = protector_->mConfig;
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
                auto& mConfig = checker_->mConfig;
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

/// @addtogroup CT_E2EConfigSkeletonField_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Configuration for whether a field has an E2E method**
///
/// **Test Steps**
///     Call the TestConfigInterfaceSkeleton method with MethodCallProcessingMode::kEvent.
///
/// **Expected Result:**
///     ComException is thrown if has a E2EMethod.
///     ComException is not thrown if has no E2EMethod.
/// @endverbatim
TEST_F(E2EConfigSkeletonField_CT, TestE2EConfig_hasE2EMethods)
{
    EXPECT_THROW(skeleton::TestConfigInterfaceSkeleton(testConfig_Instance, ara::com::MethodCallProcessingMode::kEvent),
                 ara::com::ComException);
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("ProcessError"));
    EXPECT_NO_THROW(
        skeleton::TestConfigInterfaceSkeleton(testConfig_Instance, ara::com::MethodCallProcessingMode::kEvent));
}
