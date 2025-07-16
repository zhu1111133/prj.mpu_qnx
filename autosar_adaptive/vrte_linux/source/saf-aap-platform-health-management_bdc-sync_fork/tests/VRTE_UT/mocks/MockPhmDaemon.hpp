//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKPHMDAEMON_HPP_INCLUDED
#define MOCKPHMDAEMON_HPP_INCLUDED

#include "MockPhmLoggerToCout.hpp"
#include "MockWatchdogIf.hpp"
#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"
#include "bosch/vrte/saf/timers/OsClockInterface.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

timers::OsClockInterface* s_stubOsClockInterface_p = new timers::OsClockInterface();

class MockPhmDaemon : public PhmDaemon
{
    std::unique_ptr<watchdog::IWatchdogIf> watchdogStub{std::make_unique<watchdog::MockWatchdogIf>()};

public:
    MockPhmDaemon() :
        PhmDaemon(*s_stubOsClockInterface_p,
                  bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                  std::move(watchdogStub))
    {
    }

    virtual ~MockPhmDaemon() = default;

    MOCK_METHOD(void, performCyclicTriggers, (), ());
    MOCK_METHOD((bool), construct, (factory::MachineConfigFactory::SupervisionBufferConfig), (noexcept(false)));
};

MockPhmDaemon* s_mockPhmDaemon_p = new MockPhmDaemon;

PhmDaemon::PhmDaemon(bosch::vrte::saf::timers::OsClockInterface& f_osClock, logging::PhmLogger& f_logger_r,
                     std::unique_ptr<watchdog::IWatchdogIf> f_watchdog) :
    osClock{f_osClock}, cycleTimer{&osClock}, logger_r{f_logger_r}, watchdog(std::move(f_watchdog))
{
}

void PhmDaemon::performCyclicTriggers(void)
{
    s_mockPhmDaemon_p->performCyclicTriggers();
}

bool PhmDaemon::construct(factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig) noexcept(false)
{
    return s_mockPhmDaemon_p->construct(f_bufferConfig);
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
