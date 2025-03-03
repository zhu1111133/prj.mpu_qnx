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
/// @file      E2EConfig_Skeleton_Event_CT.cpp
/// @brief     This component test case is to check the E2E Skeleton config for events.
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

/// @brief E2E Skeleton Event Component Test
///
/// @page CT_E2EConfigSkeletonEvent
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonEvent_CT
///     :id: TS_CT_E2EConfigSkeletonEvent
///     :status: accepted
///     :tests: SWS_CM_EXT_90402_1,
///             PRS_E2E_EXT_00319_00002,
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
///         Testing that E2E events use the same configuration as in arxmls
///
///     .. doxygenpage:: CT_E2EConfigSkeletonEvent_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class E2EConfigSkeletonEvent_CT : public ::testing::Test
{
public:
    using EventPublisher = com::binding_pipc::EventPublisherSerialized<1U, uint8_t>;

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
/// @page CT_E2EConfigSkeletonEvent_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     E2EProfileConfiguration and End2EndEventProtectionProps for Protector of Event.                       The profiles have the same values as they were configured.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Get a event.
///     2. Get the protector of the event.
///     3. Check the E2E profile configuration of the protector.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_90402_1]}
//@ID{[PRS_E2E_EXT_00319_00002]}
namespace skeletonevent
{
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
            auto mConfig = protector_->mConfig;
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
            auto mConfig = protector_->mConfig;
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
            auto mConfig = protector_->mConfig;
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
            auto mConfig = protector_->mConfig;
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
            auto mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 50);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::Lower12Bit);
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
} // namespace skeletonevent
