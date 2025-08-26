//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKWATCHDOGIF_HPP_INCLUDED
#define MOCKWATCHDOGIF_HPP_INCLUDED

#include "MockISafetyLogger.hpp"
#include "bosch/vrte/saf/watchdog/IWatchdogIf.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

class MockWatchdogIf : public IWatchdogIf
{
public:
    MOCK_METHOD((bool), init, (std::int64_t, const IDeviceConfigFactory&), (noexcept, override));
    MOCK_METHOD((bool), enable, (), (noexcept, override));
    MOCK_METHOD((void), disable, (), (noexcept, override));
    MOCK_METHOD((void), serviceWatchdog, (), (noexcept, override));
    MOCK_METHOD((void), fireWatchdogReaction, (), (noexcept, override));
};

MockWatchdogIf* s_mockWatchdogIf_p = new MockWatchdogIf();

WatchdogImpl::WatchdogImpl() noexcept :
    logger{logging::ISafetyLogger::getInstance(logging::ELoggerName::softwareWatchdog)}

{
}

bool WatchdogImpl::init(std::int64_t f_cycleTime, const IDeviceConfigFactory& f_configFactory) noexcept
{
    return s_mockWatchdogIf_p->init(f_cycleTime, f_configFactory);
}

bool WatchdogImpl::enable() noexcept
{
    return s_mockWatchdogIf_p->enable();
}
void WatchdogImpl::disable() noexcept
{
    s_mockWatchdogIf_p->disable();
}
void WatchdogImpl::serviceWatchdog() noexcept
{
    s_mockWatchdogIf_p->serviceWatchdog();
}
void WatchdogImpl::fireWatchdogReaction() noexcept
{
    s_mockWatchdogIf_p->fireWatchdogReaction();
}

void WatchdogImpl::waitForever() const noexcept
{
}

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
