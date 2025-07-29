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
/// @file      tests/VRTE_UT/supervisedentitywrapper_UT/supervisedentitywrapper_UT.cpp
/// @brief     Unit test of CSupervisedEntityWrapper class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CSupervisedEntityWrapper class.</ts_dd>

#include "phm/phmsupervision/supervisedentiywrapper.hpp"

#include "ara/core/result.h"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/types.hpp"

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

/// @defgroup Supervisedentitywrapper_Test Supervisedentitywrapper unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: supervisedentitywrapper_UT
///     :id: TS_UNIT_supervisedentitywrapper_UT
///     :tags: test_boundary 
///
///     Tests reportCheckpoint function of supervised entity under NOK and OK scenario.
///
///     .. doxygengroup:: Supervisedentitywrapper_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class supervisedentitywrapper_UT : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        ara::phm::supervisedEntityMockPtr = new ara::phm::SupervisedEntityMock<ara::phm::Checkpoint>();
        StateManagementTest::SetUpTestCase();
    }

    static void TearDownTestCase()
    {
        delete ara::phm::supervisedEntityMockPtr;
        StateManagementTest::TearDownTestCase();
    }
};

/// @addtogroup Supervisedentitywrapper_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: checkpointReported_successfully**
/// 
/// Description: 
///       Report checkpoint successfully
/// Expected Result:
///       Checkpoint is successfully reported 
///
/// @endverbatim
TEST_F(supervisedentitywrapper_UT, checkpointReported_successfully)
{
    uint64_t checkpointEvent0 = 0xFFFFFFFFFFFFFFF0;

    Map<uint64_t, ara::phm::test_supervised_entity::Checkpoints> m_configTS0{
        {checkpointEvent0, ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0}};

    auto testSupervisedEntity0 =
        std::make_shared<CSupervisedEntityWrapper_UT<ara::phm::test_supervised_entity::Checkpoints>>(
            ara::core::InstanceSpecifier("test_se1"), std::move(m_configTS0));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(ara::phm::test_supervised_entity::Checkpoints::enCheckpoint0))
        .Times(1);
    testSupervisedEntity0->reportCheckpoint(checkpointEvent0);
}

/// @addtogroup Supervisedentitywrapper_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: checkpointReported_failed**
/// 
/// Description: 
///       internal event not configured for reporting checkpoint
/// Expected Result:
///       No checkpoint reported 
///
/// @endverbatim
TEST_F(supervisedentitywrapper_UT, checkpointReported_failed)
{
    uint64_t checkpointEvent0 = 0xFFFFFFFFFFFFFFF0;

    // no config loaded
    Map<uint64_t, ara::phm::test_supervised_entity::Checkpoints> m_configTS0{};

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
