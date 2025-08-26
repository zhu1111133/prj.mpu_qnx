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
#include "com/testing/ct/e2e/testconfiginterface_skeleton.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

com::s2s::S2SE2EProtectorConfig* getS2S2EProtectorConfig(uint32_t startPosition,
                                                         std::vector<com::s2s::S2SE2EProtectorConfig>& protectors)
{
    for (auto& protector : protectors)
    {
        if (protector.startPosition == startPosition)
        {
            return &protector;
        }
    }
    return nullptr;
}

///
/// @defgroup CT_E2EConfigSkeletonEventS2S_tests E2EConfig Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonEventS2S_CT
///     :id: TS_CT_E2EConfigSkeletonEventS2S
///     :status: verified
///     :tests:
///
///         **Test Design**
///            Testing that S2S E2E use the same configuration as in arxmls
///
///         .. doxygengroup:: CT_E2EConfigSkeletonEventS2S_Test_Cases
///             :project: VRTE
/// @endverbatim
class E2EConfigSkeletonEventS2S_CT : public ::testing::Test
{
public:
    using S2SEventImpl = com::binding_pipc::S2SEventPublisher<1U, StructS2S>;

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

        pImpl = dynamic_cast<S2SEventImpl*>(testConfigSkeleton->eventS2S.pImpl.get());
        ASSERT_TRUE(pImpl);
    };

    const ara::com::InstanceIdentifier testConfig_Instance{"1"};
    ara::com::UniquePtr<skeleton::TestConfigInterfaceSkeleton> testConfigSkeleton;
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    pipc::transport::MsgDispatcher dispatcher;
    S2SEventImpl* pImpl;
};

/// @addtogroup CT_E2EConfigSkeletonEventS2S_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: EndToEndTransformationISignalProps and EndToEndTransformationDescription for Protector of S2S Event**
///
/// **Test Steps**
///     1. Get a protector of s2s event.
///     2. Check the E2E profile configuration of the protector.
///
/// **Expected Result:**
///     The profiles have the same values as they were configured.
/// @endverbatim
TEST_F(E2EConfigSkeletonEventS2S_CT, TestE2EConfigSkeletonEventS2S)
{
    ASSERT_EQ(pImpl->e2eProtectorsCfg_.size(), 5);

    // SignalGroup1 Profile04
    {
        auto ps2sE2EProtectorConfig = getS2S2EProtectorConfig(0, pImpl->e2eProtectorsCfg_);
        ASSERT_TRUE(ps2sE2EProtectorConfig);

        auto protector_ = dynamic_cast<::com::e2e::profile04::Protector*>(ps2sE2EProtectorConfig->protector.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_04);
            EXPECT_EQ(mConfig.dataId, 101);
            EXPECT_EQ(mConfig.minDataLength, 12); // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 1);
            EXPECT_EQ(mConfig.offset, 0);
        }
    }

    // SignalGroup2 Profile05
    {
        auto ps2sE2EProtectorConfig = getS2S2EProtectorConfig(14, pImpl->e2eProtectorsCfg_);
        ASSERT_TRUE(ps2sE2EProtectorConfig);

        auto protector_ = dynamic_cast<::com::e2e::profile05::Protector*>(ps2sE2EProtectorConfig->protector.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_05);
            EXPECT_EQ(mConfig.dataId, 102);
            EXPECT_EQ(mConfig.dataLength, 7); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 2);
            EXPECT_EQ(mConfig.offset, 0);
        }
    }

    // SignalGroup3 Profile06
    {
        auto ps2sE2EProtectorConfig = getS2S2EProtectorConfig(23, pImpl->e2eProtectorsCfg_);
        ASSERT_TRUE(ps2sE2EProtectorConfig);

        auto protector_ = dynamic_cast<::com::e2e::profile06::Protector*>(ps2sE2EProtectorConfig->protector.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_06);
            EXPECT_EQ(mConfig.dataId, 103);
            EXPECT_EQ(mConfig.minDataLength, 5);  // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 3);
            EXPECT_EQ(mConfig.offset, 0);
        }
    }

    // SignalGroup4 Profile07
    {
        auto ps2sE2EProtectorConfig = getS2S2EProtectorConfig(31, pImpl->e2eProtectorsCfg_);
        ASSERT_TRUE(ps2sE2EProtectorConfig);

        auto protector_ = dynamic_cast<::com::e2e::profile07::Protector*>(ps2sE2EProtectorConfig->protector.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_07);
            EXPECT_EQ(mConfig.dataId, 104);
            EXPECT_EQ(mConfig.minDataLength, 28); // in byte
            EXPECT_EQ(mConfig.maxDataLength, 32); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 4);
            EXPECT_EQ(mConfig.offset, 0);
        }
    }

    // SignalGroup5 Profile11
    {
        auto ps2sE2EProtectorConfig = getS2S2EProtectorConfig(59, pImpl->e2eProtectorsCfg_);
        ASSERT_TRUE(ps2sE2EProtectorConfig);

        auto protector_ = dynamic_cast<::com::e2e::profile11::Protector*>(ps2sE2EProtectorConfig->protector.get());
        ASSERT_TRUE(protector_);

        // E2E profile configuration
        {
            auto& mConfig = protector_->mConfig;
            EXPECT_EQ(mConfig.type, com::e2e::ProfileType::PROFILE_11);
            EXPECT_EQ(mConfig.dataId, 105);
            EXPECT_EQ(mConfig.dataIdMode, com::e2e::DataIdMode::LOWER_12_BIT);
            EXPECT_EQ(mConfig.dataLength, 3); // in byte
            EXPECT_EQ(mConfig.maxDeltaCounter, 3);
            EXPECT_EQ(mConfig.crcOffset, 0);
        }
    }
}
