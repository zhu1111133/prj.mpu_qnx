//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSUPERVISEDENTITYIFDAEMON_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIFDAEMON_HPP_INCLUDED

#include "MockSupervisedEntityIf.hpp"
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
    MockSupervisedEntityIfDaemon(SupervisedEntityHeader* const f_dataExchangeStartLocation_p) :
        SupervisedEntityIfDaemon(f_dataExchangeStartLocation_p, "InterfaceName")
    {
    }

    MOCK_CONST_METHOD0(getInterfaceName, const ara::core::String&(void));
    MOCK_METHOD1(setCheckpointBufferSize, void(const uint16_t f_bufferSize));
    MOCK_METHOD1(attachCheckpoint, void(CheckpointObserver& f_checkpoint_r));
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState& f_observable_r), (noexcept (true)));	
    MOCK_METHOD1(checkForNewData, void(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp));
    MOCK_CONST_METHOD1(getCheckpointTimestamp, bosch::vrte::saf::timers::NanoSecondType(const uint16_t f_bufferIndex));
    MOCK_CONST_METHOD1(getCheckpointId, uint32_t(const uint16_t f_bufferIndex));
};

static ifappl::SupervisedEntityHeader s_mockSupervisedEntityIfDaemonData;
static MockSupervisedEntityIfDaemon* s_mockSupervisedEntityIfDaemon_p =
    new MockSupervisedEntityIfDaemon(&s_mockSupervisedEntityIfDaemonData);

SupervisedEntityIfDaemon::SupervisedEntityIfDaemon(SupervisedEntityHeader* const f_dataExchangeStartLocation_p,
                                                   const char* f_interfaceName_p) :
    SupervisedEntityIf(f_dataExchangeStartLocation_p),
    k_interfaceName(f_interfaceName_p),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

const ara::core::String& SupervisedEntityIfDaemon::getInterfaceName(void) const
{
    return s_mockSupervisedEntityIfDaemon_p->getInterfaceName();
}

void SupervisedEntityIfDaemon::setCheckpointBufferSize(const uint16_t f_bufferSize)
{
    s_mockSupervisedEntityIfDaemon_p->setCheckpointBufferSize(f_bufferSize);
}

void SupervisedEntityIfDaemon::attachCheckpoint(CheckpointObserver& f_checkpoint_r)
{
    s_mockSupervisedEntityIfDaemon_p->attachCheckpoint(f_checkpoint_r);
}

void SupervisedEntityIfDaemon::updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
{
    s_mockSupervisedEntityIfDaemon_p->updateData(f_observable_r);
}

void SupervisedEntityIfDaemon::checkForNewData(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp)
{
    s_mockSupervisedEntityIfDaemon_p->checkForNewData(f_syncTimestamp);
}

bosch::vrte::saf::timers::NanoSecondType SupervisedEntityIfDaemon::getCheckpointTimestamp(
    const uint16_t f_bufferIndex) const
{
    return s_mockSupervisedEntityIfDaemon_p->getCheckpointTimestamp(f_bufferIndex);
}

uint32_t SupervisedEntityIfDaemon::getCheckpointId(const uint16_t f_bufferIndex) const
{
    return s_mockSupervisedEntityIfDaemon_p->getCheckpointId(f_bufferIndex);
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
