// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "AraHouseKeeping.h"

#include <signal.h>

#include <iostream>

#include "ara/core/initialization.h"

namespace ara {
namespace tsync {

void AraHouseKeeping::InitCore(void) /* noexcept */
{
    ara::core::Result<void> rt = ara::core::Initialize();

    if (!rt.HasValue()) {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "tsyncd: init error: AraHouseKeeping::InitCore - " << ec.Message() << "[" << ec.SupportData()
                  << "]\n";
        std::exit(EXIT_FAILURE);
    }
    std::cout << "tsyncd: AraHouseKeeping::InitCore - ara core successfully initialized.\n";
}

void AraHouseKeeping::NotifyExecutionManager(ara::exec::ExecutionState executionState) /* noexcept */
{
    ara::exec::ExecutionClient client;
    auto rv = client.ReportExecutionState(executionState);
    if (!rv.HasValue()) {
        // TODO: log stuff
        std::cerr << "tsyncd: DaemonImpl::NotifyExecutionManager - failed to report execution state\n";
    } else {
        // TODO: log stuff
        std::cout << "tsyncd: DaemonImpl::NotifyExecutionManager - execution state successfully reported\n";
    }
}

void AraHouseKeeping::DeinitCore(void) /* noexcept */
{
    ara::core::Result<void> rt = ara::core::Deinitialize();
    if (!rt.HasValue()) {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "tsyncd: AraHouseKeeping::DeinitCore - error: " << ec.Message() << "[" << ec.SupportData()
                  << "]\n";
    }
}

}  // namespace tsync
}  // namespace ara
