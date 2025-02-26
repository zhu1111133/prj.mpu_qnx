//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      shutdown_app.cpp
/// @brief     Declaration/Definition of shutdown_app
/// @author    Bastian Baetz
//=============================================================================

#include <libgen.h>
#include "test_support.hpp"
#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

int main(int largc, char* largv[])
{
    static_cast<void>(largc);
    using namespace ara::exec;

    TEST_START(basename(largv[0]));

    TEST_REPORT_STATE_OK(kRunning);

     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");
}

