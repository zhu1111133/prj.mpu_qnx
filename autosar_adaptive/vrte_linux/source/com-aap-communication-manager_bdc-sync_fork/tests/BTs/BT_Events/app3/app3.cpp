//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================
#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/BT_Events_app3" // unique identifier

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    // register sigHandler for SIGINT and SIGTERM
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }

    TestControllerSkeletonImpl testControllerSkeletonImpl(testControllerInstance);
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
