//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include <sys/mman.h>
#include <unistd.h>

#include <csignal>
#include <iostream>
#include <limits>
#include <vector>

// Accessing private members requires a better solution. Until this better solution is available, following solution
// is applied.
#define private public
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#undef private

#include "MockNotification.hpp"
#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Matcher;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SizeIs;

namespace exm
{
namespace psc
{
extern bool s_flagInitSuccessDbClient;
extern bool s_errorInvalidFuncGroupIdDbClient;
extern bool s_errorUnrecoverableFuncGroupIdDbClient;
extern ProcessStateClientErrc s_errorCodeUnrecoverableFuncGroupIdDbClient;
extern bool s_errorInvalidProcessIdDbClient;
extern bool s_errorUnrecoverableProcessIdDbClient;
extern ProcessStateClientErrc s_errorCodeUnrecoverableProcessIdDbClient;

}  // namespace psc
}  // namespace exm

namespace tests
{
namespace componenttests
{

// clang-format off
/// @brief Factory Component Test
///
/// @page FactoryCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Factory_SCT
///      :id: TS_CT_FACTORY
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_FACTORY
///      :tags: 
///         test_classi_tree, 
///         test_equi_class, 
///         test_pairwise, 
///         test_decision_table,
///         test_boundary,
///         test_interface,
///         test_fault_inj,
///         test_req_based,
///         test_SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040,
///         test_SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
///         test_SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
///         no_test_SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
///         no_test_SWS_SAF_PHM_SHUTDOWN_00026,
///         no_test_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032,
///         no_test_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033,
///         no_test_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
///         no_test_SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039,
///         no_test_SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
///         no_test_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042,
///         no_test_SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
///         no_test_SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
///         no_test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043,
///         no_test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044,
///         no_test_SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045,
///         no_test_SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
///         no_test_SWS_SAF_SUPPORT_NO_WATCHDOG_00010,
///         no_test_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
///         test_TPS_MANI_03503,
///         test_TPS_MANI_03512,
///         test_TPS_MANI_03514,
///         test_TPS_MANI_03544,
///         no_test_TPS_MANI_03500,
///         no_test_TPS_MANI_03513,
///         no_test_TPS_MANI_03633,
///         no_test_SWS_PHM_00219,
///         no_test_SWS_PHM_01228,
///         no_test_SWS_PHM_01229
///
///      Following steps are common for all component testcases in factory.
///
///      **Test Scope**
///
///          - This component test is focusing on Factory component.
///          - The construction of object from configuration files ('VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/') is
///            tested.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Factory
///          - Interface Application (ifappl)
///          - Interface Execution Manager (ifexm)
///          - Inter-process communication (ipc)
///          - Supervision
///          - Logging
///          - Timers
///          - Package: flatcfg-lib
///          - Package: flatbuffers (generated code)
///
///          The following software components are mocked:
///
///          - Package: exm-processstate-client-lib (fault injection)
///          - Recovery 
///
///          Note:
///
///          - For *pairwise testing*, only relevant pairs of parameters are considered.
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class Factory_SCT : public ::testing::Test
{
public:
    Factory_SCT()
    {
    }
    void SetUp() override
    {
        exm::psc::s_flagInitSuccessDbClient = true;
        exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
        exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = false;
        exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = exm::psc::ProcessStateClientErrc::kGeneralError;
        exm::psc::s_errorInvalidProcessIdDbClient = false;
        exm::psc::s_errorUnrecoverableProcessIdDbClient = false;
        exm::psc::s_errorCodeUnrecoverableProcessIdDbClient = exm::psc::ProcessStateClientErrc::kGeneralError;

        flagTestReadiness = false;

        flatCfgPhm_p = new flatcfg::FlatCfg(flatbuffers::vrte::PHM{});
        if (flatCfgPhm_p == nullptr)
        {
            std::cout << "ERROR: Access to PHM FlatCfg failed." << std::endl;
            FAIL();
        }
    }
    void TearDown() override
    {
        processStates.clear();
        supervisedEntityIfIpcs.clear();
        supervisedEntityInterfaces.clear();
        checkpoints.clear();
        aliveSupervision.clear();
        logicalSupervision.clear();
        deadlineSupervision.clear();
        localSupervision.clear();
        globalSupervision.clear();
        notification.clear();

        if (flatCfgPhm_p != nullptr)
        {
            delete flatCfgPhm_p;
        }
    }
    ~Factory_SCT()
    {
    }

    const factory::MachineConfigFactory::SupervisionBufferConfig k_defaultBufferConfig{};
    flatcfg::FlatCfg* flatCfgPhm_p;
    bool flagTestReadiness;
    ifexm::ProcessStateReader processStateReader;
    ara::core::Vector<ifexm::ProcessState> processStates;
    ara::core::Vector<ifappl::CheckpointIpcServer> supervisedEntityIfIpcs;
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> supervisedEntityInterfaces;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    ara::core::Vector<supervision::Alive> aliveSupervision;
    ara::core::Vector<supervision::Logical> logicalSupervision;
    ara::core::Vector<supervision::Deadline> deadlineSupervision;
    ara::core::Vector<supervision::Local> localSupervision;
    ara::core::Vector<supervision::Global> globalSupervision;
    ara::core::Vector<recovery::Notification> notification;
    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory;

    bool hasAllSubstrings(const ara::core::String& f_fullString_r,
                          const ara::core::Vector<ara::core::String>& f_subStrings_r)
    {
        return std::all_of(f_subStrings_r.begin(), f_subStrings_r.end(),
                           [f_fullString_r](const auto& substring)
                           { return (f_fullString_r.find(substring) != ara::core::String::npos); });
    }

    void compareProcess(const ara::core::Vector<bosch::vrte::saf::ifexm::ProcessState*>& f_processStatesConstructed_r,
                        const ara::core::Vector<ara::core::String>& f_processNamesExpected_r)
    {
        // fetch constructed process
        ara::core::Vector<ara::core::String> refProcessNamesConstructed{};
        std::for_each(f_processStatesConstructed_r.begin(), f_processStatesConstructed_r.end(),
                      [&refProcessNamesConstructed](const auto& processState)
                      { refProcessNamesConstructed.push_back(ara::core::String(processState->getConfigName())); });
        std::sort(refProcessNamesConstructed.begin(), refProcessNamesConstructed.end());
        // compare constructed and expected
        auto processNamesExpected = f_processNamesExpected_r;
        std::sort(processNamesExpected.begin(), processNamesExpected.end());
        EXPECT_TRUE(refProcessNamesConstructed == processNamesExpected);
    }

    void compareFunctionGroup(const ara::core::Vector<int16_t>& f_funGroupStates_r, const std::size_t f_numFunGroup)
    {
        EXPECT_EQ(f_funGroupStates_r.size(), f_numFunGroup);
    }

    struct ProcessConfig
    {
        ara::core::String processName{""};
        bool isExm{false};
        ara::core::Vector<ifexm::ProcessCfg::ProcessExecutionError> executionErrors{};
    };

    bool compareProcessAttributes(const ifexm::ProcessState& f_procState_r, const ProcessConfig& f_processConfig_r)
    {
        bool isSuccess{true};
        isSuccess = isSuccess && (ara::core::String(f_procState_r.getConfigName()) == f_processConfig_r.processName);
        auto procId{f_procState_r.getProcessId()};
        isSuccess = isSuccess && (((f_processConfig_r.isExm == true) && (procId == -2)) ||
                                  ((f_processConfig_r.isExm == false) && (procId >= 0)));
        isSuccess = isSuccess && (f_procState_r.processExecutionErrors == f_processConfig_r.executionErrors);
        return isSuccess;
    }

    bool isInVector(ara::core::Vector<ifexm::ProcessState>& f_procStates_r, const ProcessConfig& f_processConfig_r)
    {
        const auto& procIt = std::find_if(f_procStates_r.begin(), f_procStates_r.end(),
                                          [f_processConfig_r, this](const auto& proc)
                                          { return compareProcessAttributes(proc, f_processConfig_r); });

        return (procIt != f_procStates_r.end());
    }

    struct IpcConfig
    {
        ara::core::Vector<ara::core::String> pathKeywords{};
        uint32_t countSwComponent{0U};
    };

    bool isInVector(ara::core::Vector<ifappl::CheckpointIpcServer>& f_ipcservers_r, const IpcConfig& f_ipcConfig_r)
    {
        const auto count = std::count_if(
            f_ipcservers_r.begin(), f_ipcservers_r.end(),
            [f_ipcConfig_r, this](const auto& ipcserver)
            { return hasAllSubstrings(ara::core::String(ipcserver.getPath()), f_ipcConfig_r.pathKeywords); });

        return (count == f_ipcConfig_r.countSwComponent);
    }

    struct InterfaceConfig
    {
        ara::core::Vector<ara::core::String> interfaceKeywords{};
        uint32_t countSwComponent{0U};
    };

    bool isInVector(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                    const InterfaceConfig& f_interfaceConfig_r)
    {
        const auto count = std::count_if(
            f_interfaces_r.begin(), f_interfaces_r.end(),
            [f_interfaceConfig_r, this](const auto& interface)
            { return hasAllSubstrings(interface.getInterfaceName(), f_interfaceConfig_r.interfaceKeywords); });

        return (count == f_interfaceConfig_r.countSwComponent);
    }

    struct CheckpointConfig
    {
        ara::core::String checkpointName{""};
        uint32_t checkpointId{0U};
        ara::core::String refProcessName{""};
    };

    bool isInVector(ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                    const CheckpointConfig& f_checkpointConfig_r)
    {
        const auto& checkpointIt = std::find_if(
            f_checkpoints_r.begin(), f_checkpoints_r.end(),
            [f_checkpointConfig_r](const auto& checkpoint)
            {
                return ((ara::core::String(checkpoint.getConfigName()) == f_checkpointConfig_r.checkpointName) &&
                        (checkpoint.getId() == f_checkpointConfig_r.checkpointId) &&
                        (checkpoint.getProcess()->getConfigName() == f_checkpointConfig_r.refProcessName));
            });

        return (checkpointIt != f_checkpoints_r.end());
    }

    struct AliveConfig
    {
        ara::core::String aliveName{""};
        uint32_t minIndications{0U};
        uint64_t maxIndications{UINT64_MAX};
        bool isMinCheckDisabled{false};
        bool isMaxCheckDisabled{false};
        timers::NanoSecondType referenceCycle{1U};
        uint32_t failedCyclesTolerance{0U};
        std::size_t numFunGrpStates{0U};
        ara::core::Vector<ara::core::String> refProcesses{};
    };

    bool isInVector(ara::core::Vector<supervision::Alive>& f_aliveArray_r, const AliveConfig& f_aliveConfig_r)
    {
        const auto& aliveIt =
            std::find_if(f_aliveArray_r.begin(), f_aliveArray_r.end(),
                         [f_aliveConfig_r](const auto& alive)
                         { return (ara::core::String(alive.getConfigName()) == f_aliveConfig_r.aliveName); });
        if (aliveIt == f_aliveArray_r.end())
        {
            return false;
        }

        EXPECT_EQ(aliveIt->k_minAliveIndications, f_aliveConfig_r.minIndications);
        EXPECT_EQ(aliveIt->k_maxAliveIndications, f_aliveConfig_r.maxIndications);

        EXPECT_EQ(aliveIt->k_isMinCheckDisabled, f_aliveConfig_r.isMinCheckDisabled);
        EXPECT_EQ(aliveIt->k_isMaxCheckDisabled, f_aliveConfig_r.isMaxCheckDisabled);

        EXPECT_EQ(aliveIt->k_aliveReferenceCycle, f_aliveConfig_r.referenceCycle);
        EXPECT_EQ(aliveIt->k_failedSupervisionCyclesTolerance, f_aliveConfig_r.failedCyclesTolerance);

        compareFunctionGroup(aliveIt->processTracker.k_activeFunctionGroupStates, f_aliveConfig_r.numFunGrpStates);
        compareProcess(aliveIt->processTracker.k_refProcesses, f_aliveConfig_r.refProcesses);

        return true;
    }

    struct DeadlineConfig
    {
        ara::core::String deadlineName{""};
        uint64_t minDeadline{0U};
        uint64_t maxDeadline{UINT64_MAX};
        bool isMinCheckDisabled{false};
        bool isMaxCheckDisabled{false};
        const char* sourceName{""};
        const char* targetName{""};
        std::size_t numFunGrpStates{0U};
        ara::core::Vector<ara::core::String> refProcesses{};
    };

    bool isInVector(ara::core::Vector<supervision::Deadline>& f_deadlineArray_r,
                    const DeadlineConfig& f_deadlineConfig_r)
    {
        const auto& deadlineIt =
            std::find_if(f_deadlineArray_r.begin(), f_deadlineArray_r.end(),
                         [f_deadlineConfig_r](const auto& deadline)
                         { return (ara::core::String(deadline.getConfigName()) == f_deadlineConfig_r.deadlineName); });
        if (deadlineIt == f_deadlineArray_r.end())
        {
            return false;
        }

        EXPECT_EQ(deadlineIt->k_minDeadline, f_deadlineConfig_r.minDeadline);
        EXPECT_EQ(deadlineIt->k_maxDeadline, f_deadlineConfig_r.maxDeadline);

        EXPECT_EQ(deadlineIt->k_isMinCheckDisabled, f_deadlineConfig_r.isMinCheckDisabled);
        EXPECT_EQ(deadlineIt->k_isMaxCheckDisabled, f_deadlineConfig_r.isMaxCheckDisabled);

        EXPECT_STREQ(deadlineIt->source_r.getConfigName(), f_deadlineConfig_r.sourceName);
        EXPECT_STREQ(deadlineIt->target_r.getConfigName(), f_deadlineConfig_r.targetName);

        compareFunctionGroup(deadlineIt->processTracker.k_activeFunctionGroupStates,
                             f_deadlineConfig_r.numFunGrpStates);
        compareProcess(deadlineIt->processTracker.k_refProcesses, f_deadlineConfig_r.refProcesses);

        return true;
    }

    using GraphNextElements = ara::core::Vector<ara::core::String>;

    struct LogicalConfig
    {
        ara::core::String logicalName{""};
        ara::core::Vector<ara::core::String> initialNodes{};
        ara::core::Vector<ara::core::String> finalNodes{};
        ara::core::Map<ara::core::String, GraphNextElements> graphMapExpected{};
        std::size_t numFunGrpStates{0U};
        ara::core::Vector<ara::core::String> refProcesses{};
    };

    using LogicalIterator = std::vector<bosch::vrte::saf::supervision::Logical,
                                        std::allocator<bosch::vrte::saf::supervision::Logical>>::iterator;

    void compareLogicalInitialNodes(ara::core::Vector<ara::core::String>& f_initialNodeNamesConstructed_r,
                                    const LogicalIterator& f_logicalIt_r, const LogicalConfig& f_logicalConfig_r)
    {
        // fetch constructed initial nodes
        std::for_each(f_logicalIt_r->graph_p->entries.begin(), f_logicalIt_r->graph_p->entries.end(),
                      [&f_initialNodeNamesConstructed_r](const auto& entry)
                      { f_initialNodeNamesConstructed_r.push_back(entry->getTrackedCheckpoint()->getConfigName()); });
        std::sort(f_initialNodeNamesConstructed_r.begin(), f_initialNodeNamesConstructed_r.end());
        // compare constructed and expected
        auto initialNodeNamesExpected = f_logicalConfig_r.initialNodes;
        std::sort(initialNodeNamesExpected.begin(), initialNodeNamesExpected.end());
        EXPECT_TRUE(f_initialNodeNamesConstructed_r == initialNodeNamesExpected);
    }

    void compareLogicalElements(const LogicalIterator& f_logicalIt_r, const LogicalConfig& f_logicalConfig_r,
                                ara::core::Vector<ara::core::String>& f_finalNodeNamesConstructed_r)
    {
        for (auto& element : f_logicalIt_r->graph_p->elements)
        {
            // check element
            const ara::core::String elementName(element.getTrackedCheckpoint()->getConfigName());
            auto it = f_logicalConfig_r.graphMapExpected.find(elementName);
            auto isElementFound = (it != f_logicalConfig_r.graphMapExpected.end());
            EXPECT_TRUE(isElementFound);

            // check valid next elements
            if (isElementFound)
            {
                // fetch constructed nextElements
                ara::core::Vector<ara::core::String> nextElementNamesConstructed{};
                std::for_each(
                    element.validNextElements.begin(), element.validNextElements.end(),
                    [&nextElementNamesConstructed](const auto& nextElement)
                    { nextElementNamesConstructed.push_back(nextElement->getTrackedCheckpoint()->getConfigName()); });
                std::sort(nextElementNamesConstructed.begin(), nextElementNamesConstructed.end());

                // compare constructed and expected
                auto nextElementNamesExpected = it->second;
                std::sort(nextElementNamesExpected.begin(), nextElementNamesExpected.end());

                EXPECT_TRUE(nextElementNamesConstructed == nextElementNamesExpected);

                // fetch constructed final nodes
                if (nextElementNamesConstructed.size() == 0)
                {
                    f_finalNodeNamesConstructed_r.push_back(elementName);
                }
            }
        }
    }

    void compareLogicalFinalNodes(ara::core::Vector<ara::core::String>& f_finalNodeNamesConstructed_r,
                                  const LogicalIterator& f_logicalIt_r, const LogicalConfig& f_logicalConfig_r)
    {
        std::sort(f_finalNodeNamesConstructed_r.begin(), f_finalNodeNamesConstructed_r.end());
        // compare constructed and expected
        auto finalNodeNamesExpected = f_logicalConfig_r.finalNodes;
        std::sort(finalNodeNamesExpected.begin(), finalNodeNamesExpected.end());
        EXPECT_TRUE(f_finalNodeNamesConstructed_r == finalNodeNamesExpected);

        // check function group and process
        compareFunctionGroup(f_logicalIt_r->processTracker.k_activeFunctionGroupStates,
                             f_logicalConfig_r.numFunGrpStates);
        compareProcess(f_logicalIt_r->processTracker.k_refProcesses, f_logicalConfig_r.refProcesses);
    }

    bool isInVector(ara::core::Vector<supervision::Logical>& f_logicalArray_r, const LogicalConfig& f_logicalConfig_r)
    {
        const auto& logicalIt =
            std::find_if(f_logicalArray_r.begin(), f_logicalArray_r.end(),
                         [f_logicalConfig_r](const auto& logical)
                         { return (ara::core::String(logical.getConfigName()) == f_logicalConfig_r.logicalName); });
        if (logicalIt == f_logicalArray_r.end())
        {
            return false;
        }

        ara::core::Vector<ara::core::String> initialNodeNamesConstructed{};
        ara::core::Vector<ara::core::String> finalNodeNamesConstructed{};

        compareLogicalInitialNodes(initialNodeNamesConstructed, logicalIt, f_logicalConfig_r);
        compareLogicalElements(logicalIt, f_logicalConfig_r, finalNodeNamesConstructed);
        compareLogicalFinalNodes(finalNodeNamesConstructed, logicalIt, f_logicalConfig_r);

        return true;
    }

    using ElementarySupNames = ara::core::Vector<ara::core::String>;

    struct LocalConfig
    {
        ara::core::Vector<ara::core::String> localKeywords{};
        ara::core::Vector<ElementarySupNames> childElemSupGroups{};
    };

    bool compareChildElementarySupervisions(
        ara::core::Vector<ara::core::String>& f_childElemSupConstructed_r,
        ara::core::Vector<ara::core::Vector<ara::core::String>> f_childElemSupGroups)
    {
        std::sort(f_childElemSupConstructed_r.begin(), f_childElemSupConstructed_r.end());
        for (const auto& childElemSupSingleSet : f_childElemSupGroups)
        {
            auto childElemSupExpected = childElemSupSingleSet;
            std::sort(childElemSupExpected.begin(), childElemSupExpected.end());

            if (f_childElemSupConstructed_r == childElemSupExpected)
            {
                return true;
            }
        }
        return false;
    }

    bool isInVector(ara::core::Vector<supervision::Local>& f_localSupArray_r, const LocalConfig& f_localConfig_r)
    {
        bool found{false};
        for (const auto& local : f_localSupArray_r)
        {
            if (hasAllSubstrings(ara::core::String(local.getConfigName()), f_localConfig_r.localKeywords))
            {
                // check child supervisions of local supervision
                ara::core::Vector<ara::core::String> childElemSupConstructed{};
                const auto& registeredEvents = local.registeredSupervisionEvents;

                std::for_each(registeredEvents.begin(), registeredEvents.end(),
                              [&childElemSupConstructed](const auto& event)
                              { childElemSupConstructed.push_back(event.first->getConfigName()); });
                EXPECT_TRUE(
                    compareChildElementarySupervisions(childElemSupConstructed, f_localConfig_r.childElemSupGroups));
                found = true;
                // Multiple local supervisions need to be found.
            }
        }
        return found;
    }

    using LocalSupervisionCountPair = std::pair<ara::core::Vector<ara::core::String>, uint32_t>;

    struct GlobalConfig
    {
        ara::core::String globalName{""};
        ara::core::Vector<LocalSupervisionCountPair> childLocalSupGroups{};
        ara::core::Vector<timers::NanoSecondType> expiredTolerances{};
        std::size_t numFunGrpStates{0U};
    };

    bool compareChildLocalSupervisions(ara::core::Vector<ara::core::String>& f_childLocalSupConstructed_r,
                                       ara::core::Vector<LocalSupervisionCountPair> f_childLocalSupGroups)
    {
        uint32_t countMatchedLocalSupActual{0U};
        uint32_t countMatchedLocalSupExpected{0U};
        // check keywords of local supervision with fullname of local supervision
        for (auto& childSingleLocalSupPair : f_childLocalSupGroups)
        {
            uint32_t countOccurrenceSingleLocalSup{0U};
            for (auto& childFullName : f_childLocalSupConstructed_r)
            {
                if (hasAllSubstrings(childFullName, childSingleLocalSupPair.first))
                {
                    countOccurrenceSingleLocalSup++;
                    countMatchedLocalSupActual++;
                }
            }
            countMatchedLocalSupExpected += childSingleLocalSupPair.second;
            EXPECT_EQ(childSingleLocalSupPair.second, countOccurrenceSingleLocalSup);
        }
        return (countMatchedLocalSupActual == countMatchedLocalSupExpected);
    }

    bool isInVector(ara::core::Vector<supervision::Global>& f_globals_r, const GlobalConfig& f_globalConfig_r)
    {
        const auto& globalIt =
            std::find_if(f_globals_r.begin(), f_globals_r.end(),
                         [f_globalConfig_r](const auto& global)
                         { return (ara::core::String(global.getConfigName()) == f_globalConfig_r.globalName); });
        if (globalIt == f_globals_r.end())
        {
            return false;
        }

        EXPECT_TRUE(globalIt->k_expiredTolerances == f_globalConfig_r.expiredTolerances);
        compareFunctionGroup(globalIt->k_refFuntionGroupStates, f_globalConfig_r.numFunGrpStates);

        // check child supervisions of global supervision
        // fetch constructed child local supervisions
        ara::core::Vector<ara::core::String> childLocalSupConstructed{};
        const auto& registeredEvents = globalIt->localStatusOverTime;
        std::for_each(registeredEvents.begin(), registeredEvents.end(),
                      [&childLocalSupConstructed](const auto& event)
                      { childLocalSupConstructed.push_back(event.first->getConfigName()); });

        EXPECT_TRUE(compareChildLocalSupervisions(childLocalSupConstructed, f_globalConfig_r.childLocalSupGroups));

        return true;
    }

    struct NotificationConfig
    {
        ara::core::String notificationName{""};
        ara::core::Vector<ara::core::String> linkedGlobalNamesExpected{};
        timers::NanoSecondType timeout{0U};
    };

    bool isInVector(ara::core::Vector<recovery::Notification>& f_notification_r,
                    ara::core::Vector<supervision::Global>& f_globals_r,
                    const NotificationConfig& f_notificationConfig_r)
    {
        const auto& notificationIt =
            std::find_if(f_notification_r.begin(), f_notification_r.end(),
                         [f_notificationConfig_r](const auto& notification)
                         { return (notification.getConfigName() == f_notificationConfig_r.notificationName); });
        if (notificationIt == f_notification_r.end())
        {
            return false;
        }

        EXPECT_EQ(notificationIt->k_notificationConfig.timeout, f_notificationConfig_r.timeout);

        // check linked global supervision
        ara::core::Vector<ara::core::String> globalsLinkedActual{};
        for (auto& global : f_globals_r)
        {
            const auto& registedNotificationIt = std::find_if(
                global.registeredRecoveryNotifications.begin(), global.registeredRecoveryNotifications.end(),
                [f_notificationConfig_r](const auto& notification_p)
                { return (notification_p->getConfigName() == f_notificationConfig_r.notificationName); });

            if (registedNotificationIt != global.registeredRecoveryNotifications.end())
            {
                globalsLinkedActual.push_back(global.getConfigName());
            }
        }
        return (globalsLinkedActual == f_notificationConfig_r.linkedGlobalNamesExpected);
    }

    bool initializeFlatCfgFactory(const ara::core::String f_nameSwCluster)
    {
        flatCfgFactory = std::make_unique<factory::FlatCfgFactory>(k_defaultBufferConfig);
        return flatCfgFactory->init(*flatCfgPhm_p, f_nameSwCluster);
    }
    bool prepareProcessState()
    {
        return flatCfgFactory->createProcessStates(processStates, processStateReader);
    }
    bool prepareSupervisedEntityIfIpcs()
    {
        return flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs);
    }
    bool prepareSupervisedEntityIf()
    {
        return (prepareProcessState() && prepareSupervisedEntityIfIpcs() &&
                flatCfgFactory->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs,
                                                         processStates));
    }
    bool prepareSupervisionCheckpoints()
    {
        return (prepareSupervisedEntityIf() &&
                flatCfgFactory->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces, processStates));
    }
    bool prepareElementarySupervisions()
    {
        return (prepareSupervisionCheckpoints() &&
                flatCfgFactory->createAliveSupervisions(aliveSupervision, checkpoints, processStates) &&
                flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates) &&
                flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    }
    bool prepareLocalSupervisions()
    {
        return (prepareElementarySupervisions() &&
                flatCfgFactory->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                        logicalSupervision));
    }
    bool prepareGlobalSupervisions()
    {
        return (prepareLocalSupervisions() &&
                flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    }

    int createSharedMemory(const ara::core::String& f_duplicateIpcPath_r)
    {
        const char* duplicateIpcPath = f_duplicateIpcPath_r.c_str();
        int fileDesc = shm_open(duplicateIpcPath, O_CREAT | O_RDWR, 0666);
        EXPECT_NE(fileDesc, -1);
        return fileDesc;
    }

    void removeSharedMemory(const ara::core::String& f_duplicateIpcString_r, int f_fileDesc)
    {
        EXPECT_NE(close(f_fileDesc), -1);
        EXPECT_NE(shm_unlink(f_duplicateIpcString_r.c_str()), -1);
    }

    static const std::string& getBaseEcuCfgPath(void)
    {
        static const std::string baseEcuCfgPath{getenv(getEcuCfgVar())};
        return baseEcuCfgPath;
    }

    static const char* getEcuCfgVar(void)
    {
        static const char* ecuCfgVar{"ECUCFG_ENV_VAR_ROOTFOLDER"};
        return ecuCfgVar;
    }

    void setEcuCfgFolder(std::string f_folder)
    {
        if (f_folder.at(0) == '/')
        {
            ASSERT_EQ(setenv(getEcuCfgVar(), f_folder.c_str(), 1), 0);
        }
        else
        {
            std::string configFolder{getBaseEcuCfgPath() + "/" + f_folder};
            ASSERT_EQ(setenv(getEcuCfgVar(), configFolder.c_str(), 1), 0);
        }
    }
};

class Factory_SCT_ExistingConfig : public Factory_SCT
{
public:
    Factory_SCT_ExistingConfig() : Factory_SCT()
    {
    }

    void SetUp() override
    {
        Factory_SCT::SetUp();

        bool flagTestReadiness = false;
        ara::core::Result<ara::core::Vector<ara::core::String>> listSwClustersPhm = flatCfgPhm_p->getSwClusterList();
        if (!listSwClustersPhm)
        {
            std::cout << "ERROR: Getting the list of PHM SW Clusters failed with error: "
                      << listSwClustersPhm.Error().Message() << std::endl;
        }
        else if (listSwClustersPhm.Value().empty())
        {
            std::cout << "ERROR: No SW Cluster is found in PHM." << std::endl;
        }
        else
        {
            flagTestReadiness = true;
        }
        ASSERT_TRUE(flagTestReadiness);
    }
};
class Factory_SCT_DefaultConfig : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_DefaultConfig() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("default");
    }
};

class Factory_SCT_NonExistingConfig : public Factory_SCT
{
public:
    Factory_SCT_NonExistingConfig() : Factory_SCT()
    {
        setEcuCfgFolder("non_existing_folder");
    }
};

class Factory_SCT_MaxBufferSettingsConfig : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_MaxBufferSettingsConfig() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("max_buffer_settings");
    }
};

class Factory_SCT_MinBufferSettingsConfig : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_MinBufferSettingsConfig() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("min_buffer_settings");
    }
};

class Factory_SCT_NoMachineConfig : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_NoMachineConfig() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("no_machine_config");
    }
};

class Factory_SCT_PhmConfigOnly : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_PhmConfigOnly() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("phm_config_but_no_watchdog_config");
    }
};

class Factory_SCT_WatchdogConfigOnly : public Factory_SCT_ExistingConfig
{
public:
    Factory_SCT_WatchdogConfigOnly() : Factory_SCT_ExistingConfig()
    {
        setEcuCfgFolder("watchdog_config_but_no_phm_config");
    }
};

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Initialization
///      ----------------------
///
///      **Test Method**
///          - Interface Test
///          - Classification Tree
///          - Equivalence Class
///          - Fault Injection
///
///      **Test Scope**
///
///          Initialization of factory component (:ref:`factory-init-flatcfg`)
///
///      **Test Design**
///
///          Tested Interfaces
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::FlatCfgFactory()`
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::~FlatCfgFactory()`
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::init()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-init-classi-tree.puml
///
///          Equivalence Class Partitions
///
///          +-----------+-----------+-----------------------------------------+
///          | Input     | Partition | Value                                   |
///          +===========+===========+=========================================+
///          | SwCluster | valid     | CT_MultipleInterfaceSupervisionRecovery |
///          |           +-----------+-----------------------------------------+
///          |           | invalid   | C_MultipleInterfaceSupervisionRecovery  |
///          +-----------+-----------+-----------------------------------------+
///
///             - SwCluster is a configuration element.
///
///      **Test Coverage**
///
///          +---------------------------------------------------+----------+--------------+--------------------------+-----------------+
///          | Test                                              | TestStep | EC:SwCluster | CT nodes                 | Fault Injection |
///          +===================================================+==========+==============+==========================+=================+
///          | `SwCluster1_InitializeSuccessfully`_              | 1        | valid        | SuccessfulInitialization |                 |
///          +---------------------------------------------------+----------+--------------+--------------------------+-----------------+
///          | `SwCluster1_FailToInitializeInvalidSwCluster`_,   | 1        | invalid      | FailedInitialization     |     true        | 
///          | `SwCluster1_FailToInitializeDatabaseClientError`_ |          |              |                          |                 | 
///          +---------------------------------------------------+----------+--------------+--------------------------+-----------------+
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesInitialization
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @page FactoryCompTestCasesInitialization
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_InitializeSuccessfully`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///    1      Load a valid SwCluster which is configured              Factory is initialized successfully.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_InitializeSuccessfully)
{
    // 1
    const ara::core::String swCluster{"CT_MultipleInterfaceSupervisionRecovery"};
    ara::core::Result<std::shared_ptr<void>> result = flatCfgPhm_p->load(swCluster);
    ASSERT_TRUE(result.HasValue());
    ASSERT_TRUE(initializeFlatCfgFactory(swCluster));
}

/// @page FactoryCompTestCasesInitialization
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToInitializeInvalidSwCluster`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///    1      Load an invalid SwCluster which is not configured       Factory failed to initialize.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToInitializeInvalidSwCluster)
{
    // 1
    const ara::core::String swCluster{"C_MultipleInterfaceSupervisionRecovery"};
    ara::core::Result<std::shared_ptr<void>> result = flatCfgPhm_p->load(swCluster);
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<std::int32_t>(flatcfg::FlatCfgErrorCode::kInvalidSWCLName));
    ASSERT_FALSE(initializeFlatCfgFactory(swCluster));
}

/// @page FactoryCompTestCasesInitialization
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToInitializeDatabaseClientError`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Load a valid SwCluster which is configured
///    1      Simulate initialization failure for DatabaseClient      Factory failed to initialize.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToInitializeDatabaseClientError)
{
    // Setup
    const ara::core::String swCluster{"CT_MultipleInterfaceSupervisionRecovery"};
    ara::core::Result<std::shared_ptr<void>> result = flatCfgPhm_p->load(swCluster);
    ASSERT_TRUE(result.HasValue());

    // 1
    exm::psc::s_flagInitSuccessDbClient = false;
    ASSERT_FALSE(initializeFlatCfgFactory(swCluster));
}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Construct Process
///      -------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Classification Tree
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of process states in factory component (:ref:`seq-construct-workers-process-state`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createProcessStates()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-process-classi-tree.puml
///
///          Equivalence Class / Boundary Value Analysis
///
///          +-----------------------+------------------+---------------+--------------------------------------------------------+
///          | Configuration         | Partition        | Value         | Configuration                                          | 
///          | Parameter             |                  |               |                                                        |  
///          +=======================+==================+===============+========================================================+
///          | ProcessExecutionError | | mid            | | 100         | | phm_sc1_se1->startupconfig->ProcessExecutionErrorMid |
///          |                       | | min            | | 1           | | phm_sc1_se1->startupconfig->ProcessExecutionErrorMin |
///          |                       | | max            | | 4294967295  | | phm_sc1_se1->startupconfig->ProcessExecutionErrorMax |
///          |                       | | not_configured | | 0           | | phm_sc1_se2->startupconfig                           |
///          +-----------------------+------------------+---------------+--------------------------------------------------------+
///
///      **Test Coverage**
///
///          +-------------------------------------------------------------------------+--------------------------------------------------+
///          | Testcase                                                                | Test methods                                     |
///          +=========================================================================+==================================================+
///          | `SwCluster1_ConstructProcessStatesSuccessfully`_                        | | - Equivalence:                                 |
///          |                                                                         | |   - ProcessExecutionError: mid, not_configured |
///          |                                                                         | | - Boundary Value Analysis:                     |
///          |                                                                         | |   - ProcessExecutionError: min, max            |
///          |                                                                         | | - Classification Tree:                         |
///          |                                                                         | |   - SuccessfulConstruction                     |
///          |                                                                         | |   - MultipleProcesses                          |
///          |                                                                         | |   - NonExmProcess                              |
///          |                                                                         | |   - ExmProcess                                 |
///          |                                                                         | | - Interface Testing                            |
///          +-------------------------------------------------------------------------+--------------------------------------------------+
///          | `SwCluster2_ConstructProcessStatesSuccessfully`_,                       | | - Classification Tree:                         |
///          |                                                                         | |   - SingleProcess                              |
///          |                                                                         | | - Interface Testing                            |
///          +-------------------------------------------------------------------------+--------------------------------------------------+
///          | `SwCluster1_FailToConstructProcessStatesInsufficientMemory`_,           | | - Classification Tree:                         |
///          | `SwCluster1_FailToConstructProcessStatesInvalidProcessId`_,             | |   - FailedConstruction                         |
///          | `SwCluster1_FailToConstructProcessStatesInvalidFuncGroupId`_,           | | - Fault Injection                              |
///          | `SwCluster1_FailToConstructProcessStatesUnrecoverableErrorProcessId`_,  | | - Interface Testing                            |
///          | `SwCluster1_FailToConstructProcessStatesUnrecoverableErrorFuncGroupId`_ | |                                                |
///          +-------------------------------------------------------------------------+--------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructProcess
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster1_ConstructProcessStatesSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Initialize factory.                                   | Initialization is successful.
///    1      | Construct process states                              | Construction of processes is successful.
///           | Note: ProcessId is not configured.                    | Number of process states: 5
///    2      | Configure Process States:                             | "phm_sc1_se1", "phm_sc1_se2",
///           |  process=phm_sc1_se1                                  | "phm_sc1_se3_exm1", "phm_sc1_se4_exm2" and
///           |  process=phm_sc1_se2                                  | "stm_fake_process" are constructed.
///           |  process=phm_sc1_se3_exm1                             | Supervision parameters are set according to
///           |  process=phm_sc1_se4_exm2                             | forwarded configuration values.
///           |  process=stm_fake_process                             |
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructProcessStatesSuccessfully)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    uint16_t numProcesses{5};
    ASSERT_TRUE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    ASSERT_EQ(processStates.size(), numProcesses);

    // 2
    ASSERT_TRUE(isInVector(processStates,
                           {/*processName*/ "phm_sc1_se1", /*isEXM*/ false, /*executionErrors*/ {100, 1, 4294967295}}));
    ASSERT_TRUE(isInVector(processStates,
                           {/*processName*/ "phm_sc1_se2", /*isEXM*/ false, /*executionErrors*/ {100, 1, 4294967295}}));
    ASSERT_TRUE(
        isInVector(processStates, {/*processName*/ "phm_sc1_se3_exm1", /*isEXM*/ true, /*executionErrors*/ {0}}));
    ASSERT_TRUE(
        isInVector(processStates, {/*processName*/ "phm_sc1_se4_exm2", /*isEXM*/ true, /*executionErrors*/ {0}}));
    ASSERT_TRUE(isInVector(processStates,
                           {/*processName*/ "stm_fake_process", /*isEXM*/ false, /*executionErrors*/ {0, 0, 0}}));
}

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster2_ConstructProcessStatesSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Initialize factory.                                   | Initialization is successful.
///    1      | Construct process states                              | Construction of processes is successful.
///           | Note: ProcessId is not configured.                    | Number of process states: 1
///    2      | Configure Process States:                             | "phm_sc2_se1" is constructed.
///           |  process=phm_sc2_se1                                  | Supervision parameters are set according to
///           |                                                       | forwarded configuration values.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster2_ConstructProcessStatesSuccessfully)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervision"));

    // 1
    ASSERT_TRUE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    ASSERT_EQ(processStates.size(), 1);

    // 2
    ASSERT_TRUE(isInVector(processStates,
                           {/*processName*/ "phm_sc2_se1", /*isEXM*/ false, /*executionErrors*/ {100, 100, 100}}));
}

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructProcessStatesInsufficientMemory`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory.                                     Initialization is successful.
///    1      Simulate insufficient memory for 5th process            Construction of process failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructProcessStatesInsufficientMemory)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifexm::ProcessState) * 5;
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    s_mockNewfailNewOperation = false;
}

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructProcessStatesInvalidProcessId`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory.                                     Initialization is successful.
///    1      Simulate invalid process id for all processes           Construction of process failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructProcessStatesInvalidProcessId)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    exm::psc::s_errorInvalidProcessIdDbClient = true;
    exm::psc::s_errorUnrecoverableProcessIdDbClient = false;
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
}

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructProcessStatesInvalidFuncGroupId`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory.                                     Initialization is successful.
///    1      Simulate invalid function group id for all processes    Construction of process failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructProcessStatesInvalidFuncGroupId)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    exm::psc::s_errorInvalidFuncGroupIdDbClient = true;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = false;
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
}

class Factory_Parameterized_UT : public ::testing::WithParamInterface<exm::psc::ProcessStateClientErrc>,
                                 public Factory_SCT_DefaultConfig
{
};

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructProcessStatesUnrecoverableErrorProcessId`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory.                                     Initialization is successful.
///    1      Simulate unrecoverable error while reading process id
///   Run 1   kGeneralError                                           Construction of process failed.
///   Run 2   kCommunicationError                                     Construction of process failed.
///   Run 3   kPosixProcessOverflow                                   Construction of process failed.
///   Run 4   kNoOsInteraction                                        Construction of process failed.
///   Run 5   kNoStateManagement                                      Construction of process failed.
///   Run 6   kNoExmConfiguration                                     Construction of process failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_P(Factory_Parameterized_UT, SwCluster1_FailToConstructProcessStatesUnrecoverableErrorProcessId)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    exm::psc::s_errorInvalidProcessIdDbClient = false;
    exm::psc::s_errorUnrecoverableProcessIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableProcessIdDbClient = GetParam();
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
}

/// @page FactoryCompTestCasesConstructProcess
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructProcessStatesUnrecoverableErrorFuncGroupId`
///
/// ========= ============================================================ ============================================
/// Test Step Inputs                                                       Expected Results
/// ========= ============================================================ ============================================
///  Setup    Initialize factory.                                          Initialization is successful.
///    1      Simulate unrecoverable error while reading function group id
///   Run 1   kGeneralError                                                Construction of process failed.
///   Run 2   kCommunicationError                                          Construction of process failed.
///   Run 3   kPosixProcessOverflow                                        Construction of process failed.
///   Run 4   kNoOsInteraction                                             Construction of process failed.
///   Run 5   kNoStateManagement                                           Construction of process failed.
///   Run 6   kNoExmConfiguration                                          Construction of process failed.
/// ========= ============================================================ ============================================
///
/// @endverbatim
/// @}
TEST_P(Factory_Parameterized_UT, SwCluster1_FailToConstructProcessStatesUnrecoverableErrorFuncGroupId)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = GetParam();
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
}

INSTANTIATE_TEST_CASE_P(FailToConstructProcessStates, Factory_Parameterized_UT,
                        ::testing::Values(exm::psc::ProcessStateClientErrc::kGeneralError,
                                          exm::psc::ProcessStateClientErrc::kCommunicationError,
                                          exm::psc::ProcessStateClientErrc::kPosixProcessOverflow,
                                          exm::psc::ProcessStateClientErrc::kNoOsInteraction,
                                          exm::psc::ProcessStateClientErrc::kNoStateManagement,
                                          exm::psc::ProcessStateClientErrc::kNoExmConfiguration),
                        [](const ::testing::TestParamInfo<Factory_Parameterized_UT::ParamType>& info)
                        {
                            const std::string name = "ErrorCode" + std::to_string(static_cast<int>(info.param));
                            return name;
                        });

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Supervised Entity IPCs and Interfaces
///      ---------------------------------------------
///
///      **Test Method**
///          - Interface Test
///          - Classification Tree
///          - Pairwise Testing
///          - Decision Table
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of IPCs and interfaces in factory component (:ref:`seq-construct-workers-ipc-server` and
///          :ref:`seq-construct-workers-supervised-entity-if`) 
///
///      **Test Design**
///
///          Tested Interfaces
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createSupervisedEntityIfIpcs()`
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createSupervisedEntityIf()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-ipc-interface-classi-tree.puml
///
///          Pairwise Testing Parameters
///
///          +-------------+--------------------------------------------+
///          | Parameter   | Values                                     |
///          +=============+============================================+
///          | Process     | phm_sc1_se1, phm_sc1_se2, phm_sc1_se3_exm1 |
///          +-------------+--------------------------------------------+
///          | Prototype   | Prototype0, Prototype1                     |
///          +-------------+--------------------------------------------+
///          | SwComponent | swComponent, swComponentA, swComponentB    |
///          +-------------+--------------------------------------------+
///
///             - Process, Prototype and SwComponent are configuration elements.
///             - Above parameters are used to generate input set/pair for decision table's inputs.
///
///          Decision Table
///
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | DT Id | Process          | Prototype  | SwComponent  | Expected Results                                                                                   |
///          +=======+==================+============+==============+====================================================================================================+
///          | 1     | phm_sc1_se1      | Prototype0 | swComponentA | Keywords "phm_sc1_se1" and hash value of instance specifier are found in ipc/interface paths.      |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | 2     | phm_sc1_se1      | Prototype0 | swComponentB | Keywords "phm_sc1_se1" and hash value of instance specifier are found in ipc/interface paths.      |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | 3     | phm_sc1_se1      | Prototype1 | swComponentA | Keywords "phm_sc1_se1" and hash value of instance specifier are found in ipc/interface paths.      |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | 4     | phm_sc1_se2      | Prototype0 | swComponent  | Keywords "phm_sc1_se2" and hash value of instance specifier are found in ipc/interface paths.      |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | 5     | phm_sc1_se2      | Prototype1 | swComponent  | Keywords "phm_sc1_se2" and hash value of instance specifier are found in ipc/interface paths.      |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///          | 6     | phm_sc1_se3_exm1 | Prototype0 | swComponent  | Keywords "phm_sc1_se3_exm1" and hash value of instance specifier are found in ipc/interface paths. |
///          +-------+------------------+------------+--------------+----------------------------------------------------------------------------------------------------+
///
///             - Note: The goal of pairwise testing here is to check how each parameter influences and creates unique
///               ipc/interface path. All possible combinations are not exhaustively covered. e.g, Pair of (phm_sc1_se3_exm1, 
///               Prototype1, swComponentA) is not required to be covered here.
///
///      **Test Coverage**
///
///          +--------------------------------------------------------------------------+----------+-------------+------------------------+-----------------+
///          | Test                                                                     | TestStep | DT Id       | CT nodes               | Fault Injection |
///          +==========================================================================+==========+=============+========================+=================+
///          | `SwCluster1_ConstructSupervisedEntityIfIpcsSuccessfully`_                | 2        | 1,2,3,4,5,6 | SuccessfulConstruction |                 |
///          +--------------------------------------------------------------------------+----------+-------------+------------------------+-----------------+
///          | `SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory`_,   | 1        |             | FailedConstruction     |     true        |
///          | `SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory`_ |          |             |                        |                 |
///          +--------------------------------------------------------------------------+----------+-------------+------------------------+-----------------+
///          | `SwCluster1_ConstructSupervisedEntityInterfacesSuccessfully`_            | 2        | 1,2,3,4,5,6 | SuccessfulConstruction |                 |
///          +--------------------------------------------------------------------------+----------+-------------+------------------------+-----------------+
///          | `SwCluster1_FailToConstructSupervisedEntityInterfaces`_                  | 1        |             | FailedConstruction     |     true        |
///          +--------------------------------------------------------------------------+----------+-------------+------------------------+-----------------+
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructIpcInterface
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @page FactoryCompTestCasesConstructIpcInterface
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster1_ConstructSupervisedEntityIfIpcsSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Initialize factory.                                   | Initialization is successful.
///    1      | Construct supervised interface IPC objects            | Construction of IPCs is successful.
///           | Note: Supervised entity Id is not configured.         | Number of supervised entity IPCs: 8
///    2      | Configure Process, Prototype and SwComponent as       | Specified keyword pairs are found in IPC path
///           | specified in decision table:                          | as specified in Expected Results of decision
///           |  DT Id: 1,2,3,4,5,6                                   | table.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructSupervisedEntityIfIpcsSuccessfully)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // 1
    uint16_t numIpcs{8};
    ASSERT_TRUE(flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    ASSERT_EQ(supervisedEntityIfIpcs.size(), numIpcs);

    // 2
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se1", "30fe8539cb8139a4"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se1", "f41b3ac91337f92f"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se1", "b4eba42831a35a6d"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se2", "5762e7e5c9a1fd7d"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se2", "426659919f640de8"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se3_exm1", "cec4e3a73e14d01a"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"phm_sc1_se4_exm2", "689d65878fe5ec01"},
                                                    /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityIfIpcs, {/*ipcPathKeywords*/ {"stm_fake_process", "24b3f07a9e70fea1"},
                                                    /*countSwComponent*/ 1}));
}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory)
{
    // start_SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::CheckpointIpcServer) * 8;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory
}
/// @page FactoryCompTestCasesConstructIpcInterface
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory
///        :end-before: end_SwCluster1_FailToConstructSupervisedEntityIfIpcsInsufficientMemory
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory)
{
    // start_SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));

    // Simulate duplicate shared memory
    ara::core::String sharedMemoryPath("/phm_phm_sc1_se2_5762e7e5c9a1fd7d");
    auto fileDesc = createSharedMemory(sharedMemoryPath);

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 0U);

    // Cleaning
    removeSharedMemory(sharedMemoryPath, fileDesc);
    // end_SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory
}
/// @page FactoryCompTestCasesConstructIpcInterface
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory
///        :end-before: end_SwCluster1_FailToConstructSupervisedEntityIfIpcsDuplicateSharedMemory
///
/// @endverbatim
/// @}

/// @page FactoryCompTestCasesConstructIpcInterface
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster1_ConstructSupervisedEntityInterfacesSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Initialize factory.                                   | Initialization is successful. Construction of
///           | Prepare process states and supervisted entity IPCs.   | process states and IPCs is successful.
///    1      | Construct supervised entity interface objects         | Construction of supervised entity interface is
///           | Note: Supervised entity Id is not configured.         | successful.
///           |                                                       | Number of supervised entity interfaces: 8
///    2      | Configure Process, Prototype and SwComponent as       | Specified keyword pairs are found in interface
///           | specified in decision table:                          | path as specified in Expected Results of
///           |  DT Id: 1,2,3,4,5,6                                   | decision table.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructSupervisedEntityInterfacesSuccessfully)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareProcessState());
    ASSERT_TRUE(prepareSupervisedEntityIfIpcs());

    // 1
    uint16_t numInterfaces{8};
    ASSERT_TRUE(
        flatCfgFactory->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates));
    ASSERT_EQ(supervisedEntityInterfaces.size(), numInterfaces);

    // 2
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se1", "30fe8539cb8139a4"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se1", "f41b3ac91337f92f"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se1", "b4eba42831a35a6d"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se2", "5762e7e5c9a1fd7d"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se2", "426659919f640de8"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se3_exm1", "cec4e3a73e14d01a"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"phm_sc1_se4_exm2", "689d65878fe5ec01"}, /*countSwComponent*/ 1}));
    ASSERT_TRUE(isInVector(supervisedEntityInterfaces,
                           {/*interfaceKeywords*/ {"stm_fake_process", "24b3f07a9e70fea1"}, /*countSwComponent*/ 1}));
}

/// @page FactoryCompTestCasesConstructIpcInterface
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructSupervisedEntityInterfaces`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory and prepare process and Ipc.         Processes and IPCs are constructed.
///    1      Simulate insufficient memory for 8th interface          Construction of interface failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructSupervisedEntityInterfaces)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareProcessState());
    ASSERT_TRUE(prepareSupervisedEntityIfIpcs());

    // 1
    supervisedEntityIfIpcs.clear();
    for (uint8_t index{0U}; index < 8; index++)
    {
        supervisedEntityIfIpcs.emplace_back();
    }
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::SupervisedEntityIfDaemon) * 8;
    ASSERT_FALSE(
        flatCfgFactory->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates));
    s_mockNewfailNewOperation = false;
}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Supervision Checkpoints
///      -------------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Pairwise Testing
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of supervision checkpoints in factory component (:ref:`seq-construct-workers-checkpoints`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createSupervisionCheckpoints()`
///
///          Equivalence Class / Boundary Value Analysis
///
///          +----------------+-----------+---------------+------------------------------------+
///          | Configuration  | Partition | Value         | Configuration                      | 
///          | Parameter      |           |               |                                    |  
///          +================+===========+===============+====================================+
///          | CheckpointId   | | mid     | | 11          | | svcp_sc1_se1_prt0_alv_11         |
///          |                | | min     | | 0           | | svcp_sc1_se1_prt0_alv_0          |
///          |                | | max     | | 4294967295  | | svcp_sc1_se1_prt0_alv_4294967295 |
///          +----------------+-----------+---------------+------------------------------------+
///
///          Pairwise Testing Parameters
///
///          +--------------+--------------------------------------------+
///          | Parameter    | Values                                     |
///          +==============+============================================+
///          | Process      | phm_sc1_se1, phm_sc1_se2, phm_sc1_se3_exm1 |
///          +--------------+--------------------------------------------+
///          | Prototype    | Prototype0, Prototype1                     |
///          +--------------+--------------------------------------------+
///          | SwComponent  | swComponent, swComponent1, swComponent2    |
///          +--------------+--------------------------------------------+
///          | CheckpointId | deadline:1-2, alive:11, logical:21-27      |
///          +--------------+--------------------------------------------+
///
///             - Process, Prototype, SwComponent and CheckpointId are configuration elements.
///
///          Pairwise Testing
///
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | PT Id | Process          | Prototype  | SwComponent  | CheckpointId | Constructed checkpoint        |
///          +=======+==================+============+==============+==============+===============================+
///          | 1     | phm_sc1_se1      | Prototype0 | swComponent1 | 1            | svcp_sc1_se1_prt0_ddl_01      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+ 
///          | 2     | phm_sc1_se1      | Prototype0 | swComponent1 | 2            | svcp_sc1_se1_prt0_ddl_02      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | 3     | phm_sc1_se1      | Prototype0 | swComponent2 | 11           | svcp_sc1_se1_prt0_alv_11      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | 4     | phm_sc1_se1      | Prototype1 | swComponent1 | 1            | svcp_sc1_se1_prt1_ddl_01      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | 5     | phm_sc1_se2      | Prototype0 | swComponent  | 1            | svcp_sc1_se2_prt0_ddl_01      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | 6     | phm_sc1_se2      | Prototype1 | swComponent  | 23           | svcp_sc1_se2_prt1_log_23      |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///          | 7     | phm_sc1_se3_exm1 | Prototype0 | swComponent  | 1            | svcp_sc1_se3_exm1_prt0_ddl_01 |
///          +-------+------------------+------------+--------------+--------------+-------------------------------+
///
///             - Note: Above table lists only part of checkpoints. The purpose of this table is to show how unique
///               supervision checkpoints are constructed by modifying one parameter. All possible combinations are not 
///               exhaustively covered. e.g, Pair of (phm_sc1_se3_exm1, Prototype1, swComponent1) is not required to be 
///               covered and proven here.
///
///      **Test Coverage**
///
///          +----------------------------------------------------------+-----------------------------------+
///          | Testcase                                                 | Test methods                      |
///          +==========================================================+===================================+
///          | `SwCluster1_ConstructSupervisedCheckpointsSuccessfully`_ | | - Equivalence / Boundary        |
///          |                                                          | |   - CheckpointId: mid, min, max |
///          |                                                          | | - Pairwise Testing              |
///          |                                                          | |   - PT Id: 1-7                  |
///          +----------------------------------------------------------+-----------------------------------+
///          | `SwCluster1_FailToConstructSupervisedCheckpoints`_       | | - Fault Injection               |
///          +----------------------------------------------------------+-----------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructCheckpoints
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructSupervisedCheckpointsSuccessfully)
{
    // start_SwCluster1_ConstructSupervisedCheckpointsSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisedEntityIf());
    ASSERT_TRUE(prepareProcessState());

    // 1
    uint16_t numCheckpoints{31};
    ASSERT_TRUE(flatCfgFactory->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces, processStates));
    ASSERT_EQ(checkpoints.size(), numCheckpoints);

    // 2
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_01", /*Id*/ 1, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_02", /*Id*/ 2, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_03", /*Id*/ 3, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_04", /*Id*/ 4, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_05", /*Id*/ 5, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_ddl_06", /*Id*/ 6, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt1_ddl_01", /*Id*/ 1, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt1_ddl_02", /*Id*/ 2, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_alv_11", /*Id*/ 11, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(checkpoints,
                           {/*checkpointName*/ "svcp_sc1_se1_prt0_alv_0", /*Id*/ 0, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_alv_4294967295", /*Id*/ 4294967295,
                                         /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_log_21", /*Id*/ 21, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_log_22", /*Id*/ 22, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt1_log_23", /*Id*/ 23, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_log_31", /*Id*/ 31, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se1_prt0_log_32", /*Id*/ 32, /*refProcessName*/ "phm_sc1_se1"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_ddl_01", /*Id*/ 1, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_ddl_02", /*Id*/ 2, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_alv_11", /*Id*/ 11, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_21", /*Id*/ 21, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_22", /*Id*/ 22, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_23", /*Id*/ 23, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_24", /*Id*/ 24, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_25", /*Id*/ 25, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_26", /*Id*/ 26, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(
        checkpoints, {/*checkpointName*/ "svcp_sc1_se2_prt0_log_27", /*Id*/ 27, /*refProcessName*/ "phm_sc1_se2"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se3_exm1_prt0_ddl_01", /*Id*/ 1,
                                         /*refProcessName*/ "phm_sc1_se3_exm1"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se3_exm1_prt0_ddl_02", /*Id*/ 2,
                                         /*refProcessName*/ "phm_sc1_se3_exm1"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se3_exm1_prt0_alv_11", /*Id*/ 11,
                                         /*refProcessName*/ "phm_sc1_se3_exm1"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se4_exm2_prt0_alv_1", /*Id*/ 1,
                                         /*refProcessName*/ "phm_sc1_se4_exm2"}));
    ASSERT_TRUE(isInVector(checkpoints, {/*checkpointName*/ "svcp_sc1_se5_stm_prt0_alv_100", /*Id*/ 100,
                                         /*refProcessName*/ "stm_fake_process"}));
    // end_SwCluster1_ConstructSupervisedCheckpointsSuccessfully
}
/// @page FactoryCompTestCasesConstructCheckpoints
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructSupervisedCheckpointsSuccessfully`
/// | :need:`TPS_MANI_03503`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure supervision checkpoints according to        | No error in configuration
///           | equivalence class, boundary value analysis and        |
///           | pairwise testing.                                     |
///           | Initialize and prepare supervised entity interfaces.  | Initialization is successful.
///    1      | Construct supervision checkpoints                     | Construction of supervision checkpoints is
///           |                                                       | successful.
///    2      | Scan constructed checkpoints.                         | All configured checkpoints using equivalence
///           |                                                       | class, boundary value analysis and pairwise
///           |                                                       | testing are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructSupervisedCheckpointsSuccessfully
///        :end-before: end_SwCluster1_ConstructSupervisedCheckpointsSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructSupervisedCheckpoints)
{
    // start_SwCluster1_FailToConstructSupervisedCheckpoints
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisedEntityIf());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::CheckpointObserver) * 31;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces, processStates));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructSupervisedCheckpoints
}
/// @page FactoryCompTestCasesConstructCheckpoints
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructSupervisedCheckpoints`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructSupervisedCheckpoints
///        :end-before: end_SwCluster1_FailToConstructSupervisedCheckpoints
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Alive Supervision
///      -------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of alive supervision in factory component (:ref:`seq-construct-workers-alive`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createAliveSupervisions()`
///
///          Equivalence Class / Boundary Value Analysis
///
///          +----------------+----------------+---------------+-------------------------------+
///          | Configuration  | Partition      | Value         | Configuration                 | 
///          | Parameter      |                |               |                               | 
///          +================+================+===============+===============================+
///          | minMargin      | | mid          | | 2           | | asv_sc1_se1_prt0_11         |
///          |                | | min/disabled | | 0           | | asv_sc1_se1_prt0_0          |
///          |                | | max          | | 4294967294  | | asv_sc1_se1_prt0_4294967295 |
///          +----------------+----------------+---------------+-------------------------------+
///          | maxMargin      | | mid          | | 3           | | asv_sc1_se1_prt0_11         |
///          |                | | min          | | 0           | | asv_sc1_se1_prt0_0          |
///          |                | | max/disabled | | 4294967295  | | asv_sc1_se1_prt0_4294967295 |
///          +----------------+----------------+---------------+-------------------------------+
///          | Expected       | | mid          | | 4           | | asv_sc1_se1_prt0_11         |
///          | Indications    | | min          | | 1           | | asv_sc1_se1_prt0_0          |
///          |                | | max          | | 4294967295  | | asv_sc1_se1_prt0_4294967295 |
///          +----------------+----------------+---------------+-------------------------------+
///          | ReferenceCycle | | mid          | | 10 ms       | | asv_sc1_se1_prt0_11         |
///          |                | | min          | | 1 ns        | | asv_sc1_se1_prt0_0          |
///          |                | | max          | | 600 s       | | asv_sc1_se1_prt0_4294967295 |
///          +----------------+----------------+---------------+-------------------------------+
///
///      **Test Coverage**
///
///          +-----------------------------------------------------------------+---------------------------------------------------+
///          | Testcase                                                        | Test methods                                      |
///          +=================================================================+===================================================+
///          | `SwCluster1_ConstructAliveSuccessfully`_                        | | - Equivalence/Boundary:                         |
///          |                                                                 | |   - minMargin: mid,min/disabled,max             |
///          |                                                                 | |   - maxMargin: mid,min/disabled,max             |
///          |                                                                 | |   - expected indications: mid,min/disabled,max  |
///          |                                                                 | |   - reference cycle: mid,min/disabled,max       |
///          |                                                                 | | - Interface Testing                             |
///          +-----------------------------------------------------------------+---------------------------------------------------+
///          | `SwCluster1_FailToConstructAliveInsufficientMemory`_,           | | - Fault Injection                               |
///          | `SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId`_ | | - Interface Testing                             |
///          +-----------------------------------------------------------------+---------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructAlive
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructAliveSuccessfully)
{
    // start_SwCluster1_ConstructAliveSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // 1
    uint16_t numAliveSupervisions{7};
    ASSERT_TRUE(flatCfgFactory->createAliveSupervisions(aliveSupervision, checkpoints, processStates));
    ASSERT_EQ(aliveSupervision.size(), numAliveSupervisions);

    // 2
    ASSERT_TRUE(isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se1_prt0_11", /*minIndications*/ 2,
                                              /*maxIndications*/ 7, /*minDisabled*/ false, /*maxDisabled*/ false,
                                              /*refCycle*/ 10'000'000, /*failedCycTol*/ 1,
                                              /*numFunGrpStates*/ 2, /*refProcessNames*/ {"phm_sc1_se1"}}));

    ASSERT_TRUE(isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se2_prt0_11", /*minIndications*/ 0,
                                              /*maxIndications*/ 8, /*minDisabled*/ true, /*maxDisabled*/ false,
                                              /*refCycle*/ 100'000'000, /*failedCycTol*/ 2,
                                              /*numFunGrpStates*/ 1, /*refProcessNames*/ {"phm_sc1_se2"}}));

    ASSERT_TRUE(
        isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se3_exm1_prt0_11", /*minIndications*/ 4,
                                      /*maxIndications*/ std::numeric_limits<uint32_t>::max(), /*minDisabled*/ false,
                                      /*maxDisabled*/ true, /*refCycle*/ 200'000'000, /*failedCycTol*/ 0,
                                      /*numFunGrpStates*/ 4, /*refProcessNames*/ {"phm_sc1_se3_exm1"}}));

    ASSERT_TRUE(isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se4_exm2_prt0_1", /*minIndications*/ 4,
                                              /*maxIndications*/ 7, /*minDisabled*/ false,
                                              /*maxDisabled*/ false, /*refCycle*/ 200'000'000, /*failedCycTol*/ 2,
                                              /*numFunGrpStates*/ 1, /*refProcessNames*/ {"phm_sc1_se4_exm2"}}));

    ASSERT_TRUE(isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se1_prt0_0", /*minIndications*/ 0,
                                              /*maxIndications*/ 1, /*minDisabled*/ true, /*maxDisabled*/ false,
                                              /*refCycle*/ 1, /*failedCycTol*/ 0,
                                              /*numFunGrpStates*/ 2, /*refProcessNames*/ {"phm_sc1_se1"}}));

    ASSERT_TRUE(isInVector(
        aliveSupervision,
        {/*configName*/ "asv_sc1_se1_prt0_4294967295", /*minIndications*/ 1U,
         /*maxIndications*/ std::numeric_limits<uint32_t>::max(), /*minDisabled*/ false, /*maxDisabled*/ true,
         /*refCycle*/ 600'000'000'000, /*failedCycTol*/ std::numeric_limits<uint32_t>::max(),
         /*numFunGrpStates*/ 2, /*refProcessNames*/ {"phm_sc1_se1"}}));

    ASSERT_TRUE(isInVector(aliveSupervision, {/*configName*/ "asv_sc1_se5_stm_prt0_100", /*minIndications*/ 8,
                                              /*maxIndications*/ 14, /*minDisabled*/ false,
                                              /*maxDisabled*/ false, /*refCycle*/ 500'000'000, /*failedCycTol*/ 2,
                                              /*numFunGrpStates*/ 3, /*refProcessNames*/ {"stm_fake_process"}}));
    // end_SwCluster1_ConstructAliveSuccessfully
}
/// @page FactoryCompTestCasesConstructAlive
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructAliveSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure alive supervisions according to             | No error in configuration
///           | equivalence class and boundary value analysis.        |
///           | Initialize and prepare supervision checkpoints.       | Initialization is successful.
///    1      | Construct alive supervisions.                         | Construction of alive supervisions is
///           |                                                       | successful.
///    2      | Scan constructed alive supervisions.                  | All configured alive supervisions using
///           |                                                       | equivalence class and boundary value analysis
///           |                                                       | are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructAliveSuccessfully
///        :end-before: end_SwCluster1_ConstructAliveSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructAliveInsufficientMemory)
{
    // start_SwCluster1_FailToConstructAliveInsufficientMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Alive) * 7;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createAliveSupervisions(aliveSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructAliveInsufficientMemory
}
/// @page FactoryCompTestCasesConstructAlive
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructAliveInsufficientMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructAliveInsufficientMemory
///        :end-before: end_SwCluster1_FailToConstructAliveInsufficientMemory
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId)
{
    // start_SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate communication error while fetching func group id
    exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = exm::psc::ProcessStateClientErrc::kCommunicationError;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    // end_SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId
}
/// @page FactoryCompTestCasesConstructAlive
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId
///        :end-before: end_SwCluster1_FailToConstructAliveUnrecoverableErrorFuncGroupId
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Deadline Supervision
///      ----------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of deadline supervision in factory component (:ref:`seq-construct-workers-deadline`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createDeadlineSupervisions()`
///
///          Equivalence Class / Boundary Value Analysis
///
///          +------------------+----------------+----------------------------------------------------+-------------------------------+
///          | Configuration    | Partition      | Value                                              | Configuration                 |
///          | Parameter        |                |                                                    |                               |
///          +==================+================+====================================================+===============================+
///          | minDeadline      | | mid          | | 0.010 s                                          | | dsv_sc1_se1_prt0_01_02      |
///          |                  | | min/disabled | | 0 s                                              | | dsv_sc1_se1_prt0_03_04      |
///          |                  | | max          | | 599.999999999 s                                  | | dsv_sc1_se1_prt0_05_06      |
///          +------------------+----------------+----------------------------------------------------+-------------------------------+
///          | maxDeadline      | | mid          | | 0.1 s                                            | | dsv_sc1_se1_prt0_01_02      |
///          |                  | | min          | | 0.000'000'001 s                                  | | dsv_sc1_se1_prt0_03_04      |
///          |                  | | max          | | 600 s                                            | | dsv_sc1_se1_prt0_05_06      |
///          |                  | | disabled     | | infinity                                         | | dsv_sc1_se3_exm1_prt0_01_02 |
///          +------------------+----------------+----------------------------------------------------+-------------------------------+
///          | supervisedEntity | | single       | | any one process from phm_sc1_se1, phm_sc1_se2,   | | dsv_sc1_se1_prt0_01_02      |
///          |                  | |              | | phm_sc1_se3_exm1, phm_sc1_se4_exm2               | |                             |
///          |                  +----------------+----------------------------------------------------+-------------------------------+
///          |                  | | multiple     | | any two processes from phm_sc1_se1, phm_sc1_se2, | | dsv_sc1_se1_se2_prt1_01_02  |
///          |                  | |              | | phm_sc1_se3_exm1, phm_sc1_se4_exm2               | |                             |
///          +------------------+----------------+----------------------------------------------------+-------------------------------+
///
///      **Test Coverage**
///
///          +--------------------------------------------------------------------+--------------------------------------------+
///          | Testcase                                                           | Test methods                               |
///          +====================================================================+============================================+
///          | `SwCluster1_ConstructDeadlineSuccessfully`_                        | | - Equivalence / Boundary:                |
///          |                                                                    | |   - minDeadline: mid, min/disabled, max  |
///          |                                                                    | |   - maxDeadline: mid, min, max, disabled |
///          |                                                                    | |   - supervisedEntity: single, multiple   |
///          |                                                                    | | - Interface Testing                      |
///          +--------------------------------------------------------------------+--------------------------------------------+
///          | `SwCluster1_FailToConstructDeadlineInsufficientMemory`_,           | | - Fault Injection                        |
///          | `SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId`_ | | - Interface Testing                      |
///          +--------------------------------------------------------------------+--------------------------------------------+
///         
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructDeadline
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructDeadlineSuccessfully)
{
    // start_SwCluster1_ConstructDeadlineSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // 1
    uint16_t numDeadlineSupervisions{6};
    ASSERT_TRUE(flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    ASSERT_EQ(deadlineSupervision.size(), numDeadlineSupervisions);

    // 2
    ASSERT_TRUE(isInVector(deadlineSupervision,
                           {/*configName*/ "dsv_sc1_se1_prt0_01_02", /*minDeadline*/ 10'000'000U,
                            /*maxDeadline*/ 100'000'000U,
                            /*minDisabled*/ false, /*maxDisabled*/ false, /*sourceName*/ "svcp_sc1_se1_prt0_ddl_01",
                            /*targetName*/ "svcp_sc1_se1_prt0_ddl_02", /*numFunGrpStates*/ 2,
                            /*refProcessNames*/ {"phm_sc1_se1"}}));
    ASSERT_TRUE(isInVector(deadlineSupervision,
                           {/*configName*/ "dsv_sc1_se1_prt0_03_04", /*minDeadline*/ 0U,
                            /*maxDeadline*/ 1U,
                            /*minDisabled*/ true, /*maxDisabled*/ false, /*sourceName*/ "svcp_sc1_se1_prt0_ddl_03",
                            /*targetName*/ "svcp_sc1_se1_prt0_ddl_04", /*numFunGrpStates*/ 2,
                            /*refProcessNames*/ {"phm_sc1_se1"}}));
    ASSERT_TRUE(isInVector(deadlineSupervision,
                           {/*configName*/ "dsv_sc1_se1_prt0_05_06",
                            /*minDeadline*/ 599'999'999'999U, /*maxDeadline*/ 600'000'000'000U,
                            /*minDisabled*/ false, /*maxDisabled*/ false, /*sourceName*/ "svcp_sc1_se1_prt0_ddl_05",
                            /*targetName*/ "svcp_sc1_se1_prt0_ddl_06", /*numFunGrpStates*/ 2,
                            /*refProcessNames*/ {"phm_sc1_se1"}}));

    ASSERT_TRUE(isInVector(deadlineSupervision,
                           {/*configName*/ "dsv_sc1_se1_se2_prt1_01_02", /*minDeadline*/ 30'000'000U,
                            /*maxDeadline*/ 300'000'000U, /*minDisabled*/ false, /*maxDisabled*/ false,
                            /*sourceName*/ "svcp_sc1_se1_prt1_ddl_01", /*targetName*/ "svcp_sc1_se2_prt1_ddl_02",
                            /*numFunGrpStates*/ 2, /*refProcessNames*/ {"phm_sc1_se1", "phm_sc1_se2"}}));

    ASSERT_TRUE(isInVector(deadlineSupervision,
                           {/*configName*/ "dsv_sc1_se2_prt0_01_02", /*minDeadline*/ 0U, /*maxDeadline*/ 200'000'000U,
                            /*minDisabled*/ true, /*maxDisabled*/ false, /*sourceName*/ "svcp_sc1_se2_prt0_ddl_01",
                            /*targetName*/ "svcp_sc1_se2_prt0_ddl_02", /*numFunGrpStates*/ 1,
                            /*refProcessNames*/ {"phm_sc1_se2"}}));

    ASSERT_TRUE(
        isInVector(deadlineSupervision, {/*configName*/ "dsv_sc1_se3_exm1_prt0_01_02", /*minDeadline*/ 20'000'000U,
                                         /*maxDeadline*/ std::numeric_limits<uint64_t>::max(), /*minDisabled*/ false,
                                         /*maxDisabled*/ true, /*sourceName*/ "svcp_sc1_se3_exm1_prt0_ddl_01",
                                         /*targetName*/ "svcp_sc1_se3_exm1_prt0_ddl_02", /*numFunGrpStates*/ 4,
                                         /*refProcessNames*/ {"phm_sc1_se3_exm1"}}));
    //  end_SwCluster1_ConstructDeadlineSuccessfully
}
/// @page FactoryCompTestCasesConstructDeadline
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructDeadlineSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure deadline supervisions according to          | No error in configuration
///           | equivalence class and boundary value analysis.        |
///           | Initialize and prepare supervision checkpoints.       | Initialization is successful.
///    1      | Construct deadline supervisions.                      | Construction of deadline supervisions is
///           |                                                       | successful.
///    2      | Scan constructed deadline supervisions.               | All configured deadline supervisions using
///           |                                                       | equivalence class and boundary value analysis
///           |                                                       | are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructDeadlineSuccessfully
///        :end-before: end_SwCluster1_ConstructDeadlineSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructDeadlineInsufficientMemory)
{
    // start_SwCluster1_FailToConstructDeadlineInsufficientMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Deadline) * 6;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructDeadlineInsufficientMemory
}
/// @page FactoryCompTestCasesConstructDeadline
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructDeadlineInsufficientMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructDeadlineInsufficientMemory
///        :end-before: end_SwCluster1_FailToConstructDeadlineInsufficientMemory
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId)
{
    // start_SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate communication error while fetching func group id
    exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = exm::psc::ProcessStateClientErrc::kCommunicationError;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    // end_SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId
}
/// @page FactoryCompTestCasesConstructDeadline
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId
///        :end-before: end_SwCluster1_FailToConstructDeadlineUnrecoverableErrorFuncGroupId
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Logical Supervision
///      ---------------------------
///
///      **Test Method**
///          - Interface Test
///          - Classification Tree
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of logical supervision in factory component (:ref:`seq-construct-workers-logical`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createLogicalSupervisions()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-logical-classi-tree.puml
///
///          +------------------------------+-------------------------------------+
///          | CT node                      | Configuration                       |
///          +==============================+=====================================+
///          | | SingleInitialCheckpoint    | | logsv_sc1_se1_se2_prt0_prt1_21_23 |
///          | | SingleFinalCheckpoint      | | logsv_sc1_se1_se2_prt0_prt1_21_23 |
///          | | MultipleInitialCheckpoints | | logsv_sc1_se2_prt0_21_27          |
///          | | MultipleFinalCheckpoints   | | logsv_sc1_se2_prt0_21_27          |
///          | | SelfTransition             | | logsv_sc1_se2_prt0_21_27          |
///          | | Loop                       | | logsv_sc1_se2_prt0_21_27          |
///          | | MinimumGraph               | | logsv_sc1_se1_prt0_31_32          |
///          | | MiddleGraph                | | logsv_sc1_se1_se2_prt0_prt1_21_23 |
///          | | ComplexGraph               | | logsv_sc1_se2_prt0_21_27          |
///          +------------------------------+-------------------------------------+
///
///             - Boundary Value Analysis is applied in "MinimumGraph, MiddleGraph, ComplexGraph".
///             - Maximum graph is not tested here due to increased complexity of configuration.
///
///          Equivalence Class Partitions
///
///          +------------------+-----------+-------------------------------------------------+-----------------------------------+
///          | Configuration    | Partition | Value                                           | Configuration                     |
///          | Element          |           |                                                 |                                   |
///          +==================+===========+=================================================+===================================+
///          | supervisedEntity | single    | any one process from phm_sc1_se1, phm_sc1_se2,  | logsv_sc1_se2_prt0_21_27          |
///          |                  |           | phm_sc1_se3_exm1, phm_sc1_se4_exm2              |                                   |
///          |                  +-----------+-------------------------------------------------+-----------------------------------+
///          |                  | multiple  | more than one process from phm_sc1_se1,         | logsv_sc1_se1_se2_prt0_prt1_21_23 |
///          |                  |           | phm_sc1_se2, phm_sc1_se3_exm1, phm_sc1_se4_exm2 |                                   |
///          +------------------+-----------+-------------------------------------------------+-----------------------------------+
///
///      **Test Coverage**
///
///          +-------------------------------------------------------------------+--------------------------------------------------+
///          | Testcase                                                          | Test methods                                     |
///          +===================================================================+==================================================+
///          | `SwCluster1_ConstructLogicalSuccessfully`_                        | | - Equivalence:                                 |
///          |                                                                   | |   - supervisedEntity: single, multiple         |
///          |                                                                   | | - Boundary Value Analysis:                     |
///          |                                                                   | |   - MinimumGraph, MiddleGraph, ComplexGraph    |
///          |                                                                   | | - Classification Tree:                         |
///          |                                                                   | |   - SingleInitialCheckpoint                    |
///          |                                                                   | |   - SingleFinalCheckpoint                      |
///          |                                                                   | |   - MultipleInitialCheckpoints                 |
///          |                                                                   | |   - MultipleFinalCheckpoints                   |
///          |                                                                   | |   - SelfTransition                             |
///          |                                                                   | |   - Loop                                       |
///          |                                                                   | | - Interface Testing                            |
///          +-------------------------------------------------------------------+--------------------------------------------------+
///          | `SwCluster1_FailToConstructLogicalInsufficientMemory`_,           | | - Classification Tree:                         |
///          | `SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId`_ | |   - FailedConstruction                         |
///          |                                                                   | | - Fault Injection                              |
///          |                                                                   | | - Interface Testing                            |
///          +-------------------------------------------------------------------+--------------------------------------------------+
///         
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructLogical
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructLogicalSuccessfully)
{
    // start_SwCluster1_ConstructLogicalSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // 1
    uint16_t numLogicalSupervisions{3};
    ASSERT_TRUE(flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    ASSERT_EQ(logicalSupervision.size(), numLogicalSupervisions);

    // 2
    ASSERT_TRUE(
        isInVector(logicalSupervision,
                   {/*configName*/ "logsv_sc1_se1_se2_prt0_prt1_21_23",
                    /*initialNodes*/ {"svcp_sc1_se1_prt0_log_21"}, /*finalNodes*/
                    {"svcp_sc1_se2_prt1_log_23"},
                    {{/*element*/ "svcp_sc1_se1_prt0_log_21", /*validNextElements*/ {"svcp_sc1_se1_prt0_log_22"}},
                     {/*element*/ "svcp_sc1_se1_prt0_log_22", /*validNextElements*/ {"svcp_sc1_se2_prt1_log_23"}},
                     {/*element*/ "svcp_sc1_se2_prt1_log_23", /*validNextElements*/ {}}},
                    /*numFunGrpStates*/ 1,
                    /*refProcessNames*/ {"phm_sc1_se1", "phm_sc1_se2"}}));

    ASSERT_TRUE(isInVector(logicalSupervision, {/*configName*/ "logsv_sc1_se1_prt0_31_32",
                                                /*initialNodes*/ {"svcp_sc1_se1_prt0_log_31"}, /*finalNodes*/
                                                {"svcp_sc1_se1_prt0_log_32"},
                                                {{/*element*/ "svcp_sc1_se1_prt0_log_31",
                                                  /*validNextElements*/ {"svcp_sc1_se1_prt0_log_32"}},
                                                 {/*element*/ "svcp_sc1_se1_prt0_log_32", /*validNextElements*/ {}}},
                                                /*numFunGrpStates*/ 2,
                                                /*refProcessNames*/ {"phm_sc1_se1"}}));

    ASSERT_TRUE(isInVector(
        logicalSupervision,
        {/*configName*/ "logsv_sc1_se2_prt0_21_27",
         /*initialNodes*/ {"svcp_sc1_se2_prt0_log_21", "svcp_sc1_se2_prt0_log_22"}, /*finalNodes*/
         {"svcp_sc1_se2_prt0_log_26", "svcp_sc1_se2_prt0_log_27"},
         {{/*element*/ "svcp_sc1_se2_prt0_log_21", /*validNextElements*/ {"svcp_sc1_se2_prt0_log_23"}},
          {/*element*/ "svcp_sc1_se2_prt0_log_22", /*validNextElements*/ {"svcp_sc1_se2_prt0_log_23"}},
          {/*element*/ "svcp_sc1_se2_prt0_log_23", /*validNextElements*/ {"svcp_sc1_se2_prt0_log_24"}},
          {/*element*/ "svcp_sc1_se2_prt0_log_24",
           /*validNextElements*/ {"svcp_sc1_se2_prt0_log_24", "svcp_sc1_se2_prt0_log_25"}},
          {/*element*/ "svcp_sc1_se2_prt0_log_25",
           /*validNextElements*/ {"svcp_sc1_se2_prt0_log_23", "svcp_sc1_se2_prt0_log_26", "svcp_sc1_se2_prt0_log_27"}},
          {/*element*/ "svcp_sc1_se2_prt0_log_26", /*validNextElements*/ {}},
          {/*element*/ "svcp_sc1_se2_prt0_log_27", /*validNextElements*/ {}}},
         /*numFunGrpStates*/ 2,
         /*refProcessNames*/ {"phm_sc1_se2"}}));
    //  end_SwCluster1_ConstructLogicalSuccessfully
}
/// @page FactoryCompTestCasesConstructLogical
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructLogicalSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure logical supervisions according to           | No error in configuration
///           | equivalence class, boundary value analysis and        |
///           | classification tree.                                  |
///           | Initialize and prepare supervision checkpoints.       | Initialization is successful.
///    1      | Construct logical supervisions.                       | Construction of logical supervisions is
///           |                                                       | successful.
///    2      | Scan constructed logical supervisions.                | All configured logical supervisions using
///           |                                                       | equivalence class, boundary value analysis and
///           |                                                       | classification tree are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructLogicalSuccessfully
///        :end-before: end_SwCluster1_ConstructLogicalSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructLogicalInsufficientMemory)
{
    // start_SwCluster1_FailToConstructLogicalInsufficientMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Logical) * 3;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructLogicalInsufficientMemory
}
/// @page FactoryCompTestCasesConstructLogical
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructLogicalInsufficientMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructLogicalInsufficientMemory
///        :end-before: end_SwCluster1_FailToConstructLogicalInsufficientMemory
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId)
{
    // start_SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareSupervisionCheckpoints());

    // Simulate communication error while fetching func group id
    exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = exm::psc::ProcessStateClientErrc::kCommunicationError;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    // end_SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId
}
/// @page FactoryCompTestCasesConstructLogical
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId
///        :end-before: end_SwCluster1_FailToConstructLogicalUnrecoverableErrorFuncGroupId
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Local Supervision
///      -------------------------
///
///      **Test Method**
///          - Interface Test
///          - Classification Tree
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of local supervision in factory component (:ref:`seq-construct-workers-local`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createLocalSupervisions()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-local-classi-tree.puml
///
///      **Test Coverage**
///
///          +------------------------------------------+--------------------+--------------------------------+-----------------+
///          | Test                                     | TestStep           | CT nodes                       | Fault Injection |
///          +==========================================+====================+================================+=================+
///          | `SwCluster1_ConstructLocalSuccessfully`_ | 2.3, 2.7           | SingleElementarySupervision    |                 |
///          |                                          +--------------------+--------------------------------+-----------------+
///          |                                          | 2.1, 2.4, 2.5, 2.6 | MultipleElementarySupervisions |                 |
///          +------------------------------------------+--------------------+--------------------------------+-----------------+
///          | `SwCluster1_FailToConstructLocal`_       | 1                  | FailedConstruction             |      true       |
///          +------------------------------------------+--------------------+--------------------------------+-----------------+
///         
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructLocal
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

// clang-format off
/// @page FactoryCompTestCasesConstructLocal
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster1_ConstructLocalSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ========================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ========================================================
///  Setup    | Initialize and prepare elementary supervisions.       | Initialization is successful.
///           | Note: Supervised entity ids are not configured.       | Construction of elementary supervision objects
///           |                                                       | is successful.
///    1      | Construct local supervisions                          | Construction of local supervisions is
///           |                                                       | successful.
///           |                                                       | Number of local supervisions: 8
///    2      | Configure following supervisions:                     | Following local supervisions are constructed.
///           |  asv_sc1_se1_prt0_(11,12,13) (swCompB)                | 2.1."phm_sc1_se1","30fe8539cb8139a4" with swCompA
///           |  dsv_sc1_se1_prt0_(01_02,03_04,05_06) (swCompA)       |     child supervisions: 5
///           |  logsv_sc1_se1_se2_prt0_prt1_21_23 (swCompA,swComp)   | 2.2."phm_sc1_se1","b4eba42831a35a6d" with swCompB
///           |  dsv_sc1_se1_se2_prt1_01_02 (swCompA,swComp)          |     child supervisions: 3
///           |  asv_sc1_se2_prt0_11 (swComp)                         | 2.3."phm_sc1_se1","f41b3ac91337f92f" with swCompA
///           |  dsv_sc1_se2_prt0_01_02 (swComp)                      |     child supervisions: 1
///           |  logsv_sc1_se2_prt0_21_27 (swComp)                    | 2.4."phm_sc1_se2","5762e7e5c9a1fd7d" with swComp
///           |  asv_sc1_se3_exm1_prt0_11 (swComp)                    |     child supervisions: 3
///           |  dsv_sc1_se3_exm1_prt0_01_02 (swComp)                 | 2.5."phm_sc1_se2","426659919f640de8" with swComp
///           |  asv_sc1_se4_exm2_prt0_1 (swComp)                     |     child supervisions: 2
///           |  logsv_sc1_se1_prt0_31_32 (swComp)                    | 2.6."phm_sc1_se3_exm1","cec4e3a73e14d01a" with swComp 
///           | Note: Local supervisions are not configured but       |     child supervisions: 2
///           | generated by DSL                                      | 2.7."phm_sc1_se4_exm2","689d65878fe5ec01" with swComp
///           |                                                       |     child supervisions: 1
///           |                                                       | 2.8."stm_fake_process","24b3f07a9e70fea1" with swComp
///           |                                                       |     child supervisions: 1
/// ========= ======================================================= ========================================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructLocalSuccessfully)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareElementarySupervisions());

    // 1
    uint16_t numLocalSupervisions{8};
    ASSERT_TRUE(flatCfgFactory->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                        logicalSupervision));
    ASSERT_EQ(localSupervision.size(), numLocalSupervisions);

    // 2.1
    ASSERT_TRUE(
        isInVector(localSupervision, {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se1", "30fe8539cb8139a4"},
                                      /*childSupervisions*/ {/*for swCompA*/ {
                                          "dsv_sc1_se1_prt0_01_02", "dsv_sc1_se1_prt0_03_04", "dsv_sc1_se1_prt0_05_06",
                                          "logsv_sc1_se1_se2_prt0_prt1_21_23", "logsv_sc1_se1_prt0_31_32"}}}));

    // 2.2
    ASSERT_TRUE(isInVector(localSupervision,
                           {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se1", "b4eba42831a35a6d"},
                            /*childSupervisions*/ {/*for swCompB*/ {"asv_sc1_se1_prt0_11", "asv_sc1_se1_prt0_0",
                                                                    "asv_sc1_se1_prt0_4294967295"}}}));

    // 2.3
    ASSERT_TRUE(isInVector(localSupervision, {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se1", "f41b3ac91337f92f"},
                                              /*childSupervisions*/ {/*for swCompA*/ {"dsv_sc1_se1_se2_prt1_01_02"}}}));

    // 2.4
    ASSERT_TRUE(isInVector(localSupervision,
                           {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se2", "5762e7e5c9a1fd7d"},
                            /*childSupervisions*/ {/*for swComp*/ {"asv_sc1_se2_prt0_11", "dsv_sc1_se2_prt0_01_02",
                                                                   "logsv_sc1_se2_prt0_21_27"}}}));

    // 2.5
    ASSERT_TRUE(isInVector(
        localSupervision,
        {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se2", "426659919f640de8"},
         /*childSupervisions*/ {/*for swComp*/ {"dsv_sc1_se1_se2_prt1_01_02", "logsv_sc1_se1_se2_prt0_prt1_21_23"}}}));

    // 2.6
    ASSERT_TRUE(isInVector(
        localSupervision,
        {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se3_exm1", "cec4e3a73e14d01a"},
         /*childSupervisions*/ {/*for swComp*/ {"asv_sc1_se3_exm1_prt0_11", "dsv_sc1_se3_exm1_prt0_01_02"}}}));

    // 2.7
    ASSERT_TRUE(
        isInVector(localSupervision, {/*localKeywords*/ {"LocalSupervision", "phm_sc1_se4_exm2", "689d65878fe5ec01"},
                                      /*childSupervisions*/ {/*for swComp*/ {"asv_sc1_se4_exm2_prt0_1"}}}));

    // 2.8
    ASSERT_TRUE(
        isInVector(localSupervision, {/*localKeywords*/ {"LocalSupervision", "stm_fake_process", "24b3f07a9e70fea1"},
                                      /*childSupervisions*/ {/*for swComp*/ {"asv_sc1_se5_stm_prt0_100"}}}));
}

/// @page FactoryCompTestCasesConstructLocal
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`SwCluster1_FailToConstructLocal`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    Initialize factory and prepare supervisions.            Elementary supervisions are constructed.
///    1      Simulate insufficient memory for 8th local object       Construction of local supervision failed.
/// ========= ======================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructLocal)
{
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareElementarySupervisions());

    // 1
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Local) * 8;
    ASSERT_FALSE(flatCfgFactory->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                         logicalSupervision));
    s_mockNewfailNewOperation = false;
}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Global Supervision
///      --------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Classification Tree
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of global supervision in factory component (:ref:`seq-construct-workers-global`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createGlobalSupervisions()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-global-classi-tree.puml
///
///          +-----------------------------+---------------+
///          | CT node                     | Configuration |
///          +=============================+===============+
///          | | SingleLocalSupervision    | | gsv_sc1_3   |
///          | | MultipleLocalSupervisions | | gsv_sc1_1   |
///          +-----------------------------+---------------+
///
///          Equivalence Class / Boundary Value Analysis
///
///          +------------------------------+-----------+-----------+-----------------------------------------------------+
///          | Configuration Parameter      | Partition | Value     | Configuration                                       |
///          +==============================+===========+===========+=====================================================+
///          | expiredSupervisionTolerenace | | mid     | | 0.2 s   | | gsv_sc1_1->SupervisionMode1_MachingeFG1           |
///          |                              | | min     | | 0 s     | | gsv_sc1_1->SupervisionMode2_MachingeFG1           |
///          |                              | | max     | | 600.0 s | | gsv_sc1_2->SupervisionMode_MachingeFG1_all_states |
///          +------------------------------+-----------+-----------+-----------------------------------------------------+
///
///      **Test Coverage**
///
///          +------------------------------------------------------------------+---------------------------------------------------+
///          | Testcase                                                         | Test methods                                      |
///          +==================================================================+===================================================+
///          | `SwCluster1_ConstructGlobalSuccessfully`_                        | | - Equivalence / Boundary:                       |
///          |                                                                  | |   - expiredSupervisionTolerenace: mid, min, max |
///          |                                                                  | | - Classification Tree:                          |
///          |                                                                  | |   - SingleLocalSupervision                      |
///          |                                                                  | |   - MultipleLocalSupervisions                   |
///          |                                                                  | | - Interface Testing                             |
///          +------------------------------------------------------------------+---------------------------------------------------+
///          | `SwCluster1_FailToConstructGlobalInsufficientMemory`_,           | | - Classification Tree:                          |
///          | `SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId`_ | |   - FailedConstruction                          |
///          |                                                                  | | - Interface Testing                             |
///          |                                                                  | | - Fault Injection                               |
///          +------------------------------------------------------------------+---------------------------------------------------+
///        
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructGlobal
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructGlobalSuccessfully)
{
    // start_SwCluster1_ConstructGlobalSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareLocalSupervisions());

    // 1
    uint16_t numGlobalSupervisions{5};
    ASSERT_TRUE(flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    ASSERT_EQ(globalSupervision.size(), numGlobalSupervisions);

    // 2
    ASSERT_TRUE(isInVector(
        globalSupervision,
        {/*globalName*/ "gsv_sc1_1",
         {{/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se1", "30fe8539cb8139a4"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se1", "b4eba42831a35a6d"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se1", "f41b3ac91337f92f"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se2", "5762e7e5c9a1fd7d"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se2", "426659919f640de8"}, /*countSwComponent*/ 1}},
         /*expiredTolerances*/ {/*mode1*/ 0U, /*mode2*/ 200'000'000U},
         /*numFunGrpStates*/ 2}));

    ASSERT_TRUE(isInVector(
        globalSupervision,
        {/*globalName*/ "gsv_sc1_2",
         /*childSupervisions*/
         {{/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se1", "30fe8539cb8139a4"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se2", "5762e7e5c9a1fd7d"}, /*countSwComponent*/ 1},
          {/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se2", "426659919f640de8"}, /*countSwComponent*/ 1}},
         /*expiredTolerances*/ {600'000'000'000U},
         /*numFunGrpStates*/ 1}));

    ASSERT_TRUE(isInVector(globalSupervision,
                           {/*globalName*/ "gsv_sc1_3",
                            /*childSupervisions*/
                            {{/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se3_exm1", "cec4e3a73e14d01a"},
                              /*countSwComponent*/ 1}},
                            /*expiredTolerances*/ {2'000'000'000U, 2'000'000'000U, 2'000'000'000U, 2'000'000'000U},
                            /*numFunGrpStates*/ 4}));

    ASSERT_TRUE(isInVector(globalSupervision,
                           {/*globalName*/ "gsv_sc1_4",
                            /*childSupervisions*/
                            {{/*childSupervisions*/ {"LocalSupervision", "phm_sc1_se4_exm2", "689d65878fe5ec01"},
                              /*countSwComponent*/ 1}},
                            /*expiredTolerances*/ {1'000'000'000U},
                            /*numFunGrpStates*/ 1}));

    ASSERT_TRUE(isInVector(globalSupervision,
                           {/*globalName*/ "gsv_sc1_5",
                            /*childSupervisions*/
                            {{/*childSupervisions*/ {"LocalSupervision", "stm_fake_process", "24b3f07a9e70fea1"},
                              /*countSwComponent*/ 1}},
                            /*expiredTolerances*/ {1'000'000'000U, 1'000'000'000U, 1'000'000'000U},
                            /*numFunGrpStates*/ 3}));
    // end_SwCluster1_ConstructGlobalSuccessfully
}
/// @page FactoryCompTestCasesConstructGlobal
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructGlobalSuccessfully`
/// | :need:`TPS_MANI_03512`
/// | :need:`TPS_MANI_03514`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure global supervisions according to            | No error in configuration
///           | equivalence class, boundary value analysis and        |
///           | classification tree from test design.                 |
///           | Initialize and prepare local supervisions.            | Initialization is successful.
///    1      | Construct global supervisions.                        | Construction of global supervisions is
///           |                                                       | successful.
///    2      | Scan constructed global supervisions.                 | All configured global supervisions using
///           |                                                       | equivalence class, boundary value analysis
///           |                                                       | and classification tree are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructGlobalSuccessfully
///        :end-before: end_SwCluster1_ConstructGlobalSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructGlobalInsufficientMemory)
{
    // start_SwCluster1_FailToConstructGlobalInsufficientMemory
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareLocalSupervisions());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Global) * 5;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructGlobalInsufficientMemory
}
/// @page FactoryCompTestCasesConstructGlobal
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructGlobalInsufficientMemory`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructGlobalInsufficientMemory
///        :end-before: end_SwCluster1_FailToConstructGlobalInsufficientMemory
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId)
{
    // start_SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareLocalSupervisions());

    // Simulate communication error while fetching func group id
    exm::psc::s_errorInvalidFuncGroupIdDbClient = false;
    exm::psc::s_errorUnrecoverableFuncGroupIdDbClient = true;
    exm::psc::s_errorCodeUnrecoverableFuncGroupIdDbClient = exm::psc::ProcessStateClientErrc::kCommunicationError;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    // end_SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId
}
/// @page FactoryCompTestCasesConstructGlobal
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId
///        :end-before: end_SwCluster1_FailToConstructGlobalUnrecoverableErrorFuncGroupId
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Recovery Notification
///      -----------------------------
///
///      **Test Method**
///          - Interface Test
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Classification Tree
///          - Fault Injection
///
///      **Test Scope**
///
///          Construction of recovery notification in factory component (:ref:`seq-construct-workers-recovery-notification`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - :cpp:func:`bosch::vrte::saf::factory::FlatCfgFactory::createRecoveryNotifications()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-construct-notification-classi-tree.puml
///
///          +-------------------------------+------------------------------------------+
///          | CT node                       | Configuration:                           |
///          |                               | GlobalSupervision - RecoveryNotification |
///          +===============================+==========================================+
///          | | OneNotificationPerGSV       | | gsv_sc1_1 - rcvn_1                     |
///          | | AutoGeneratedNotification   | | gsv_sc1_3 - dummy                      |
///          | | ZeroNotificationPerGSV      | | no notification                        |
///          | | MultipleNotificationsPerGSV | | gsv_sc4_1 - rcvn_sc4_1                 |
///          +-------------------------------+------------------------------------------+
///
///          Equivalence Class / Boundary Value Analysis
///
///          +-----------------------------+-----------------+--------------------------------+------------------------------------------+
///          | Configuration Parameter     | Partition       | Value                          | Configuration:                           |
///          |                             |                 |                                | GlobalSupervision - RecoveryNotification |
///          +=============================+=================+================================+==========================================+
///          | Supervised Process          | | StmExmType    | | any process which has either | | gsv_sc1_3 - dummy                      |
///          |                             | |               | | STM or EXM affiliation       | |                                        |
///          |                             | | NonStmExmType | | any process which is not     | | gsv_sc1_1 - rcvn_1                     |
///          |                             | |               | | with STM or EXM affiliation  | |                                        |
///          +-----------------------------+-----------------+--------------------------------+------------------------------------------+
///          | RecoveryNotificationTimeout | | mid           | | 0.5 s                        | | gsv_sc4_1 - rcvn_sc4_1                 |
///          |                             | | min           | | 0.000'000'001 s              | | gsv_sc1_1 - rcvn_1                     |
///          |                             | | max           | | 60.0 s                       | | gsv_sc1_2 - rcvn_2                     |
///          +-----------------------------+-----------------+--------------------------------+------------------------------------------+
///
///      **Test Coverage**
///
///          +---------------------------------------------------------+-----------------------------------------------------+
///          | Testcase                                                | Test methods                                        |
///          +=========================================================+=====================================================+
///          | `SwCluster1_ConstructRecoveryNotificationSuccessfully`_ | | - Equivalence / Boundary:                         |
///          |                                                         | |   - Supervised Process: StmExmType, NonStmExmType |
///          |                                                         | |   - RecoveryNotificationTimeout: min, max         |
///          |                                                         | | - Classification Tree:                            |
///          |                                                         | |   - OneNotificationPerGSV                         |
///          |                                                         | |   - AutoGeneratedNotification                     |
///          |                                                         | | - Interface Testing                               |
///          +---------------------------------------------------------+-----------------------------------------------------+
///          | `SwCluster1_FailToConstructRecoveryNotification`_       | | - Classification Tree:                            |
///          |                                                         | |   - FailedConstruction                            |
///          |                                                         | | - Fault Injection                                 |
///          +---------------------------------------------------------+-----------------------------------------------------+
///          | `SwCluster3_ConstructAllSuccessfully`_                  | | - Classification Tree:                            |
///          |                                                         | |   - ZeroNotificationPerGSV                        |
///          +---------------------------------------------------------+-----------------------------------------------------+
///          | `SwCluster4_ConstructRecoveryNotificationSuccessfully`_ | | - Equivalence:                                    |
///          |                                                         | |   - RecoveryNotificationTimeout: mid              |
///          |                                                         | | - Classification Tree:                            |
///          |                                                         | |   - MultipleNotificationsPerGSV                   |
///          +---------------------------------------------------------+-----------------------------------------------------+
///   
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesConstructRecoveryNotification
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_ConstructRecoveryNotificationSuccessfully)
{
    // start_SwCluster1_ConstructRecoveryNotificationSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareGlobalSupervisions());

    // 1
    uint16_t numNotifications{5};
    ASSERT_TRUE(flatCfgFactory->createRecoveryNotifications(notification, globalSupervision));
    ASSERT_EQ(notification.size(), numNotifications);

    // 2
    ASSERT_TRUE(isInVector(notification, globalSupervision,
                           {/*notificationName*/ "rcvn_1", /*linkedGlobalNamesExpected*/ {"gsv_sc1_1"},
                            /*timeout*/ 1U}));

    ASSERT_TRUE(isInVector(notification, globalSupervision,
                           {/*notificationName*/ "rcvn_2", /*linkedGlobalNamesExpected*/ {"gsv_sc1_2"},
                            /*timeout*/ 60'000'000'000U}));

    ASSERT_TRUE(
        isInVector(notification, globalSupervision,
                   {/*notificationName*/ "", /*linkedGlobalNamesExpected*/ {"gsv_sc1_3", "gsv_sc1_4", "gsv_sc1_5"},
                    /*timeout*/ std::numeric_limits<uint64_t>::max()}));
    // end_SwCluster1_ConstructRecoveryNotificationSuccessfully
}
/// @page FactoryCompTestCasesConstructRecoveryNotification
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`SwCluster1_ConstructRecoveryNotificationSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ======================================================= ================================================
/// Test Step Inputs                                                  Expected Results
/// ========= ======================================================= ================================================
///  Setup    | Configure recovery notifications according to         | No error in configuration
///           | equivalence class, boundary value analysis and        |
///           | classification tree from test design.                 |
///           | Initialize and prepare global supervisions.           | Initialization is successful.
///    1      | Construct recovery notifications.                     | Construction of recovery notifications is
///           |                                                       | successful.
///    2      | Scan constructed recovery notifications.              | All configured recovery notifications using
///           |                                                       | equivalence class, boundary value analysis
///           |                                                       | and classification tree are found.
/// ========= ======================================================= ================================================
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_ConstructRecoveryNotificationSuccessfully
///        :end-before: end_SwCluster1_ConstructRecoveryNotificationSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster4_ConstructRecoveryNotificationSuccessfully)
{
    // start_SwCluster4_ConstructRecoveryNotificationSuccessfully
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_SingleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareGlobalSupervisions());

    uint16_t numNotifications{3};
    ASSERT_TRUE(flatCfgFactory->createRecoveryNotifications(notification, globalSupervision));
    ASSERT_EQ(notification.size(), numNotifications);

    const std::string kBasename("rcvn_sc4_");
    timers::NanoSecondType timeout = 500000000;
    for (size_t count{1}; count <= numNotifications; ++count)
    {
        ASSERT_TRUE(isInVector(notification, globalSupervision,
                               {/*notificationName*/ kBasename + std::to_string(count),
                                /*linkedGlobalNamesExpected*/ {"gsv_sc4_1"}, timeout}));
        timeout *= 2;
    }
    // end_SwCluster4_ConstructRecoveryNotificationSuccessfully
}
/// @page FactoryCompTestCasesConstructRecoveryNotification
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster4_ConstructRecoveryNotificationSuccessfully`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster4_ConstructRecoveryNotificationSuccessfully
///        :end-before: end_SwCluster4_ConstructRecoveryNotificationSuccessfully
///
/// @endverbatim
/// @}

TEST_F(Factory_SCT_DefaultConfig, SwCluster1_FailToConstructRecoveryNotification)
{
    // start_SwCluster1_FailToConstructRecoveryNotification
    // Setup
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervisionRecovery"));
    ASSERT_TRUE(prepareGlobalSupervisions());

    // Simulate insufficient memory
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(recovery::Notification) * 5;

    // Construction fails
    ASSERT_FALSE(flatCfgFactory->createRecoveryNotifications(notification, globalSupervision));
    s_mockNewfailNewOperation = false;
    // end_SwCluster1_FailToConstructRecoveryNotification
}
/// @page FactoryCompTestCasesConstructRecoveryNotification
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SwCluster1_FailToConstructRecoveryNotification`
///
///     .. literalinclude:: ../factory/flatcfg/Factory_SCT.cpp
///        :language: cpp
///        :start-after: start_SwCluster1_FailToConstructRecoveryNotification
///        :end-before: end_SwCluster1_FailToConstructRecoveryNotification
///
/// @endverbatim
/// @}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory SwCluster Loading
///      -------------------------
///
///      **Test Method**
///          - Interface Test
///          - Pairwise Testing
///
///      **Test Scope**
///
///          Loading of different software clusters in factory component (:ref:`factory-init-flatcfg`)
///
///      **Test Design**
///
///          Tested Interface
///
///             - all public interfaces of class FlatCfgFactory (see individual tests above)
///
///          Pairwise Testing Parameters
///
///          +-----------------------+-----------------------------------------+
///          | Parameter             | Values                                  |
///          +=======================+=========================================+
///          | Interfaces            | SingleInterface, MultipleInterfaces     |
///          +-----------------------+-----------------------------------------+
///          | Supervisions          | SingleSupervision, MultipleSupervisions |
///          +-----------------------+-----------------------------------------+
///          | RecoveryNotifications | NoNotification, MultipleNotifications   |
///          +-----------------------+-----------------------------------------+
///
///          Pairwise Testing
///
///          +-------+--------------------+----------------------+-----------------------+
///          | PT Id | Interface          | Supervision          | Notification          |
///          +=======+====================+======================+=======================+
///          | 1     | MultipleInterfaces | MultipleSupervisions | MultipleNotifications |
///          +-------+--------------------+----------------------+-----------------------+
///          | 2     | MultipleInterfaces | MultipleSupervisions | NoNotification        |
///          +-------+--------------------+----------------------+-----------------------+
///          | 3     | SingleInterface    | SingleSupervision    | NoNotification        |
///          +-------+--------------------+----------------------+-----------------------+
///
///             - Note: The goal of pairwise testing here is to check if configuration is loaded sucessfully when any 
///               one pairwise parameter (or sub-containers of parameter) is not configured in arxml.  For this reason, 
///               all possible combinations are not exhaustively covered. 
///               Note: Interface is to be configured mandatorily.
///             - Pair "SingleInterface,SingleSupervision,MultipleNotifications" is planned to be covered in WI 53284.
///
///      **Test Coverage**
///
///          +-----------------------------------------+-------+
///          | Test                                    | PT Id |
///          +=========================================+=======+
///          | SwCluster1_*                            | 1     |
///          +-----------------------------------------+-------+
///          | `SwCluster2_ConstructAllSuccessfully`_  | 2     |
///          +-----------------------------------------+-------+
///          | `SwCluster3_ConstructAllSuccessfully`_  | 3     |
///          +-----------------------------------------+-------+
///   
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesSwClusterLoading
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @page FactoryCompTestCasesSwClusterLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster2_ConstructAllSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ========================================================== ============================================
/// Test Step Inputs                                                     Expected Results
/// ========= ========================================================== ============================================
///    1      | Initialize factory and prepare global supervisions.      | Global supervisions are constructed.
///    2      | Construct all objects for SwCluster2                     | Construction of all objects is successful.
///           |                                                          |  No of process states = 1
///           |                                                          |  No of IPCs = 1
///           |                                                          |  No of interfaces = 1
///           |                                                          |  No of supervision checkpoints = 6
///           |                                                          |  No of alive supervisions = 1
///           |                                                          |  No of deadline supervisions = 1
///           |                                                          |  No of logical supervisions = 1
///           |                                                          |  No of local supervisions = 1
///           |                                                          |  No of global supervisions = 1
///           |                                                          |  No of notifications = 0
/// ========= ========================================================== ============================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster2_ConstructAllSuccessfully)
{
    // 1
    ASSERT_TRUE(initializeFlatCfgFactory("CT_MultipleInterfaceSupervision"));

    // 2
    ASSERT_TRUE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    ASSERT_EQ(processStates.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 1);

    ASSERT_TRUE(
        flatCfgFactory->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates));
    ASSERT_EQ(supervisedEntityInterfaces.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces, processStates));
    ASSERT_EQ(checkpoints.size(), 6);

    ASSERT_TRUE(flatCfgFactory->createAliveSupervisions(aliveSupervision, checkpoints, processStates));
    ASSERT_EQ(aliveSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    ASSERT_EQ(deadlineSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    ASSERT_EQ(logicalSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                        logicalSupervision));
    ASSERT_EQ(localSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    ASSERT_EQ(globalSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createRecoveryNotifications(notification, globalSupervision));
    ASSERT_EQ(notification.size(), 0);
}

/// @page FactoryCompTestCasesSwClusterLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`SwCluster3_ConstructAllSuccessfully`
/// | :need:`TPS_MANI_03544`
///
/// ========= ========================================================== ============================================
/// Test Step Inputs                                                     Expected Results
/// ========= ========================================================== ============================================
///    1      | Initialize factory and prepare global supervisions.      | Global supervisions are constructed.
///    2      | Construct all objects for SwCluster3                     | Construction of all objects is successful.
///           |                                                          |  No of process states = 1
///           |                                                          |  No of IPCs = 1
///           |                                                          |  No of interfaces = 1
///           |                                                          |  No of supervision checkpoints = 1
///           |                                                          |  No of alive supervisions = 1
///           |                                                          |  No of deadline supervisions = 0
///           |                                                          |  No of logical supervisions = 0
///           |                                                          |  No of local supervisions = 1
///           |                                                          |  No of global supervisions = 1
///           |                                                          |  No of notifications = 0
/// ========= ========================================================== ============================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, SwCluster3_ConstructAllSuccessfully)
{
    // 1
    ASSERT_TRUE(initializeFlatCfgFactory("CT_SingleInterfaceSupervision"));

    // 2
    ASSERT_TRUE(flatCfgFactory->createProcessStates(processStates, processStateReader));
    ASSERT_EQ(processStates.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 1);

    ASSERT_TRUE(
        flatCfgFactory->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates));
    ASSERT_EQ(supervisedEntityInterfaces.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces, processStates));
    ASSERT_EQ(checkpoints.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createAliveSupervisions(aliveSupervision, checkpoints, processStates));
    ASSERT_EQ(aliveSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    ASSERT_EQ(deadlineSupervision.size(), 0);

    ASSERT_TRUE(flatCfgFactory->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    ASSERT_EQ(logicalSupervision.size(), 0);

    ASSERT_TRUE(flatCfgFactory->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                        logicalSupervision));
    ASSERT_EQ(localSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    ASSERT_EQ(globalSupervision.size(), 1);

    ASSERT_TRUE(flatCfgFactory->createRecoveryNotifications(notification, globalSupervision));
    ASSERT_EQ(notification.size(), 0);
}

static constexpr factory::MachineConfigFactory::SupervisionBufferConfig k_middleBufferConfig{100, 101, 102,
                                                                                             103, 104, 512};

static constexpr factory::MachineConfigFactory::SupervisionBufferConfig k_minBufferConfig{20, 20, 20, 20, 20, 512};

static constexpr factory::MachineConfigFactory::SupervisionBufferConfig k_maxBufferConfig{550, 550, 550, 550, 550, 512};

void checkBufferConfigValues(const factory::MachineConfigFactory::SupervisionBufferConfig& f_actualBufferConfig,
                             const factory::MachineConfigFactory::SupervisionBufferConfig& f_expectedBufferConfig)
{
    ASSERT_THAT(f_actualBufferConfig.bufferSizeAliveSupervision, Eq(f_expectedBufferConfig.bufferSizeAliveSupervision));
    ASSERT_THAT(f_actualBufferConfig.bufferSizeDeadlineSupervision,
                Eq(f_expectedBufferConfig.bufferSizeDeadlineSupervision));
    ASSERT_THAT(f_actualBufferConfig.bufferSizeLogicalSupervision,
                Eq(f_expectedBufferConfig.bufferSizeLogicalSupervision));
    ASSERT_THAT(f_actualBufferConfig.bufferSizeLocalSupervision, Eq(f_expectedBufferConfig.bufferSizeLocalSupervision));
    ASSERT_THAT(f_actualBufferConfig.bufferSizeGlobalSupervision,
                Eq(f_expectedBufferConfig.bufferSizeGlobalSupervision));
    ASSERT_THAT(f_actualBufferConfig.bufferSizeSupervisedEntity, Eq(f_expectedBufferConfig.bufferSizeSupervisedEntity));
}

// clang-format off
/// @page FactoryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      Factory Machine Configuration Loading
///      -------------------------------------
///
///      **Test Method**
///          - Interface Test
///          - Classification Tree
///          - Equivalence Class
///          - Boundary Value Analysis
///          - Fault Injection
///
///      **Test Scope**
///
///          Loading of machine configuration in factory component (:ref:`factory-init-machine-cfg`)
///
///      **Test Design**
///
///          Tested Interfaces
///
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::MachineConfigFactory()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::~MachineConfigFactory()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::init()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::getDeviceConfigurations()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::getCycleTimeInNs()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::isPhmShutdownEnabled()`
///             - :cpp:func:`bosch::vrte::saf::factory::MachineConfigFactory::getSupervisionBufferConfig()`
///
///          Classification Tree
///
///          .. uml:: ../factory/flatcfg/docs/factory-machine-config-loading-classi-tree.puml
///
///      **Test Coverage**
///
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | Test                                                  | TestStep | EC:MachineConfig.PhmConfig | EC:MachineConfig.watchdog0 | CT nodes                                 |
///          +=======================================================+==========+============================+============================+==========================================+
///          | `LoadMachineConfigurationSuccessfully`_               | 2        | valid                      |                            | PhmConfig->MiddleValues                  |
///          |                                                       +----------+----------------------------+----------------------------+------------------------------------------+
///          |                                                       | 3        |                            | valid                      | WatchdogConfig->WatchdogConfigured       |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | `LoadMachineConfigWOWatchdogsConfiguredSuccessfully`_ | 3        | valid                      | valid but not configured   | WatchdogConfig->WatchdogNotConfigured    |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | `LoadMachineConfigWOPhmConfiguredSuccessfully`_       | 2        | valid but not configured   | valid                      | PhmConfig->PhmConfigNotExists            |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | `VerifyMachineConfigMinBufferValues`_                 | 2        | valid                      |                            | PhmConfig->MinValues                     |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | `VerifyMachineConfigMaxBufferValues`_                 | 2        | valid                      |                            | PhmConfig->MaxValues                     |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///          | `LoadMachineConfigurationFailed`_                     | 3        | invalid                    |                            | FailedLoading                            |
///          |                                                       +----------+----------------------------+----------------------------+------------------------------------------+
///          |                                                       | 4        |                            | invalid                    | FailedLoading                            |
///          +-------------------------------------------------------+----------+----------------------------+----------------------------+------------------------------------------+
///
///   
///      **Test cases**
///
///      .. doxygenpage:: FactoryCompTestCasesMachineConfigurationLoading
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify loading of min buffer settings**
///
/// _`VerifyMachineConfigMinBufferValues`
///
///      **Configuration:**
///          .. literalinclude:: ../../../_doc/_gen/Factory_SCT_min_buffer_settings.arxml
///              :language: html
///              :start-after: begin_phmTest_machine
///              :end-before: end_phmTest_machine
///
/// ========= ========================================= =============================================================
/// Test Step Inputs                                            Expected objects
/// ========= ========================================= =============================================================
///     1     | Initialize machine config factory       | Successfully initialized
///     2     | Retrieve PhmConfig settings             | All values match the values defined in ARXML
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_MinBufferSettingsConfig, VerifyMachineConfigMinBufferValues)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_minBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(10000000 /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));
}

/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify loading of max buffer settings**
///
/// _`VerifyMachineConfigMaxBufferValues`
///
///      **Configuration:**
///          .. literalinclude:: ../../../_doc/_gen/Factory_SCT_max_buffer_settings.arxml
///              :language: html
///              :start-after: begin_phmTest_machine
///              :end-before: end_phmTest_machine
///
/// ========= ========================================= =============================================================
/// Test Step Inputs                                            Expected objects
/// ========= ========================================= =============================================================
///     1     | Initialize machine config factory       | Successfully initialized
///     2     | Retrieve PhmConfig settings             | All values match the values defined in ARXML
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_MaxBufferSettingsConfig, VerifyMachineConfigMaxBufferValues)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_maxBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(60000000000 /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(false));
}

/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify loading of machine configuration**
///
/// _`LoadMachineConfigurationSuccessfully`
///
///      **Configuration:**
///          .. literalinclude:: ../../../_doc/_gen/Factory_SCT_default_settings.arxml
///              :language: html
///              :start-after: begin_phmTest_machine
///              :end-before: end_phmTest_machine
///
/// ========= ========================================= =============================================================
/// Test Step Inputs                                            Expected objects
/// ========= ========================================= =============================================================
///     1     | Initialize machine config factory       | Successfully initialized
///     2     | Retrieve PhmConfig settings             | All values match the values defined in ARXML
///           |                                         | Default value is expected for `bufferSizeSupervisedEntity`
///     3     | Retrieve the watchdog settings          | All values match the values defined in ARXML
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_DefaultConfig, LoadMachineConfigurationSuccessfully)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_middleBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(50 * 1000000 /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));

    // 3
    const auto watchdogs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(watchdogs.has_value());
    ASSERT_THAT(*watchdogs, SizeIs(1));
    ASSERT_THAT((*watchdogs)[0].fileName, Eq("/dev/watchdog"));
    ASSERT_THAT((*watchdogs)[0].timeoutMax, Eq(123));
    ASSERT_THAT((*watchdogs)[0].canBeDeactivated, Eq(true));
    ASSERT_THAT((*watchdogs)[0].needsMagicClose, Eq(true));
}

/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify loading of machine configuration without any watchdogs configured**
///
/// _`LoadMachineConfigWOWatchdogsConfiguredSuccessfully`
///
///      **Configuration:**
///          .. literalinclude:: ../../../_doc/_gen/Factory_SCT_no_watchdog_settings.arxml
///              :language: html
///              :start-after: begin_phmTest_machine
///              :end-before: end_phmTest_machine
///
/// ========= ========================================= =============================================================
/// Test Step Inputs                                            Expected objects
/// ========= ========================================= =============================================================
///     1     | Initialize machine config factory       | Successfully initialized
///     2     | Retrieve PhmConfig settings             | All values match the values defined in ARXML
///           |                                         | Default value is expected for `bufferSizeSupervisedEntity`
///     3     | Retrieve the watchdog settings          | Empty list is retrieved
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_PhmConfigOnly, LoadMachineConfigWOWatchdogsConfiguredSuccessfully)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_middleBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(50 * 1000000 /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));

    // 3
    const auto watchdogs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(watchdogs.has_value());
    ASSERT_THAT(*watchdogs, SizeIs(0));
}

/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case: Verify loading of machine configuration without PhmConfig defined**
///
/// _`LoadMachineConfigWOPhmConfiguredSuccessfully`
///
///      **Configuration:**
///          .. literalinclude:: ../../../_doc/_gen/Factory_SCT_no_PhmConfig.arxml
///              :language: html
///              :start-after: begin_phmTest_machine
///              :end-before: end_phmTest_machine
///
/// ========= ========================================= =============================================================
/// Test Step Inputs                                            Expected objects
/// ========= ========================================= =============================================================
///     1     | Initialize machine config factory       | Successfully initialized
///     2     | Retrieve PhmConfig settings             | All values match the default values
///     3     | Retrieve the watchdog settings          | All values match the values defined in ARXML
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_SCT_WatchdogConfigOnly, LoadMachineConfigWOPhmConfiguredSuccessfully)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_defaultBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(10000000U /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(false));

    // 3
    const auto watchdogs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(watchdogs.has_value());
    ASSERT_THAT(*watchdogs, SizeIs(1));
    ASSERT_THAT((*watchdogs)[0].fileName, Eq("/dev/watchdog0"));
    ASSERT_THAT((*watchdogs)[0].timeoutMax, Eq(321));
    ASSERT_THAT((*watchdogs)[0].canBeDeactivated, Eq(false));
    ASSERT_THAT((*watchdogs)[0].needsMagicClose, Eq(false));
}

// clang-format off
/// @page FactoryCompTestCasesMachineConfigurationLoading
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`LoadMachineConfigurationFailed`
///
/// ========= ================================================= ============================================================= 
/// Test Step Inputs                                             Expected objects
/// ========= ================================================= =============================================================
///   SETUP   | Fixture pointing to a non-existing ecucfg path  |
///     1     | Initialize machine config factory               | Failed to initialize
///     2     | Retrieve PhmConfig settings                     | All values match the default values
///     3     | Retrieve the watchdog settings                  | Empty list
/// ========= ================================================= =============================================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Factory_SCT_NonExistingConfig, LoadMachineConfigurationFailed)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_FALSE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    checkBufferConfigValues(bufferConfig, k_defaultBufferConfig);

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(10000000U /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(false));

    // 3
    const auto watchdogs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(watchdogs.has_value());
    ASSERT_THAT(*watchdogs, SizeIs(0));
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    return result;
}
