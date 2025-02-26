//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/apps/shutdown_handler_linux_docker/shutdown_handler.cpp
/// @brief     Main process of shutdown for a docker container
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/initialization.h"
#include "ara/log/logger.h"

#include <chrono>
#include <cstdlib>  // std::system
#include <cstring>  // std::strcmp
#include <iostream>
#include <thread>

// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
int main(int argc, char** argv)
{
    int retVal = EXIT_SUCCESS;

    ara::core::Result<void> rt = ara::core::Initialize();

    if (rt.HasValue())
    {
        ara::log::Logger& logger =
            ara::log::CreateLogger(ara::core::String("ALL"), ara::core::String("State Management - Shutdown Handler"));

        if (argc > 1 && 0 == std::strcmp(argv[1], "-s"))
        {
            logger.LogInfo() << "System will shut down in 5 seconds";
            std::this_thread::sleep_for(std::chrono::seconds(5));

            retVal = std::system("echo terminate >> /.terminate.txt");

            if (EXIT_SUCCESS == retVal)
            {
                logger.LogInfo() << "Shut docker container down successfully";
            }
            else
            {
                logger.LogError() << "Shut docker container down unsuccessfully";
            }
        }
        else
        {
            logger.LogInfo() << "System will restart in 5 seconds";
            std::this_thread::sleep_for(std::chrono::seconds(5));

            retVal = std::system("echo terminate >> /.restart.txt");

            if (EXIT_SUCCESS == retVal)
            {
                logger.LogInfo() << "Restart docker container successfully";
            }
            else
            {
                logger.LogError() << "Restart docker container unsuccessfully";
            }
        }

        rt = ara::core::Deinitialize();

        if (false == rt.HasValue())
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "De-initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

            retVal = EXIT_FAILURE;
        }
    }
    else
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "Initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

        retVal = EXIT_FAILURE;
    }

    return retVal;
}
