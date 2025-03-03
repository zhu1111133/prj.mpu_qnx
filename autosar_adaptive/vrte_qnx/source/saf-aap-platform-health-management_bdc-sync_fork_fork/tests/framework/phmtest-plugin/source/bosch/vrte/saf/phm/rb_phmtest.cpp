//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/phm/rb_phmtest.hpp"

#include <pthread.h>
#include <unistd.h>

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "ara/core/initialization.h"
#include "ara/log/sync.h"
#include "bosch/vrte/saf/phm/rb_phmtest_core.hpp"
#include "bosch/vrte/saf/phm/rb_phmtest_version.hpp"
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/utils/rb_stringparser.hpp"

// Assertion #1
// NOTE: Code parts which make use of this assertion are commented with "assertion #1"!
#ifdef __QNXNTO__
static_assert(sizeof(pthread_t) == 4,
              "size of type pthread_t != 4 is not supported "
              "(by conversion between user IO and internal thread ID)");
#else
static_assert(sizeof(pthread_t) == 8,
              "size of type pthread_t != 8 is not supported "
              "(by conversion between user IO and internal thread ID)");
#endif

using namespace bosch::vrte::saf;

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

// List of command information
static const ted::CCmdInfo k_cmdInfo_a[] = {{"1", "Connect to PHM daemon"},
                                            {"2", "Disconnect from PHM daemon"},
                                            {"4", "Show PHM specific configuration"},
                                            {"tc", "Create thread"},
                                            {"tt", "Terminate thread"},
                                            {"ti", "Get thread status"},
                                            {"fd", "Define a program flow simulation"},
                                            {"fdq", "Define a program flow simulation using a central command queue"},
                                            {"fc", "Clear a program flow simulation"},
                                            {"fi", "Show information about a program flow simulation"},
                                            {"fs", "Start a program flow simulation"},
                                            {"fe", "Stop a running program flow simulation"},
                                            {"fl", "Leave current step of a running program flow simulation"},
                                            {"tst", "Perform simple thread test"}};
// Version information
static const char k_version_ac[] = RB_PHMTEST_VERSION;

// *************************************************************************************************
// \brief Constructor.
// *************************************************************************************************
CPhmPlugin::CPhmPlugin()
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec{rt.Error()};
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
    }

    initTest(this);
}

// *************************************************************************************************
// \brief Destructor.
// *************************************************************************************************
CPhmPlugin::~CPhmPlugin()
{
    cleanupTest();

    // Workaround for PWI #58150
    ara::log::Sync();

    ara::core::Result<void> rt{ara::core::Deinitialize()};
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec{rt.Error()};
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
    }
}

// *************************************************************************************************
// \brief Get the version information of the plugin.
// \return Pointer to C-string (terminated by \0) which holds the version information.
// *************************************************************************************************
const char* CPhmPlugin::getVersionInfo(void)
{
    return k_version_ac;
}

// *************************************************************************************************
// \brief Get the list of available commands supported by the plugin.
// \param[out] f_cmdInfo_pa Pointer to list of supported commands.
// \param[out] f_count_pu8 Pointer to number of command list entries.
// *************************************************************************************************
void CPhmPlugin::getCmdInfo(const ted::CCmdInfo** f_cmdInfo_pa, uint8_t* f_count_pu8)
{
    *f_cmdInfo_pa = k_cmdInfo_a;
    *f_count_pu8 = sizeof(k_cmdInfo_a) / sizeof(k_cmdInfo_a[0]);
}

// *************************************************************************************************
// \brief Execute the plugin command given by f_cmdArgs_r.
// \param[in] f_cmdArgs_r Reference to command arguments (at least contains 1 element).
// \return Return code of the methode. For details refer to macros RB_TED_RET_CODE_<x>.
// \param[out] f_cmdResultDetails_r Reference to string where the command result details can be
// stored.
// *************************************************************************************************
int CPhmPlugin::execCmd(const std::vector<std::string>& f_cmdArgs_r, std::string& f_cmdResultDetails_r,
                        ted::CommandQueue& queue)
{
    bosch::vrte::saf::ted::utils::CStringParser parser(f_cmdArgs_r, 0U);
    const std::string* cmd_p;
    pthread_t threadId;
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    bool error_b;
    bool ok_b;

    setResultDetailsBuffer(&f_cmdResultDetails_r);
    cmd_p = parser.getString(error_b);
    if ("1" == *cmd_p)
    {
        // *** Connect to PHM daemon

        ok_b = parser.isEndPosition();
        if (true == ok_b)
        {
            retCode_i = connectPhm();
        }
    }
    else if ("2" == *cmd_p)
    {
        // *** Disconnect from PHM daemon

        ok_b = parser.isEndPosition();
        if (true == ok_b)
        {
            retCode_i = disconnectPhm();
        }
    }
    else if ("4" == *cmd_p)
    {
        // *** Show configuration

        ok_b = parser.isEndPosition();
        if (true == ok_b)
        {
            showConfig();
            std::cout.flush();
            retCode_i = RB_TED_RET_CODE_OK;
        }
    }
    else if ("tc" == *cmd_p)
    {
        // *** Create thread

        ok_b = parser.isEndPosition();
        if (true == ok_b)
        {
            retCode_i = createThread(1024U * 1024U);
        }
    }
    else if ("tt" == *cmd_p)
    {
        // *** Terminate thread

        // NOTE: See assertion #1!
#ifdef __QNXNTO__
        threadId = static_cast<pthread_t>(parser.getInteger(error_b));
#else
        threadId = static_cast<pthread_t>(parser.getUnsignedInteger64(error_b));
#endif
        ok_b = parser.isOkEndPosition();
        if (true == ok_b)
        {
            std::cout << "Terminate thread " << threadId << std::endl;
            retCode_i = terminateThread(threadId);
        }
    }
    else if ("ti" == *cmd_p)
    {
        // *** Get thread status

        // NOTE: See assertion #1!
#ifdef __QNXNTO__
        threadId = static_cast<pthread_t>(parser.getInteger(error_b));
#else
        threadId = static_cast<pthread_t>(parser.getUnsignedInteger64(error_b));
#endif
        ok_b = parser.isOkEndPosition();
        if (true == ok_b)
        {
            std::cout << "Get status of thread " << threadId << std::endl;
            retCode_i = getThreadStatus(threadId);
        }
    }
    else if ("fd" == *cmd_p)
    {
        // *** Define a program flow simulation

        retCode_i = defineFlowSimulation(parser);
    }
    else if ("fdq" == *cmd_p)
    {
        // *** Define a program flow in form of commands that are pushed to central command queue

        retCode_i = defineFlowSimulationCommands(parser, queue);
    }
    else if ("fc" == *cmd_p)
    {
        // *** Clear a program flow simulation

        retCode_i = clearFlowSimulation(parser);
    }
    else if ("fi" == *cmd_p)
    {
        // *** Show information of a program flow simulation

        retCode_i = showFlowSimulation(parser);
    }
    else if ("fs" == *cmd_p)
    {
        // *** Start a program flow simulation

        retCode_i = startFlowSimulation(parser);
    }
    else if ("fe" == *cmd_p)
    {
        // *** Stop a running program flow simulation

        retCode_i = stopFlowSimulation(parser);
    }
    else if ("fl" == *cmd_p)
    {
        // *** Leave current step of a running program flow simulation

        retCode_i = leaveFlowSimulation(parser);
    }
    else if ("tst" == *cmd_p)
    {
        // *** Perform simple thread test

        retCode_i = testThread(parser);
    }
    else
    {
        // *** Unknown command

        retCode_i = RB_TED_RET_CODE_CMD_UNKNOWN;
    }

    return retCode_i;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

// *************************************************************************************************
// \brief Factory for object creation.
// *************************************************************************************************
extern "C" ted::CPlugin* rb_ted_createObject(void)
{
    // Create instance of the PHM plugin class
    return new phm::CPhmPlugin();
}

// *************************************************************************************************
// \brief Factory for object destruction.
// *************************************************************************************************
extern "C" void rb_ted_destroyObject(ted::CPlugin* f_object_p)
{
    // Destroy instance of the PHM plugin class
    delete f_object_p;
}
