// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      process_X.cpp
/// @brief     process_X is an AUTOSAR reporting process, which is started and
///            stopped by the ExecutionManager.
/// @copyright DENSO Corporation 2023
/// @author    PiNTeam
//=============================================================================


#include "ara/exec/execution_client.h"
#include "app.hpp"
#include "logging.hpp"

#include <cstdlib>  // EXIT_FAILURE

int main(int argc, char* argv[])
{
    // argv[0] --> AppName
    // argv[1] --> aralogContext
    CApp app(argv[0], argv[1]);

    // initialize ara::core
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    // report kRunning to EXM
    if (!ara::exec::ExecutionClient().ReportExecutionState(ara::exec::ExecutionState::kRunning))
    {
        LOG_ERROR() << "process_Def1" << ": ExecutionState::kRunning FAILED";
        return EXIT_FAILURE;
    }

    (void)argc;

    app.waitForSigterm();

    return app.deinit();
}
