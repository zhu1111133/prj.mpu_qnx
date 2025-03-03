//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "MockRecoveryAction.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "recovery_action_example.hpp"

class MockTest : public ::testing::Test
{
public:
    MockTest()
    {
        ara::core::StringView instancePath("ExampleProcess/RootSwCompPrototype/PortRecoveryHandler");
        instancePtr =
            std::make_unique<ara::core::InstanceSpecifier>(ara::core::InstanceSpecifier::Create(instancePath).Value());

        mockRecoveryActionPtr = std::make_shared<ara::phm::MockRecoveryAction>(*instancePtr);
    }
    void SetUp()
    {
        ara::phm::s_mockRecoveryActionPtr = mockRecoveryActionPtr;
    }
    void TearDown()
    {
        ara::phm::s_mockRecoveryActionPtr.reset();
    }
    ~MockTest()
    {
    }

    std::unique_ptr<ara::core::InstanceSpecifier> instancePtr;
    std::shared_ptr<ara::phm::MockRecoveryAction> mockRecoveryActionPtr;
};

TEST_F(MockTest, RecoveryActionExample_ExpectCalls)
{
    // For details of the RecoveryActionExample please refer to RecoveryAction usage example
    EXPECT_CALL(*ara::phm::s_mockRecoveryActionPtr.lock(), Offer()).Times(1);
    std::unique_ptr<example::RecoveryActionExample> recoveryActionPtr{
        std::make_unique<example::RecoveryActionExample>(*instancePtr)};

    // Demonstration for RecoveryHandler call is skipped as Mock for ara::exec::FunctionGroup class is not available

    ara::core::Result<ara::phm::GlobalSupervisionStatus> globalStatus(ara::phm::GlobalSupervisionStatus::kOK);
    EXPECT_CALL(*ara::phm::s_mockRecoveryActionPtr.lock(), GetGlobalSupervisionStatus())
        .WillOnce(::testing::Return(globalStatus));
    recoveryActionPtr->printGlobalSupervisionStatus();

    EXPECT_CALL(*ara::phm::s_mockRecoveryActionPtr.lock(), StopOffer()).Times(1);
    recoveryActionPtr.reset();
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
