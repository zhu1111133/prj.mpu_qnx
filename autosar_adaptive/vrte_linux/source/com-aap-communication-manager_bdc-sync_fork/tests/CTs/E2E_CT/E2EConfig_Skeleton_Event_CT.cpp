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
#include "Profile05_Protector.hpp"
#include "Profile06_Protector.hpp"
#include "Profile07_Protector.hpp"
#include "Profile11_Protector.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "com/testing/ct/e2e/testconfiginterface_skeleton.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

///
/// @defgroup CT_E2EConfigSkeletonEvent_tests E2EConfig Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonEvent_CT
///     :id: TS_CT_E2EConfigSkeletonEvent
///     :status: verified
///     :tests: SWS_CM_90402
///
///         **Test Design**
///            Testing that E2E events use the same configuration as in arxmls
///
///         .. doxygengroup:: CT_E2EConfigSkeletonEvent_Test_Cases
///             :project: VRTE
/// @endverbatim
class E2EConfigSkeletonEvent_CT : public ::testing::Test
{
public:
    using EventPublisher = com::binding_pipc::EventPublisherSerialized<1U, uint8_t>;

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

/// @addtogroup CT_E2EConfigSkeletonEvent_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2EProfileConfiguration and End2EndEventProtectionProps for Protector of Event**
///
/// **Test Steps**
///     1. Get a event.
///     2. Get the protector of the event.
///     3. Check the E2E profile configuration of the protector.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
//@ID{[SWS_CM_90402]}
TEST_F(E2EConfigSkeletonEvent_CT, TestE2EConfigSkeletonEvent)
{
    // Profile04
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_Profile4.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile04::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04);
            EXPECT_EQ(mConfig.dataId, 10);
            EXPECT_EQ(mConfig.minDataLength, 20);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 200); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile05
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_Profile5.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile05::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_05);
            EXPECT_EQ(mConfig.dataId, 20);
            EXPECT_EQ(mConfig.dataLength, 30); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile06
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_Profile6.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile06::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_06);
            EXPECT_EQ(mConfig.dataId, 30);
            EXPECT_EQ(mConfig.minDataLength, 40);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 400); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile07
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_Profile7.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile07::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_07);
            EXPECT_EQ(mConfig.dataId, 40);
            EXPECT_EQ(mConfig.minDataLength, 60);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 600); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // Profile11
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_Profile11.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile11::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 50);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::LOWER_12_BIT);
            EXPECT_EQ(mConfig.dataLength, 70); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.crcOffset, 8); // com::binding::SomeipHeaderGen::HEADER_SIZE
        }
    }

    // no Profile
    {
        EventPublisher* pImpl = dynamic_cast<EventPublisher*>(testConfigSkeleton->Event_NoProfile.pImpl.get());
        ASSERT_TRUE(pImpl);
        auto protector_ = dynamic_cast<::com::e2e::profile_disabled::Protector*>(pImpl->protector_.get());
        ASSERT_TRUE(protector_);
        EXPECT_EQ(protector_->getE2EHeaderLength(), 0);
    }
}
