//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/phm/rb_phmtest_core.hpp"

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>

#include "ara/core/string_view.h"
#ifdef ENABLE_HEALTH_CHANNEL
#    include "ara/phm/health_channel.h"
#    include "ara/phm/health_channels/rb/ted/phmtest_hc_0.h"
#    include "ara/phm/health_channels/rb/ted/phmtest_hc_1.h"
#endif
#include "ara/phm/supervised_entities/rb/ted/phmtest_se_intern.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/phm/rb_checkpoint_cmd.hpp"
#include "bosch/vrte/saf/phm/rb_phmtest.hpp"
#include "bosch/vrte/saf/phm/rb_phmtest_flowpartsim.hpp"
#include "bosch/vrte/saf/phm/rb_phmtest_flowsim.hpp"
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

// Configuration of how many flow part simulations shall be supported
#define RB_PHMTEST_FLOWPARTSIMULATION (10U)
// Configuration of how many flow simulations shall be supported
#define RB_PHMTEST_FLOWSIMULATION (10U)
// Instance specifier for Health Channel 0
#define RB_PHMTEST_SPECIFIERNAME0 "librb_phmtest_executable_0/rootswcomp/prototype_0"
// Instance specifier for Health Channel 1
#define RB_PHMTEST_SPECIFIERNAME1 "librb_phmtest_executable_0/rootswcomp/prototype_0"

using namespace ara::phm;
#ifdef ENABLE_HEALTH_CHANNEL
using namespace ara::phm::health_channels::rb::ted;
#endif
using namespace ara::phm::supervised_entities::rb::ted;
using namespace bosch::vrte::saf;

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

// States of the thread work
enum EThreadWorkState : uint8_t
{
    idle = 0U,          // No work assigned to thread
    simulationActive,   // Thread is working on a simulation
    simulationPassive,  // Thread is working on a simulation which does not contain further simulation steps
    simulationGoingOff  // Thread is still working on a simulation but will change to idle asap
};
// Commands the thread workers are supporting
enum EThreadWorkCmd : uint8_t
{
    simulationStart = 0U,
    simulationStop,
    simulationLeave,
    simpleTest  // Perform simple test
};

// Thread specific data
typedef struct
{
    // Pointer to the program flow simulation
    CFlowSimulation* m_flowSimulation_p;
    // State of the program flow simulation
    CFlowState m_flowState;
    // Command parameter
    uint32_t m_cmdParamTest_u32;
    // Command result
    uint32_t m_cmdResult_u32;
    // Command which shall be executed by the thread
    EThreadWorkCmd m_cmd_e;
    // State of thread's work
    EThreadWorkState m_workState_e;
    // State of request (0=no request, 1=request pending or in work, 2=request done and result available)
    uint8_t m_requestState_u8;
    // Instance ID (references the Supervised Entity and prototype ID)
    uint8_t m_instanceId_u8;
    // Flag which indicates if the instance of the supervised entity given by m_instanceId_u8 is owned by the thread
    // (true=yes, false=owned by another thread)
    bool m_instanceOwner_b;
    int m_retCode_i;
} CThreadData;

static void interactWithThread(CThreadData* f_threadData_p);
static int terminateAllThreads(void);
static void* doThreadWork(uint8_t& f_threadStatus_ru8, void* f_threadData_p);

// PHM plugin specific data
struct
{
#ifdef ENABLE_HEALTH_CHANNEL
    HealthChannel<phmtest_hc0::HealthStatuses>* m_hlthCh0_p;
    HealthChannel<phmtest_hc1::HealthStatuses>* m_hlthCh1_p;
#endif
    SupervisedEntity<phmtest_se_intern::Checkpoints>* m_se0_p;
    SupervisedEntity<phmtest_se_intern::Checkpoints>* m_se1_p;
    SupervisedEntity<phmtest_se_intern::Checkpoints>* m_se2_p;
    SupervisedEntity<phmtest_se_intern::Checkpoints>* m_se3_p;
    bool m_connected_b;
} m_phmData;

// Pointer to PHM plugin instance
static CPhmPlugin* s_plugin_p;
// Pointer to result details buffer
static std::string* s_resultDetails_p;
// Pratial program flow simulations
static CFlowPartSimulation s_flowPartSimulation_a[RB_PHMTEST_FLOWPARTSIMULATION];
// Program flow simulations
static CFlowSimulation s_flowSimulation_a[RB_PHMTEST_FLOWSIMULATION];

/// @brief Keep a map of SupervisedEntity instances for different instance specifiers
using SupEntityPtr = std::shared_ptr<SupervisedEntity<phmtest_se_intern::Checkpoints>>;
ara::core::Map<ara::core::String, SupEntityPtr> supervisedEntitiesForCmds{};

// Additional level of indirection for cyclic dependency between exm and phm
// By delaying supervised entity instantiation we can initialize the exm plugin
// without the PHM being running.
const ara::core::String defaultInstanceSpecForCheckpointCmd = "librb_phmtest_executable_0/rootswcomp/prototype_0";
auto getSupervisedEntity = [](const ara::core::String& instanceSpecifier) {
    // Create a SupervisedEntity only once and store in map
    // Future requests with same InstanceSpecifier will reuse the same SupervisedEntity instance
    if (supervisedEntitiesForCmds.find(instanceSpecifier) == supervisedEntitiesForCmds.end())
    {
        supervisedEntitiesForCmds[instanceSpecifier] =
            std::make_shared<SupervisedEntity<phmtest_se_intern::Checkpoints>>(
                ara::core::InstanceSpecifier(instanceSpecifier));
    }
    return supervisedEntitiesForCmds[instanceSpecifier];
};

// *************************************************************************************************
// \brief Initialize test framework. Must be called once before any other function is called.
// \param[in] f_plugin_p Pointer to the PHM plugin instance. Must not be the nullptr pointer.
// *************************************************************************************************
void initTest(CPhmPlugin* f_plugin_p)
{
    m_phmData.m_connected_b = false;
    s_plugin_p = f_plugin_p;
    s_resultDetails_p = nullptr;
}

// *************************************************************************************************
// \brief Clean up and release any resource which was allocated during the test framwork was
//        active. Counterpart to function initTest.
// *************************************************************************************************
void cleanupTest(void)
{
    (void)terminateAllThreads();
    if (true == m_phmData.m_connected_b)
    {
#ifdef ENABLE_HEALTH_CHANNEL
        delete m_phmData.m_hlthCh1_p;
        delete m_phmData.m_hlthCh0_p;
#endif
        m_phmData.m_connected_b = false;
    }
    s_plugin_p = nullptr;
}

// *************************************************************************************************
// \brief Set the pointer to the result details buffer.
// \param[in] f_resultDetails_p Pointer to the result details buffer. Can be nullptr if there is no
//            need.
// *************************************************************************************************
void setResultDetailsBuffer(std::string* f_resultDetails_p)
{
    s_resultDetails_p = f_resultDetails_p;
}

// *************************************************************************************************
// \brief Write a string to the result details buffer.
// \param[in] f_resultDetails_r Reference to the string which must be stored in the result details
//            buffer.
// *************************************************************************************************
void fillResultDetailsBuffer(const std::string& f_resultDetails_r)
{
    if (s_resultDetails_p != nullptr)
    {
        *s_resultDetails_p = f_resultDetails_r;
    }
}

// *************************************************************************************************
// \brief Create a thread.
// \param[in] f_stackSize Size of thread stack in bytes. Internally increased to at least
//            RB_TED_STACK_SIZE_MIN bytes.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int createThread(size_t f_stackSize)
{
    CThreadData* threadData_p;
    pthread_t threadId;
    int retCode_i;
    uint8_t result_u8;

    threadData_p = new CThreadData();
    threadData_p->m_workState_e = idle;
    threadData_p->m_requestState_u8 = 0U;
    result_u8 = s_plugin_p->startThread(doThreadWork, (void*)threadData_p, f_stackSize, threadId);
    if (result_u8 != 0U)
    {
        // *** Thread creation failed

        // Free memory of thread data buffer again
        delete threadData_p;
        retCode_i = RB_TED_RET_CODE_THREAD_LIFE_FAILED;
    }
    else
    {
        // *** Thread creation successfull

        // Return the thread ID
        // NOTE: See assertion #1!
        fillResultDetailsBuffer(std::to_string(static_cast<uint64_t>(threadId)));
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Terminate specified thread.
// \param[in] f_threadId Thread ID.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int terminateThread(pthread_t f_threadId)
{
    CThreadData* threadData_p;
    int retCode_i;
    uint8_t result_u8;

    result_u8 = s_plugin_p->requestShutdownThread(f_threadId);
    if (0U == result_u8)
    {
        // *** Thread found and shutdown request set

        // Cleanup thread (blocking call until join is successful)
        result_u8 = s_plugin_p->cleanupThread(f_threadId, (void**)&threadData_p);
        if (0U == result_u8)
        {
            // *** Thread successfully joined

            // Release memory of thread data buffer
            // NOTE: We always use thread data buffers so there is no need to check if pointer is valid!
            delete threadData_p;
            retCode_i = RB_TED_RET_CODE_OK;
        }
        else
        {
            retCode_i = RB_TED_RET_CODE_THREAD_LIFE_FAILED;
        }
    }
    else
    {
        // *** Thread with given thread ID is non-existing

        retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Get status of the specified thread. The status which is get is the state of the thread
//        work.
// \param[in] f_threadId Thread ID.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int getThreadStatus(pthread_t f_threadId)
{
    CThreadData* threadData_p;
    int retCode_i;
    uint8_t result_u8;

    result_u8 = s_plugin_p->getThreadData(f_threadId, (void**)&threadData_p);
    if (0U == result_u8)
    {
        // *** Thread with given thread ID found

        fillResultDetailsBuffer(std::to_string(threadData_p->m_workState_e));
        retCode_i = RB_TED_RET_CODE_OK;
    }
    else
    {
        // *** Thread with given thread ID is non-existing

        retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Terminate all threads.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
static int terminateAllThreads(void)
{
    pthread_t threadId;
    CThreadData* threadData_p;
    int retCode_i;
    uint8_t result_u8;
    uint8_t count_u8;

    (void)s_plugin_p->requestShutdownAllThreads();
    count_u8 = s_plugin_p->getNumberOfThreads();
    if (0U != count_u8)
    {
        // *** There are threads existing

        for (uint8_t i_u8 = 0U; i_u8 < count_u8; i_u8++)
        {
            // Cleanup thread (blocking call until join is successful)
            result_u8 = s_plugin_p->cleanupNextThread(threadId, (void**)&threadData_p);
            if (0U == result_u8)
            {
                // *** Thread successfully joined

                // Release memory of thread data buffer
                // NOTE: We always use thread data buffers so there is no need to check if pointer is valid!
                delete threadData_p;
                retCode_i = RB_TED_RET_CODE_OK;
            }
            else
            {
                retCode_i = RB_TED_RET_CODE_THREAD_LIFE_FAILED;
            }
        }
    }
    else
    {
        // *** Thread with given thread ID is non-existing

        retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Interact (exchange data) with a thread.
// \param[in] f_threadData_p TODO
// *************************************************************************************************
static void interactWithThread(CThreadData* f_threadData_p)
{
    struct timespec delay;

    // Signalize that there is a new request
    // NOTE: This must be executed after all input values are set!
    /// @todo Compiler could change order. Fix necessary!
    f_threadData_p->m_requestState_u8 = 1U;
    // Wait 5 ms as a work around
    delay.tv_sec = static_cast<time_t>(0U);
    delay.tv_nsec = 5 * 1000000;
    static_cast<void>(nanosleep(&delay, nullptr));
    while (1U == *(volatile uint8_t*)&(f_threadData_p->m_requestState_u8))
    {
        // Do nothing but wait
    }
    // Signalize that request is completely done
    f_threadData_p->m_requestState_u8 = 0U;
}

// *************************************************************************************************
// \brief Perform simple thread test.
// \param[in] f_parser_r TODO
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int testThread(ted::utils::CStringParser& f_parser_r)
{
    CThreadData* threadData_p;
    pthread_t threadId;
    int retCode_i;
    uint32_t input_u32;
    uint8_t result_u8;
    bool error_b;
    bool endAndOk_b;

    // NOTE: See assertion #1!
#ifdef __QNXNTO__
    threadId = static_cast<pthread_t>(f_parser_r.getInteger(error_b));
#else
    threadId = static_cast<pthread_t>(f_parser_r.getUnsignedInteger64(error_b));
#endif
    input_u32 = f_parser_r.getUnsignedInteger(error_b, 0U, INT32_MAX - 10U);
    endAndOk_b = f_parser_r.isOkEndPosition();
    if (true == endAndOk_b)
    {
        result_u8 = s_plugin_p->getThreadData(threadId, (void**)&threadData_p);
        if (0U == result_u8)
        {
            // *** Thread with given thread ID found

            if (0U == threadData_p->m_requestState_u8)
            {
                // *** No request pending in the thread

                if (idle == threadData_p->m_workState_e)
                {
                    threadData_p->m_cmd_e = simpleTest;
                    threadData_p->m_cmdParamTest_u32 = input_u32;
                    interactWithThread(threadData_p);
                    fillResultDetailsBuffer(std::to_string(threadData_p->m_cmdResult_u32));
                    retCode_i = RB_TED_RET_CODE_OK;
                }
                else
                {
                    // *** Thread isn't in state "idle" -> command request rejected

                    retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
                }
            }
            else
            {
                // *** A request is already pending

                retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
            }
        }
        else
        {
            // *** Thread with given thread ID is non-existing

            retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
        }
    }
    else
    {
        retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Connect to PHM.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int connectPhm(void)
{
    int retCode_i;

    std::cout << "Connect to PHM daemon" << std::endl;
    if (false == m_phmData.m_connected_b)
    {
        ara::core::StringView name0(RB_PHMTEST_SPECIFIERNAME0);
        ara::core::InstanceSpecifier specifier0 = ara::core::InstanceSpecifier::Create(name0).Value();
        ara::core::StringView name1(RB_PHMTEST_SPECIFIERNAME1);
        ara::core::InstanceSpecifier specifier1 = ara::core::InstanceSpecifier::Create(name1).Value();
#ifdef ENABLE_HEALTH_CHANNEL
        m_phmData.m_hlthCh0_p = new HealthChannel<phmtest_hc0::HealthStatuses>{specifier0};
        m_phmData.m_hlthCh1_p = new HealthChannel<phmtest_hc1::HealthStatuses>{specifier1};
#endif
        m_phmData.m_connected_b = true;
        retCode_i = RB_TED_RET_CODE_OK;
    }
    else
    {
        // *** PHM already connected

        fillResultDetailsBuffer(std::string("Already connected -> aborted"));
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Disconnect from PHM.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int disconnectPhm(void)
{
    int retCode_i;

    std::cout << "Disconnect from PHM daemon" << std::endl;
    if (true == m_phmData.m_connected_b)
    {
#ifdef ENABLE_HEALTH_CHANNEL
        delete m_phmData.m_hlthCh1_p;
        delete m_phmData.m_hlthCh0_p;
#endif
        m_phmData.m_connected_b = false;
        retCode_i = RB_TED_RET_CODE_OK;
    }
    else
    {
        // *** PHM not connected

        fillResultDetailsBuffer(std::string("Not connected -> aborted"));
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Show the current PHM configuration.
// *************************************************************************************************
void showConfig(void)
{
    std::cout << "Configuration - PHM specific:\n";
    std::cout << "  Health channel instance specifier: " << RB_PHMTEST_SPECIFIERNAME0 << "\n";
#ifdef ENABLE_HEALTH_CHANNEL
    std::cout << "  Health statuses: ";
    std::cout << "ok (" << static_cast<uint32_t>(phmtest_hc0::HealthStatuses::ok) << ") / ";
    std::cout << "nok (" << static_cast<uint32_t>(phmtest_hc0::HealthStatuses::nok) << ")\n";
#endif
    std::cout << "  Health channel instance specifier: " << RB_PHMTEST_SPECIFIERNAME1 << "\n";
#ifdef ENABLE_HEALTH_CHANNEL
    std::cout << "  Health statuses: ";
    std::cout << "ok (" << static_cast<uint32_t>(phmtest_hc1::HealthStatuses::ok) << ") / ";
    std::cout << "nok (" << static_cast<uint32_t>(phmtest_hc1::HealthStatuses::nok) << ")\n";
#endif
}

// *************************************************************************************************
// \brief XXXXXXX
// *************************************************************************************************
int defineFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    const std::string* cmd_p;
    uint16_t duration_u16;
    uint16_t numberLoops_u16;
    uint32_t checkPointId_au32[2];
    uint8_t flowId_u8;
    uint8_t flowId2_u8;
    uint8_t actionId_u8;
    uint8_t labelId_u8;
    uint8_t type_u8;
    bool delayDefault_b;
    bool endAndOk_b;
    bool error_b;

    cmd_p = f_parser_r.getString(error_b);
    if (false == error_b)
    {
        flowId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
        if ("cp" == *cmd_p)
        {
            // *** Add a single check point into partial program flow simulation

            checkPointId_au32[0] = f_parser_r.getUnsignedInteger(error_b, 0U, UINT32_MAX);
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWPARTSIMULATION))
            {
                retCode_i = s_flowPartSimulation_a[flowId_u8].addCheckPoint(checkPointId_au32[0]);
            }
        }
        else if ("cpr" == *cmd_p)
        {
            // *** Add a check point range into partial program flow simulation

            checkPointId_au32[0] = f_parser_r.getUnsignedInteger(error_b, 0U, UINT32_MAX);
            checkPointId_au32[1] = f_parser_r.getUnsignedInteger(error_b, 0U, UINT32_MAX);
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWPARTSIMULATION))
            {
                retCode_i =
                    s_flowPartSimulation_a[flowId_u8].addCheckPointRange(checkPointId_au32[0], checkPointId_au32[1]);
            }
        }
        else if ("dly" == *cmd_p)
        {
            // *** Add a delay into partial program flow simulation

            duration_u16 = static_cast<uint16_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 65535U));
            delayDefault_b = f_parser_r.getBoolean(error_b);
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWPARTSIMULATION))
            {
                retCode_i = s_flowPartSimulation_a[flowId_u8].addDelay(duration_u16, delayDefault_b);
            }
        }
        else if ("act" == *cmd_p)
        {
            // *** Add an activation of partial program flow simulation

            flowId2_u8 =
                static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, RB_PHMTEST_FLOWPARTSIMULATION - 1));
            duration_u16 = static_cast<uint16_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 65535U));
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i =
                    s_flowSimulation_a[flowId_u8].addActivation(&s_flowPartSimulation_a[flowId2_u8], duration_u16);
            }
        }
        else if ("pau" == *cmd_p)
        {
            // *** Add an additional pause into the program flow simulation

            duration_u16 = static_cast<uint16_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 65535U));
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i = s_flowSimulation_a[flowId_u8].addPause(duration_u16);
            }
        }
        else if ("loo" == *cmd_p)
        {
            // *** Add a loop into the program flow simulation

            numberLoops_u16 = static_cast<uint16_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 65535U));
            labelId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i = s_flowSimulation_a[flowId_u8].addLoop(numberLoops_u16, labelId_u8);
            }
        }
        else if ("res" == *cmd_p)
        {
            // *** Add a activation/loop reset

            type_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
            actionId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i = s_flowSimulation_a[flowId_u8].addReset(type_u8, actionId_u8);
            }
        }
        else if ("mrk" == *cmd_p)
        {
            // *** Add a label

            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i = s_flowSimulation_a[flowId_u8].addLabel(labelId_u8);
                if (RB_TED_RET_CODE_OK == retCode_i)
                {
                    fillResultDetailsBuffer(std::to_string(labelId_u8));
                }
            }
        }
        else
        {
            // *** Unknown command
        }
    }

    return retCode_i;
}

int defineFlowSimulationCommands(ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue)
{
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    bool error_b;

    const std::string* cmd_p = f_parser_r.getString(error_b);
    if (false == error_b)
    {
        if ("cp" == *cmd_p)
        {
            // *** Add a single check point report into the queue

            std::uint32_t checkpointId = static_cast<uint32_t>(f_parser_r.getUnsignedInteger(error_b, 0U, UINT32_MAX));

            // Optionally add an instance specifier to the checkpoint command
            // If no instance specifier is provided, the default instance specifier is used
            ara::core::String instanceSpecifier = defaultInstanceSpecForCheckpointCmd;
            if (!f_parser_r.isOkEndPosition())
            {
                auto* str = f_parser_r.getString(error_b);
                if (str != nullptr && !error_b)
                {
                    instanceSpecifier = *str;
                }
            }

            if (f_parser_r.isOkEndPosition() && !error_b)
            {
                std::unique_ptr<ted::ICommand> cmd = std::make_unique<CheckpointCmd<phmtest_se_intern::Checkpoints>>(
                    getSupervisedEntity, checkpointId, instanceSpecifier);
                queue.push(std::move(cmd));
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else if ("dly" == *cmd_p)
        {
            // *** Add a delay into the queue

            std::uint16_t durationInMs = static_cast<uint16_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 65535U));
            if (f_parser_r.isOkEndPosition() && !error_b)
            {
                std::unique_ptr<ted::ICommand> cmd = std::make_unique<ted::DelayCmd>(durationInMs);
                queue.push(std::move(cmd));
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else
        {
            // Unknown command
        }
    }
    return retCode_i;
}

// *************************************************************************************************
// \brief XXXXXXX
// *************************************************************************************************
int clearFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    const std::string* cmd_p;
    uint8_t flowId_u8;
    bool endAndOk_b;
    bool error_b;

    cmd_p = f_parser_r.getString(error_b);
    if (false == error_b)
    {
        flowId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
        if ("p" == *cmd_p)
        {
            // *** Clear partial program flow simulation

            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWPARTSIMULATION))
            {
                retCode_i = s_flowPartSimulation_a[flowId_u8].clear();
            }
        }
        else if ("f" == *cmd_p)
        {
            // *** Clear program flow simulation

            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                retCode_i = s_flowSimulation_a[flowId_u8].clear();
            }
        }
        else
        {
            // *** Unknown command
        }
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief XXXXXXX
// *************************************************************************************************
int showFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    const std::string* cmd_p;
    std::string text;
    uint8_t flowId_u8;
    bool endAndOk_b;
    bool error_b;
    bool prettyOutput_b;

    cmd_p = f_parser_r.getString(error_b);
    if (false == error_b)
    {
        flowId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 255U));
        prettyOutput_b = f_parser_r.getBoolean(error_b);
        if ("p" == *cmd_p)
        {
            // *** Clear partial program flow simulation

            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWPARTSIMULATION))
            {
                s_flowPartSimulation_a[flowId_u8].toString(text, prettyOutput_b);
                fillResultDetailsBuffer(text);
                std::cout << "sizeof(text)=" << sizeof(text) << "\n";
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else if ("f" == *cmd_p)
        {
            // *** Clear program flow simulation

            endAndOk_b = f_parser_r.isOkEndPosition();
            if ((true == endAndOk_b) && (flowId_u8 < RB_PHMTEST_FLOWSIMULATION))
            {
                s_flowSimulation_a[flowId_u8].toString(text, prettyOutput_b);
                fillResultDetailsBuffer(text);
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else
        {
            // *** Unknown command
        }
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Start a pre-defined program flow simulation.
// \param[in] f_parser_r TODO
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int startFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    CThreadData* threadData_p;
    void* se_p;
    int retCode_i;
    pthread_t threadId;
    uint8_t result_u8;
    uint8_t flowId_u8;
    uint8_t instanceId_u8;  // Instance ID (identifies supervised entity element (for details refer to m_phmData)
                            // + prototype ID
    bool error_b;
    bool endAndOk_b;

    // NOTE: See assertion #1!
#ifdef __QNXNTO__
    threadId = static_cast<pthread_t>(f_parser_r.getInteger(error_b));
#else
    threadId = static_cast<pthread_t>(f_parser_r.getUnsignedInteger64(error_b));
#endif
    flowId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, RB_PHMTEST_FLOWSIMULATION - 1U));
    instanceId_u8 = static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, 3U));
    endAndOk_b = f_parser_r.isOkEndPosition();
    if (true == endAndOk_b)
    {
        result_u8 = s_plugin_p->getThreadData(threadId, (void**)&threadData_p);
        if (0U == result_u8)
        {
            // *** Thread with given thread ID found

            if (0U == threadData_p->m_requestState_u8)
            {
                // *** No request pending in the thread

                if (idle == threadData_p->m_workState_e)
                {
                    if (0u == instanceId_u8)
                    {
                        se_p = static_cast<void*>(m_phmData.m_se0_p);
                    }
                    else if (1u == instanceId_u8)
                    {
                        se_p = static_cast<void*>(m_phmData.m_se1_p);
                    }
                    else if (2u == instanceId_u8)
                    {
                        se_p = static_cast<void*>(m_phmData.m_se2_p);
                    }
                    else
                    {
                        se_p = static_cast<void*>(m_phmData.m_se3_p);
                    }
                    retCode_i = RB_TED_RET_CODE_OK;
                    if (nullptr == se_p)
                    {
                        threadData_p->m_instanceOwner_b = true;
                    }
                    else
                    {
                        threadData_p->m_instanceOwner_b = false;
                    }
                    if (RB_TED_RET_CODE_OK == retCode_i)
                    {
                        threadData_p->m_cmd_e = simulationStart;
                        threadData_p->m_instanceId_u8 = instanceId_u8;
                        threadData_p->m_flowSimulation_p = &s_flowSimulation_a[flowId_u8];
                        threadData_p->m_flowSimulation_p->initFlow(threadData_p->m_flowState);
                        interactWithThread(threadData_p);
                    }
                }
                else
                {
                    // *** Thread isn't in state "idle" or PHM daemon is not connected or supervised
                    //     entity already in use -> command request rejected

                    retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
                }
            }
            else
            {
                // *** A request is already pending

                retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
            }
        }
        else
        {
            // *** Thread with given thread ID is non-existing

            retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
        }
    }
    else
    {
        retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Stop a running program flow simulation.
// \param[in] f_parser_r TODO
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int stopFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    CThreadData* threadData_p;
    int retCode_i;
    pthread_t threadId;
    uint8_t result_u8;
    bool error_b;
    bool endAndOk_b;

    // NOTE: See assertion #1!
#ifdef __QNXNTO__
    threadId = static_cast<pthread_t>(f_parser_r.getInteger(error_b));
#else
    threadId = static_cast<pthread_t>(f_parser_r.getUnsignedInteger64(error_b));
#endif
    endAndOk_b = f_parser_r.isOkEndPosition();
    if (true == endAndOk_b)
    {
        result_u8 = s_plugin_p->getThreadData(threadId, (void**)&threadData_p);
        if (0U == result_u8)
        {
            // *** Thread with given thread ID found

            if (0U == threadData_p->m_requestState_u8)
            {
                // *** No request pending in the thread

                if ((simulationActive == threadData_p->m_workState_e) ||
                    (simulationPassive == threadData_p->m_workState_e))
                {
                    threadData_p->m_cmd_e = simulationStop;
                    interactWithThread(threadData_p);
                    threadData_p->m_flowSimulation_p->endFlow(threadData_p->m_flowState);
                    retCode_i = RB_TED_RET_CODE_OK;
                }
                else
                {
                    // *** Thread isn't in state "simulation active" -> command request rejected

                    retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
                }
            }
            else
            {
                // *** A request is already pending

                retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
            }
        }
        else
        {
            // *** Thread with given thread ID is non-existing

            retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
        }
    }
    else
    {
        retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief XXXXXX TODO
// \param[in] f_parser_r TODO
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int leaveFlowSimulation(ted::utils::CStringParser& f_parser_r)
{
    CThreadData* threadData_p;
    int retCode_i;
    pthread_t threadId;
    uint8_t result_u8;
    bool error_b;
    bool endAndOk_b;

    // NOTE: See assertion #1!
#ifdef __QNXNTO__
    threadId = static_cast<pthread_t>(f_parser_r.getInteger(error_b));
#else
    threadId = static_cast<pthread_t>(f_parser_r.getUnsignedInteger64(error_b));
#endif
    endAndOk_b = f_parser_r.isOkEndPosition();
    if (true == endAndOk_b)
    {
        result_u8 = s_plugin_p->getThreadData(threadId, (void**)&threadData_p);
        if (0U == result_u8)
        {
            // *** Thread with given thread ID found

            if (0U == threadData_p->m_requestState_u8)
            {
                // *** No request pending in the thread
                if (simulationActive == threadData_p->m_workState_e)
                {
                    threadData_p->m_cmd_e = simulationLeave;
                    interactWithThread(threadData_p);
                    retCode_i = RB_TED_RET_CODE_OK;
                }
                else
                {
                    // *** Thread isn't in state "simulation active" -> command request rejected

                    retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
                }
            }
            else
            {
                // *** A request is already pending

                retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
            }
        }
        else
        {
            // *** Thread with given thread ID is non-existing

            retCode_i = RB_TED_RET_CODE_THREAD_NOT_EXIST;
        }
    }
    else
    {
        retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    return retCode_i;
}

#ifdef ENABLE_HEALTH_CHANNEL
// *************************************************************************************************
// \brief Test the health status feature.
// \param[in] f_arg_r Reference to the argument string which specifies which sub-feature has to be
//            tested.
// \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
// *************************************************************************************************
int testHealthStatus(const std::string& f_arg_r)
{
    int retCode_i = RB_TED_RET_CODE_OK;
    ara::core::Result<void> result;

    if (true == m_phmData.m_connected_b)
    {
        if ("ok" == f_arg_r)
        {
            std::cout << "Service health channels with OK status" << std::endl;
            result = m_phmData.m_hlthCh0_p->ReportHealthStatus(phmtest_hc0::HealthStatuses::ok);
            result = m_phmData.m_hlthCh1_p->ReportHealthStatus(phmtest_hc1::HealthStatuses::ok);
        }
        else if ("nok" == f_arg_r)
        {
            std::cout << "Service health channels with NOK status" << std::endl;
            result = m_phmData.m_hlthCh0_p->ReportHealthStatus(phmtest_hc0::HealthStatuses::nok);
            result = m_phmData.m_hlthCh1_p->ReportHealthStatus(phmtest_hc1::HealthStatuses::nok);
        }
        else
        {
            retCode_i = RB_TED_RET_CODE_CMD_ARGS_INVALID;
        }
    }
    else
    {
        // *** PHM not connected

        fillResultDetailsBuffer(std::string("Not connected -> aborted"));
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }

    return retCode_i;
}
#endif

// *************************************************************************************************
// \brief Do the work of a thread. This is like the main function of the main (master) thread.
// \param[in] f_threadStatus_ru8 Reference to thread status.
// \param[in] f_threadData_p Pointer to arguments. Must not be the nullptr pointer.
// \return Return value passed to the caller of function pthread_join. NOTE: Currently this
//         value is not evaluated by any pthread_join callers!
// *************************************************************************************************
static void* doThreadWork(uint8_t& f_threadStatus_ru8, void* f_threadData_p)
{
    CThreadData* data_p = static_cast<CThreadData*>(f_threadData_p);
    uint32_t threadId_u32;
    struct timespec time;
    unsigned int sleep_u;  // Thread sleep duration [s]
    int res;
    uint16_t delay_u16;
    uint32_t checkPointId_u32;
    uint8_t typeAction_u8;

    // Get thread ID of current thread
    threadId_u32 = static_cast<uint32_t>(pthread_self());
    while (*(volatile uint8_t*)&f_threadStatus_ru8 < 0xFEu)
    {
        // Check if there is a new request pending
        if (1U == *(volatile uint8_t*)&data_p->m_requestState_u8)
        {
            // *** Request is pending

            if (simulationStart == data_p->m_cmd_e)
            {
                // *** Start the program flow simulation

                std::cout << "---- Thread " << threadId_u32 << ": Start simulation" << std::endl;

                data_p->m_workState_e = simulationActive;
                if (true == data_p->m_instanceOwner_b)
                {
                    // Thread is the owner of the supervised entity -> thread has to create it and has to load the
                    // appropriate configuration

                    switch (data_p->m_instanceId_u8)
                    {
                        case 0u:
                        {
                            ara::core::StringView name("librb_phmtest_executable_0/rootswcomp/prototype_0");
                            ara::core::InstanceSpecifier specifier(name);
                            m_phmData.m_se0_p = new SupervisedEntity<phmtest_se_intern::Checkpoints>(specifier);
                            break;
                        }
                        case 1u:
                        {
                            ara::core::StringView name("librb_phmtest_executable_0/rootswcomp/prototype_1");
                            ara::core::InstanceSpecifier specifier(name);
                            m_phmData.m_se1_p = new SupervisedEntity<phmtest_se_intern::Checkpoints>(specifier);
                            break;
                        }
                        case 2u:
                        {
                            ara::core::StringView name("librb_phmtest_executable_1/rootswcomp/prototype_0");
                            ara::core::InstanceSpecifier specifier(name);
                            m_phmData.m_se2_p = new SupervisedEntity<phmtest_se_intern::Checkpoints>(specifier);
                            break;
                        }
                        default:
                        {
                            ara::core::StringView name("librb_phmtest_executable_1/rootswcomp/prototype_1");
                            ara::core::InstanceSpecifier specifier(name);
                            m_phmData.m_se3_p = new SupervisedEntity<phmtest_se_intern::Checkpoints>(specifier);
                            break;
                        }
                    }
                }
                data_p->m_retCode_i = 0U;
            }
            else if (simulationStop == data_p->m_cmd_e)
            {
                // *** Stop the program flow simulation

                std::cout << "---- Thread " << threadId_u32 << ": Stop simulation" << std::endl;

                if (true == data_p->m_instanceOwner_b)
                {
                    // Thread is the owner of the supervised entity -> thread has to clean it up

                    // FIXME: Before delete the object check that there is no other thread which is accessing
                    //        the same supervised entity!
                    switch (data_p->m_instanceId_u8)
                    {
                        case 0u:
                        {
                            delete m_phmData.m_se0_p;
                            m_phmData.m_se0_p = nullptr;
                            break;
                        }
                        case 1u:
                        {
                            delete m_phmData.m_se1_p;
                            m_phmData.m_se1_p = nullptr;
                            break;
                        }
                        case 2u:
                        {
                            delete m_phmData.m_se2_p;
                            m_phmData.m_se2_p = nullptr;
                            break;
                        }
                        default:
                        {
                            delete m_phmData.m_se3_p;
                            m_phmData.m_se3_p = nullptr;
                            break;
                        }
                    }
                }
                // Switch back to idle state
                data_p->m_workState_e = idle;
                data_p->m_retCode_i = 0U;
            }
            else if (simulationLeave == data_p->m_cmd_e)
            {
                // *** Leave current program flow simulation step

                std::cout << "---- Thread " << threadId_u32 << ": Leave current simulation step" << std::endl;

                data_p->m_flowSimulation_p->leave(data_p->m_flowState);
                data_p->m_retCode_i = 0U;
            }
            else  // simpleTest
            {
                // *** Perform a simple test
                // NOTE: Stay in idle state!

                data_p->m_cmdResult_u32 = data_p->m_cmdParamTest_u32 + 10U;
                data_p->m_retCode_i = 0U;
            }
            // Signalize that request is done
            data_p->m_requestState_u8 = 2U;
        }
        if (simulationActive == data_p->m_workState_e)
        {
            sleep_u = 0U;
            typeAction_u8 = data_p->m_flowSimulation_p->getNextOfFlow(data_p->m_flowState, delay_u16, checkPointId_u32);
            if (1U == typeAction_u8)
            {
                // NOTE: void-cast ok, because is called in a way it cannot fail!
                // Get the current time
                static_cast<void>(clock_gettime(CLOCK_MONOTONIC, &time));
                time.tv_sec += static_cast<time_t>(delay_u16 / 1000U);
                time.tv_nsec += static_cast<long>(delay_u16 % 1000U) * 1000000;
                if (time.tv_nsec >= 1000000000)
                {
                    // *** Nano seconds exceed valid limit

                    // Decrease nano seconds value by 1 s
                    time.tv_nsec -= 1000000000;
                    // Add the second to the seconds value
                    time.tv_sec++;
                }
                std::cout << "---- Thread " << threadId_u32 << ": Wait (" << delay_u16 << " ms)" << std::endl;
                do
                {
                    res = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &time, nullptr);
                } while (EINTR == res);  // Repeat until time is reached in case sleep was interrupted by a signal
            }
            else if (2U == typeAction_u8)
            {
                std::cout << "---- Thread " << threadId_u32 << ": Pass checkpoint (" << checkPointId_u32 << ")"
                          << std::endl;
                phmtest_se_intern::Checkpoints checkPointId =
                    static_cast<phmtest_se_intern::Checkpoints>(checkPointId_u32);
                switch (data_p->m_instanceId_u8)
                {
                    case 0u:
                    {
                        m_phmData.m_se0_p->ReportCheckpoint(checkPointId);
                        break;
                    }
                    case 1u:
                    {
                        m_phmData.m_se1_p->ReportCheckpoint(checkPointId);
                        break;
                    }
                    case 2u:
                    {
                        m_phmData.m_se2_p->ReportCheckpoint(checkPointId);
                        break;
                    }
                    default:
                    {
                        m_phmData.m_se3_p->ReportCheckpoint(checkPointId);
                        break;
                    }
                }
            }
            else
            {
                // *** No more actions defined in the program flow simulation

                std::cout << "---- Thread " << threadId_u32 << ": No more actions" << std::endl;
                data_p->m_workState_e = simulationPassive;
                // Do nothing but wait until stop command is requested
                sleep_u = 1U;
            }
        }
        else
        {
            sleep_u = 1U;
        }
        // Sleep
        // NOTE: void-cast ok, because it does not matter if sleep fails or not!
        static_cast<void>(sleep(sleep_u));
    }

    // ***************************
    // Add necessary cleanups here
    // ***************************

    return nullptr;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch
