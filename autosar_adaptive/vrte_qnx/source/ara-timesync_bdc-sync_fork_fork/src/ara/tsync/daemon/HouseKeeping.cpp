// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "HouseKeeping.h"

#include <iostream>

// set by signal handler, checked by worker
sig_atomic_t exitFlag = 0;
sig_atomic_t signalInProgress = 0;

void SignalHandler(int signal) {
    if ((signal == SIGINT) || (signal == SIGTERM)) {
        if (signalInProgress) {
            (void)raise(signal);
        }
        signalInProgress = 1;
        // This will end the run-loop in the worker instance
        exitFlag = 1;
    } else {
        // should never end up here
    }
}

namespace ara {
namespace tsync {

void HouseKeeping::InitSignals(void) /* noexcept */
{
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = SignalHandler;
    act.sa_flags = 0;

    if (sigaction(SIGINT, &act, nullptr)) {
        std::cerr << "tsyncd: AraHouseKeeping::InitSignals - Cannot register SIGINT\n";
    }
    if (sigaction(SIGTERM, &act, nullptr)) {
        std::cerr << "tsyncd: AraHouseKeeping::InitSignals - Cannot register SIGTERM\n";
    }
}

}  // namespace tsync
}  // namespace ara
