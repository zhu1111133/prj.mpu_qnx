//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/phmreporter_UT/phmreporter_UT.cpp
/// @brief     Unit test of CPhmReporter class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CPhmReporter class.</ts_dd>

#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "phm/phmsupervision/phmreporter.hpp"

#include "ara/core/result.h"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

namespace ara
{
namespace phm
{

SupervisedEntityMock<ara::phm::Checkpoint>* supervisedEntityMockPtr;

/// @brief: Checkpoints defined for a test supervised entity "test_supervised_entity"
namespace test_supervised_entity
{
enum Checkpoints : Checkpoint
{
    enCheckpoint0,
    enCheckpoint1
};
}

/// @brief: Checkpoints defined for a test supervised entity "test_supervised_entity_2"
namespace test_supervised_entity_2
{
enum Checkpoints : Checkpoint
{
    enCheckpoint0 = 2,
    enCheckpoint1
};
}
}  // namespace phm
}  // namespace ara
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Extend CSupervisedEntityWrapper class to access the m_supervisedEntity attribute
template <typename _TCheckpoint> class CSupervisedEntityWrapper_UT : public CSupervisedEntityWrapper<_TCheckpoint>
{
    using CSupervisedEntityWrapper<_TCheckpoint>::m_supervisedEntity;

public:
    /// @brief: Constructor
    CSupervisedEntityWrapper_UT(ara::core::InstanceSpecifier  f_instanceSpecifier,
                                Map<uint64_t, _TCheckpoint>&& f_eventToCheckpointMap)
        : CSupervisedEntityWrapper<_TCheckpoint>(f_instanceSpecifier, std::move(f_eventToCheckpointMap))
    {
    }

    /// @brief: getter function of m_supervisedEntity attribute
    std::shared_ptr<ara::phm::SupervisedEntity<_TCheckpoint>>& getSupervisesEntityPtr()
    {
        return m_supervisedEntity;
    }
};

class phmreporter_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(1);
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
    }
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
        ara::phm::supervisedEntityMockPtr = new ara::phm::SupervisedEntityMock<ara::phm::Checkpoint>();
    }

    static void TearDownTestCase()
    {
        delete ara::phm::supervisedEntityMockPtr;
        StateManagementTest::TearDownTestCase();
    }
};

/// <dt>Description</dt><dd>Report checkpoint successfully</dd>
/// <dt>Expected result</dt><dd>Checkpoint is reported successfully</dd>
TEST_F(phmreporter_UT, checkpointReported_successfully)
{
    eh::CIEventHandlerMockDelegate m_eh;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    CPhmReporter phmReporter(m_eh);

    uint64_t checkpointEvent0 = 0xFFFFFFFFFFFFFFF0;
    uint64_t checkpointEvent1 = 0xFFFFFFFFFFFFFFF1;
    uint64_t checkpointEvent2 = 0xFFFFFFFFFFFFFFF2;
    uint64_t checkpointEvent3 = 0xFFFFFFFFFFFFFFF3;

    Map<uint64_t, ara::phm::test_supervised_entity::Checkpoints> m_configTS0{
        {checkpointEvent0, ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0},
        {checkpointEvent1, ara::phm::test_supervised_entity::Checkpoints::enCheckpoint1}};

    auto testSupervisedEntity0 =
        std::make_shared<CSupervisedEntityWrapper_UT<ara::phm::test_supervised_entity::Checkpoints>>(
            ara::core::InstanceSpecifier("test_se1"), std::move(m_configTS0));

    Map<uint64_t, ara::phm::test_supervised_entity_2::Checkpoints> m_configTS1{
        {checkpointEvent2, ara::phm::test_supervised_entity_2::Checkpoints::enCheckpoint0},
        {checkpointEvent3, ara::phm::test_supervised_entity_2::Checkpoints::enCheckpoint1}};

    auto testSupervisedEntity1 =
        std::make_shared<CSupervisedEntityWrapper_UT<ara::phm::test_supervised_entity_2::Checkpoints>>(
            ara::core::InstanceSpecifier("test_se2"), std::move(m_configTS1));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0))
        .Times(1);
    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity::Checkpoints::enCheckpoint1))
        .Times(1);

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity_2::Checkpoints::enCheckpoint0))
        .Times(1);
    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity_2::Checkpoints::enCheckpoint1))
        .Times(1);

    phmReporter.addConfigElements(testSupervisedEntity0->getKeysFromConfigMap(), testSupervisedEntity0);
    phmReporter.addConfigElements(testSupervisedEntity1->getKeysFromConfigMap(), testSupervisedEntity1);

    phmReporter.handleEvent(checkpointEvent0, "");
    phmReporter.handleEvent(checkpointEvent1, "");
    phmReporter.handleEvent(checkpointEvent2, "");
    phmReporter.handleEvent(checkpointEvent3, "");
    phmReporter.handleEvent(0xFFFFFFFFFFFFFFF, "");
}

/// <dt>Description</dt><dd>EH Registration failed</dd>
/// <dt>Expected result</dt><dd>Error returned by EH on registration</dd>
TEST_F(phmreporter_UT, EhRegistration_failed)
{
    eh::CIEventHandlerMockDelegate m_eh;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    CPhmReporter phmReporter(m_eh);
}

/// <dt>Description</dt><dd>Accept event from EH</dd>
/// <dt>Expected result</dt><dd>Event accepted</dd>
TEST_F(phmreporter_UT, acceptEventFromEh)
{
    eh::CIEventHandlerMockDelegate m_eh;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    EXPECT_CALL(*g_mockCEventLoop, push(0xFFFFFFFFFFFFFFF, _)).Times(1);
    CPhmReporter phmReporter(m_eh);
    phmReporter.acceptEventFromEh(0xFFFFFFFFFFFFFFF, "");
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
