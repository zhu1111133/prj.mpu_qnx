//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSUPERVISEDENTITYIFDAEMON_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIFDAEMON_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

class MockSupervisedEntityIfDaemon : public SupervisedEntityIfDaemon
{
public:
    MockSupervisedEntityIfDaemon() : SupervisedEntityIfDaemon(ipcServer, "InterfaceName")
    {
    }

    MOCK_METHOD(const ara::core::String&, getInterfaceName, (), (const, noexcept(true)));
    MOCK_METHOD(void, attachCheckpoint, (CheckpointObserver&), (noexcept(false)));
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState&), (noexcept(true)));
    MOCK_METHOD(void, checkForNewData, (const bosch::vrte::saf::timers::NanoSecondType), (noexcept(true)));

private:
    // Only used to satisfy constructor, no further usage of this object
    CheckpointIpcServer ipcServer{};
};

static MockSupervisedEntityIfDaemon* s_mockSupervisedEntityIfDaemon_p = new MockSupervisedEntityIfDaemon();

SupervisedEntityIfDaemon::SupervisedEntityIfDaemon(CheckpointIpcServer& f_ipcServer_r, const char* f_interfaceName_p) :
    k_interfaceName(f_interfaceName_p),
    ipcserver_r(f_ipcServer_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

const ara::core::String& SupervisedEntityIfDaemon::getInterfaceName(void) const noexcept(true)
{
    return s_mockSupervisedEntityIfDaemon_p->getInterfaceName();
}

void SupervisedEntityIfDaemon::attachCheckpoint(CheckpointObserver& f_checkpoint_r) noexcept(false)
{
    s_mockSupervisedEntityIfDaemon_p->attachCheckpoint(f_checkpoint_r);
}

void SupervisedEntityIfDaemon::updateData(const ifexm::ProcessState& f_observable_r) noexcept(true)
{
    s_mockSupervisedEntityIfDaemon_p->updateData(f_observable_r);
}

void SupervisedEntityIfDaemon::checkForNewData(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp) noexcept(
    true)
{
    s_mockSupervisedEntityIfDaemon_p->checkForNewData(f_syncTimestamp);
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
