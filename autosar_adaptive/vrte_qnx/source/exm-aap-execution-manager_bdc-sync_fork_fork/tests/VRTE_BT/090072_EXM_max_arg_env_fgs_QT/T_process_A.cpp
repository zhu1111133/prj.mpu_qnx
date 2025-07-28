// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2024
/// @author    Masato Ieda
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

extern char** environ;

void testEnvVar(int32_t i, const char* envVar, const char* requirement, ara::log::Logger& logger)
{
    if (strcmp(environ[i], envVar) == 0)
    {
        logger.LogInfo() << "testing requirement " << requirement << " : TEST_RESULT=PASS--> The env var is " << environ[i];
    }
    else
    {
        logger.LogError() << "testing requirement " << requirement << " : TEST_RESULT=FAILED --> The env var is " << environ[i]
                          << ", but it should be " << envVar;
    }
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // create an ara::log::Logger
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // verify the requirements
    testEnvVar(0, "LD_LIBRARY_PATH=/opt/vrte/rb-com/lib:/opt/vrte/lib:/opt/vrte/usr/lib:/usr/lib:/lib:/proc/boot", "SWS_EM_EXT_239968", logger);
    testEnvVar(1, "ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/090072_EXM_max_arg_env_fgs_QT/apps/process_A/etc/ecu-cfg/ar-21-11", "SWS_EM_EXT_239968", logger);
    testEnvVar(2, "PROCESSIDENTIFIER=process_A", "SWS_EM_EXT_239968", logger);
    testEnvVar(3, "ENV1=1", "SWS_EM_EXT_239968", logger);
    testEnvVar(4, "ENV2=2", "SWS_EM_EXT_239968", logger);
    testEnvVar(5, "ENV3=3", "SWS_EM_EXT_239968", logger);
    testEnvVar(6, "ENV4=4", "SWS_EM_EXT_239968", logger);
    testEnvVar(7, "ENV5=5", "SWS_EM_EXT_239968", logger);
    testEnvVar(8, "ENV6=6", "SWS_EM_EXT_239968", logger);
    testEnvVar(9, "ENV7=7", "SWS_EM_EXT_239968", logger);
    testEnvVar(10, "ENV8=8", "SWS_EM_EXT_239968", logger);
    testEnvVar(11, "ENV9=9", "SWS_EM_EXT_239968", logger);
    testEnvVar(12, "ENV10=10", "SWS_EM_EXT_239968", logger);
    testEnvVar(13, "ENV11=11", "SWS_EM_EXT_239968", logger);
    testEnvVar(14, "ENV12=12", "SWS_EM_EXT_239968", logger);
    testEnvVar(15, "ENV13=13", "SWS_EM_EXT_239968", logger);
    testEnvVar(16, "ENV14=14", "SWS_EM_EXT_239968", logger);
    testEnvVar(17, "ENV15=15", "SWS_EM_EXT_239968", logger);
    testEnvVar(18, "ENV16=16", "SWS_EM_EXT_239968", logger);
    testEnvVar(19, "EXECUTABLE_VERSION=", "SWS_EM_EXT_239968", logger);

    // Variable definition
#ifdef __QNX__
    std::string executable_file = "process_A_090072";
#else  // Linux
    std::string executable_file = "/opt/vrte/tests/VRTE_BT/090072_EXM_max_arg_env_fgs_QT/apps/process_A/bin/process_A_090072";
#endif // __QNX__

    // Variable definition
    std::string argumentvector0 = argv[0];
    std::string argumentvector1 = argv[1];
    std::string argumentvector2 = argv[2];
    std::string argumentvector3 = argv[3];
    std::string argumentvector4 = argv[4];
    std::string argumentvector5 = argv[5];
    std::string argumentvector6 = argv[6];
    std::string argumentvector7 = argv[7];
    std::string argumentvector8 = argv[8];
    std::string argumentvector9 = argv[9];
    std::string argumentvector10 = argv[10];
    std::string argumentvector11 = argv[11];
    std::string argumentvector12 = argv[12];
    std::string argumentvector13 = argv[13];
    std::string argumentvector14 = argv[14];
    std::string argumentvector15 = argv[15];
    std::string argumentvector16 = argv[16];
    std::string argumentvector17 = argv[17];
    std::string argumentvector18 = argv[18];
    std::string argumentvector19 = argv[19];

    if (20 == argc)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentcount is 20";

        if (executable_file == argumentvector0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector0 is " << argumentvector0;
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector0 is not " << executable_file;
        }

        if ("1st" == argumentvector1)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector1 is " << argumentvector1;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector1 is not \"1st\"";
        }

        if ("2nd" == argumentvector2)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector2 is " << argumentvector2;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector2 is not \"2nd\"";
        }

        if ("3rd" == argumentvector3)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector3 is " << argumentvector3;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector3 is not \"3rd\"";
        }

        if ("4th" == argumentvector4)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector4 is " << argumentvector4;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector2 is not \"4th\"";
        }

        if ("5th" == argumentvector5)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector5 is " << argumentvector5;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector5 is not \"5th\"";
        }

        if ("6th" == argumentvector6)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector6 is " << argumentvector6;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector6 is not \"6th\"";
        }

        if ("7th" == argumentvector7)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector7 is " << argumentvector7;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector7 is not \"7th\"";
        }

        if ("8th" == argumentvector8)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector8 is " << argumentvector8;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector8 is not \"8th\"";
        }

        if ("9th" == argumentvector9)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector9 is " << argumentvector9;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector9 is not \"9th\"";
        }

        if ("10th" == argumentvector10)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector10 is " << argumentvector10;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector10 is not \"10th\"";
        }

        if ("11th" == argumentvector11)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector11 is " << argumentvector11;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector11 is not \"11th\"";
        }

        if ("12th" == argumentvector12)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector12 is " << argumentvector12;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector12 is not \"12th\"";
        }

        if ("13th" == argumentvector13)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector13 is " << argumentvector13;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector13 is not \"13th\"";
        }

        if ("14th" == argumentvector14)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector14 is " << argumentvector14;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector14 is not \"14th\"";
        }

        if ("15th" == argumentvector15)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector15 is " << argumentvector15;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector15 is not \"15th\"";
        }

        if ("16th" == argumentvector16)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector16 is " << argumentvector16;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector16 is not \"16th\"";
        }

        if ("17th" == argumentvector17)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector17 is " << argumentvector17;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector17 is not \"17th\"";
        }

        if ("18th" == argumentvector18)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector18 is " << argumentvector18;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector18 is not \"18th\"";
        }

        if ("19th" == argumentvector19)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentvector19 is " << argumentvector19;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentvector19 is not \"19th\"";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentcount is " << argc;
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}
