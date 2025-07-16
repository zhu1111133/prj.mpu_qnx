//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/apps/shutdown_handler/shutdown_handler.cpp
/// @brief     Main process of shutdown QNX OS
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/initialization.h"
#include "ara/log/logger.h"

#include <chrono>
#include <cstdlib>  // std::system
#include <cstring>  // std::strcmp
#include <exception>
#include <iostream>
#include <thread>

// RULECHECKER_comment(5,1,check_definition_duplicate,"false positive - see PWI #29943",false)
// #58889: adding try-catch doesn't make sense without exception handling design
// coverity[autosar_cpp14_a15_3_3_violation]
// coverity[autosar_cpp14_a15_5_2_violation]
// coverity[autosar_cpp14_a15_5_3_violation]
int main(int argc, char* argv[])
{
    int retVal{EXIT_SUCCESS};

    ara::core::Result<void> rt{ara::core::Initialize()};

    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec{rt.Error()};
        std::cerr << "Initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    ara::log::Logger& logger{ara::log::CreateLogger(ara::core::StringView("ALL"),
                                                    ara::core::StringView("State Management - Shutdown Handler"))};

    if ((argc > 1) && ("-s" == std::string(argv[1])))
    {
        logger.LogInfo() << "System will shut down in 5 seconds";
        std::this_thread::sleep_for(std::chrono::seconds(5));

        if ((argc > 2) && ("-qnx" == std::string(argv[2])))
        {
            // QNX OS
            std::string cmd{"/sbin/shutdown -S system -b"};
            FILE*       pipe{popen(cmd.c_str(), "r")};
            if (nullptr != pipe)
            {
                logger.LogInfo() << "Shutdown QNX OS successfully";
                static_cast<void>(pclose(pipe));
            }
            else
            {
                logger.LogError() << "Shutdown QNX OS unsuccessfully";
            }
        }
        else
        {
            // Linux OS
            std::string cmd{"/sbin/shutdown -P now"};
            FILE*       pipe{popen(cmd.c_str(), "r")};
            if (nullptr != pipe)
            {
                logger.LogInfo() << "Shutdown Linux OS successfully";
                static_cast<void>(pclose(pipe));
            }
            else
            {
                logger.LogError() << "Shutdown Linux OS unsuccessfully";
            }
        }
    }
    else if ((argc > 1) && ("-r" == std::string(argv[1])))
    {
        logger.LogInfo() << "System will restart in 5 seconds";
        std::this_thread::sleep_for(std::chrono::seconds(5));

        if ((argc > 2) && ("-qnx" == std::string(argv[2])))
        {
            // QNX OS
            std::string cmd{"/sbin/shutdown -S reboot"};
            FILE*       pipe{popen(cmd.c_str(), "r")};
            if (nullptr != pipe)
            {
                logger.LogInfo() << "Restart QNX OS successfully";
                static_cast<void>(pclose(pipe));
            }
            else
            {
                logger.LogError() << "Restart QNX OS unsuccessfully";
            }
        }
        else
        {
            // Linux OS
            std::string cmd{"/sbin/shutdown -r now"};
            FILE*       pipe{popen(cmd.c_str(), "r")};
            if (nullptr != pipe)
            {
                logger.LogInfo() << "Restart Linux OS successfully";
                static_cast<void>(pclose(pipe));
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
        ara::core::ErrorCode ec{rt.Error()};
        std::cerr << "De-initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

        retVal = EXIT_FAILURE;
    }

    return retVal;
}
