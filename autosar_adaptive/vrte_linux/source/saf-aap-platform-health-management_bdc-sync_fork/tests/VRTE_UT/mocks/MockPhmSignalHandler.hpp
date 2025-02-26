//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKPHMSIGNALHANDLER_HPP_INCLUDED
#define MOCKPHMSIGNALHANDLER_HPP_INCLUDED

#include "bosch/vrte/saf/daemon/PhmSignalHandler.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

class MockPhmSignalHandler
{
public:
    MOCK_METHOD(void, sigHandler, (int), (noexcept(true)));
    MOCK_METHOD((bool), registerHandler, (), (noexcept(true)));
    MOCK_METHOD((bool), ignoreTerminationSignals, (), (noexcept(true)));
};

static MockPhmSignalHandler* s_mockPhmSignalHandler_p = new MockPhmSignalHandler();

std::atomic<bool> PhmSignalHandler::receivedTerminationSignal{false};

void PhmSignalHandler::sigHandler(int f_signo) noexcept(true)
{
    s_mockPhmSignalHandler_p->sigHandler(f_signo);
}

bool PhmSignalHandler::ignoreTerminationSignals(void) noexcept(true)
{
    return s_mockPhmSignalHandler_p->ignoreTerminationSignals();
}

bool PhmSignalHandler::registerHandler(void) noexcept(true)
{
    return s_mockPhmSignalHandler_p->registerHandler();
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
