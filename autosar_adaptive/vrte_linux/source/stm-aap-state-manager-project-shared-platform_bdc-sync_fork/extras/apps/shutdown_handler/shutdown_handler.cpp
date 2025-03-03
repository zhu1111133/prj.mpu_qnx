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
/// @file      extras/apps/shutdown_handler/shutdown_handler.cpp
/// @brief     Main process of shutdown QNX OS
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

            if (0 == std::strcmp(argv[2], "-qnx"))
            {
                // QNX OS
                retVal = std::system("/sbin/shutdown -S system -b");
                if (EXIT_SUCCESS == retVal)
                {
                    logger.LogInfo() << "Shutdown QNX OS successfully";
                }
                else
                {
                    logger.LogError() << "Shutdown QNX OS unsuccessfully";
                }
            }
            else
            {
                // Linux OS
                retVal = std::system("/sbin/shutdown -P now");
                if (EXIT_SUCCESS == retVal)
                {
                    logger.LogInfo() << "Shutdown Linux OS successfully";
                }
                else
                {
                    logger.LogError() << "Shutdown Linux OS unsuccessfully";
                }
            }
        }
        else if (argc > 1 && 0 == std::strcmp(argv[1], "-r"))
        {
            logger.LogInfo() << "System will restart in 5 seconds";
            std::this_thread::sleep_for(std::chrono::seconds(5));

            if (0 == std::strcmp(argv[2], "-qnx"))
            {
                // QNX OS
                retVal = std::system("/sbin/shutdown -S reboot");
                if (EXIT_SUCCESS == retVal)
                {
                    logger.LogInfo() << "Restart QNX OS successfully";
                }
                else
                {
                    logger.LogError() << "Restart QNX OS unsuccessfully";
                }
            }
            else
            {
                // Linux OS
                retVal = std::system("/sbin/shutdown -r now");
                if (EXIT_SUCCESS == retVal)
                {
                    logger.LogInfo() << "Restart Linux OS successfully";
                }
                else
                {
                    logger.LogError() << "Restart Linux OS unsuccessfully";
                }
            }
        }
        else
        {
            logger.LogInfo() << "Argument does not support";
            logger.LogInfo() << "Shutdown or restart OS unsuccessfully";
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
