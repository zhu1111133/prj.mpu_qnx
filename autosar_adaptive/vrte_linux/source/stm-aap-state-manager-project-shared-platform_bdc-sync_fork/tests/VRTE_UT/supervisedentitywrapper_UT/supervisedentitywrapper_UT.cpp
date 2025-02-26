//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/supervisedentitywrapper_UT/supervisedentitywrapper_UT.cpp
/// @brief     Unit test of CSupervisedEntityWrapper class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CSupervisedEntityWrapper class.</ts_dd>

#include "phm/phmsupervision/supervisedentiywrapper.hpp"

#include "ara/core/result.h"
#include "bosch/vrte/stm/types.hpp"
#include "mock_base.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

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
}  // namespace phm
}  // namespace ara

using ::testing::_;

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
    CSupervisedEntityWrapper_UT(ara::core::InstanceSpecifier       f_instanceSpecifier,
                                std::map<uint64_t, _TCheckpoint>&& f_eventToCheckpointMap)
        : CSupervisedEntityWrapper<_TCheckpoint>(f_instanceSpecifier, std::move(f_eventToCheckpointMap))
    {
    }

    /// @brief: getter function of m_supervisedEntity attribute
    std::shared_ptr<ara::phm::SupervisedEntity<_TCheckpoint>>& getSupervisesEntityPtr()
    {
        return m_supervisedEntity;
    }
};

class supervisedentitywrapper_UT : public ::testing::Test
{
public:
    static void SetUpTestCase()
    {
        ara::phm::supervisedEntityMockPtr = new ara::phm::SupervisedEntityMock<ara::phm::Checkpoint>();
    }

    static void TearDownTestCase()
    {
        delete ara::phm::supervisedEntityMockPtr;
        DELETE_ALL_MOCKS;
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }
};

/// <dt>Description</dt><dd>Report checkpoint successfully</dd>
/// <dt>Expected result</dt><dd>Checkpoint is successfully reported </dd>
TEST_F(supervisedentitywrapper_UT, checkpointReported_successfully)
{
    uint64_t checkpointEvent0 = 0xFFFFFFFFFFFFFFF0;

    std::map<uint64_t, ara::phm::test_supervised_entity::Checkpoints> m_configTS0{
        {checkpointEvent0, ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0}};

    auto testSupervisedEntity0 =
        std::make_shared<CSupervisedEntityWrapper_UT<ara::phm::test_supervised_entity::Checkpoints>>(
            ara::core::InstanceSpecifier("test_se1"), std::move(m_configTS0));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0))
        .Times(1);
    testSupervisedEntity0->reportCheckpoint(checkpointEvent0);
}

/// <dt>Description</dt><dd>internal event not configured for reporting checkpoint</dd>
/// <dt>Expected result</dt><dd>No checkpoint reported </dd>
TEST_F(supervisedentitywrapper_UT, checkpointReported_failed)
{
    uint64_t checkpointEvent0 = 0xFFFFFFFFFFFFFFF0;

    // no config loaded
    std::map<uint64_t, ara::phm::test_supervised_entity::Checkpoints> m_configTS0{};

    auto testSupervisedEntity0 =
        std::make_shared<CSupervisedEntityWrapper_UT<ara::phm::test_supervised_entity::Checkpoints>>(
            ara::core::InstanceSpecifier("test_se1"), std::move(m_configTS0));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr, ReportCheckpoint(_)).Times(0);
    testSupervisedEntity0->reportCheckpoint(checkpointEvent0);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
