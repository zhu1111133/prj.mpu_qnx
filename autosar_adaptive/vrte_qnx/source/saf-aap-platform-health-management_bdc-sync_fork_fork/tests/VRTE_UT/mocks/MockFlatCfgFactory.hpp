//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCK_FLATCFGFACTORY_HPP_INCLUDED
#define MOCK_FLATCFGFACTORY_HPP_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "MockProcessDataBaseClient.hpp"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "flatcfg/flatcfg.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{
FlatCfgFactory::FlatCfgFactory(const factory::MachineConfigFactory::SupervisionBufferConfig& f_bufferConfig_r) :
    bufferConfig_r(f_bufferConfig_r), logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory))
{
}

class MockFlatCfgFactory : public FlatCfgFactory
{
public:
    MockFlatCfgFactory() : FlatCfgFactory(bufferConfig)
    {
    }
    virtual ~MockFlatCfgFactory() = default;

    MOCK_METHOD2(init, bool(flatcfg::FlatCfg& f_flatCfgPhm_r, const ara::core::String& f_nameSwCluster_r));

    MOCK_METHOD2(createProcessStates, bool(ara::core::Vector<ifexm::ProcessState>& f_processStates_r,
                                           ifexm::ProcessStateReader& f_processStateReader_r));

    MOCK_METHOD1(createSupervisedEntityIfIpcs, bool(ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r));

    MOCK_METHOD3(createSupervisedEntityIf, bool(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                                const ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r,
                                                ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

    MOCK_METHOD(bool, createSupervisionCheckpoints,
                (ara::core::Vector<ifappl::CheckpointObserver> & f_checkpoints_r,
                 ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                 ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

    MOCK_METHOD2(createRecoveryNotifications, bool(ara::core::Vector<recovery::Notification>& f_notification_r,
                                                   ara::core::Vector<supervision::Global>& f_global_r));

    MOCK_METHOD3(createDeadlineSupervisions, bool(ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                                  ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

    MOCK_METHOD3(createAliveSupervisions, bool(ara::core::Vector<supervision::Alive>& f_alive_r,
                                               ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                               ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

    MOCK_METHOD3(createLogicalSupervisions, bool(ara::core::Vector<supervision::Logical>& f_logical_r,
                                                 ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                 ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

    MOCK_METHOD4(createLocalSupervisions, bool(ara::core::Vector<supervision::Local>& f_local_r,
                                               ara::core::Vector<supervision::Alive>& f_alive_r,
                                               ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                               ara::core::Vector<supervision::Logical>& f_logical_r));

    MOCK_METHOD3(createGlobalSupervisions, bool(ara::core::Vector<supervision::Global>&,
                                                ara::core::Vector<supervision::Local>& f_localSupervisions_r,
                                                ara::core::Vector<ifexm::ProcessState>& f_processStates_r));

private:
    const factory::MachineConfigFactory::SupervisionBufferConfig bufferConfig;
};

static MockFlatCfgFactory* s_mockFlatCfgFactory_p = new MockFlatCfgFactory();

bool FlatCfgFactory::init(flatcfg::FlatCfg& f_flatCfgPhm_r, const ara::core::String& f_nameSwCluster_r)
{
    return s_mockFlatCfgFactory_p->init(f_flatCfgPhm_r, f_nameSwCluster_r);
}

bool FlatCfgFactory::createProcessStates(ara::core::Vector<ifexm::ProcessState>& f_processStates_r,
                                         ifexm::ProcessStateReader& f_processStateReader_r)
{
    return s_mockFlatCfgFactory_p->createProcessStates(f_processStates_r, f_processStateReader_r);
}

bool FlatCfgFactory::createSupervisedEntityIfIpcs(ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r)
{
    return s_mockFlatCfgFactory_p->createSupervisedEntityIfIpcs(f_interfaceIpcs_r);
}

bool FlatCfgFactory::createSupervisedEntityIf(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                              ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r,
                                              ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createSupervisedEntityIf(f_interfaces_r, f_interfaceIpcs_r, f_processStates_r);
}

bool FlatCfgFactory::createSupervisionCheckpoints(ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                  ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createSupervisionCheckpoints(f_checkpoints_r, f_interfaces_r, f_processStates_r);
}

bool FlatCfgFactory::createRecoveryNotifications(ara::core::Vector<recovery::Notification>& f_notification_r,
                                                 ara::core::Vector<supervision::Global>& f_global_r)
{
    return s_mockFlatCfgFactory_p->createRecoveryNotifications(f_notification_r, f_global_r);
}

bool FlatCfgFactory::createDeadlineSupervisions(ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                                ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createDeadlineSupervisions(f_deadline_r, f_checkpoints_r, f_processStates_r);
}

bool FlatCfgFactory::createAliveSupervisions(ara::core::Vector<supervision::Alive>& f_alive_r,
                                             ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                             ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createAliveSupervisions(f_alive_r, f_checkpoints_r, f_processStates_r);
}

bool FlatCfgFactory::createLogicalSupervisions(ara::core::Vector<supervision::Logical>& f_logical_r,
                                               ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                               ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createLogicalSupervisions(f_logical_r, f_checkpoints_r, f_processStates_r);
}

bool FlatCfgFactory::createLocalSupervisions(ara::core::Vector<supervision::Local>& f_local_r,
                                             ara::core::Vector<supervision::Alive>& f_alive_r,
                                             ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                             ara::core::Vector<supervision::Logical>& f_logical_r)
{
    return s_mockFlatCfgFactory_p->createLocalSupervisions(f_local_r, f_alive_r, f_deadline_r, f_logical_r);
}

bool FlatCfgFactory::createGlobalSupervisions(ara::core::Vector<supervision::Global>& f_returnGlobalSupervisions_r,
                                              ara::core::Vector<supervision::Local>& f_localSupervisions_r,
                                              ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    return s_mockFlatCfgFactory_p->createGlobalSupervisions(f_returnGlobalSupervisions_r, f_localSupervisions_r,
                                                            f_processStates_r);
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_FLATCFGFACTORY_HPP_INCLUDED
