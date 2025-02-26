//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "MockSupervisedEntity.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "supervised_entity_example.hpp"

class SupervisedEntityExampleUT : public ::testing::Test
{
public:
    SupervisedEntityExampleUT()
    {
        mockSupervisedEntityPtr = std::make_shared<ara::phm::MockSupervisedEntityImplWrapper>(
            ara::phm::supervised_entities::executable::rootswcomponent::prototype0Instance);
    }
    void SetUp()
    {
        // Only if s_mockSupervisedEntityPtr is set EXPECT_CALL are required
        // Otherwise MockSupervisedEntity will act as a stub
        ara::phm::s_mockSupervisedEntityPtr = mockSupervisedEntityPtr;
    }
    void TearDown()
    {
        ara::phm::s_mockSupervisedEntityPtr.reset();
    }
    ~SupervisedEntityExampleUT()
    {
    }

    std::shared_ptr<ara::phm::MockSupervisedEntityImplWrapper> mockSupervisedEntityPtr;
};

TEST_F(SupervisedEntityExampleUT, SupervisedEntity_ExpectCalls)
{
    // For details of the SupervisedEntityExample please refer to SupervisedEntity usage example
    example::SupervisedEntityExample example;
    EXPECT_CALL(*ara::phm::s_mockSupervisedEntityPtr.lock(), ReportCheckpoint(::testing::_)).Times(2);
    example.doTask();
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
