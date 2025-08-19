//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"

#include <cmath>
#include <cstring>

#include "bosch/vrte/saf/factory/IPhmFactory.hpp"
#include "bosch/vrte/saf/factory/PhmEcuCfgTranslator.hpp"
#include "bosch/vrte/saf/factory/StaticConfig.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Alive.hpp"
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "bosch/vrte/saf/supervision/Logical.hpp"
#include "bosch/vrte/saf/supervision/SupervisionCfg.hpp"
#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

namespace
{
/// @brief Prefix for all log messages
static constexpr char const* kLogPrefix = "Factory for FlatCfg AR21-11:";
}  // namespace

/* RULECHECKER_comment(0, 7, check_incomplete_data_member_construction, "Members processDataBase is not \
required to be initialized using member initializer list.", true_no_defect) */
FlatCfgFactory::FlatCfgFactory(factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig) :
    IPhmFactory(),
    bufferConfig(f_bufferConfig),
    flatBuffer_p(nullptr),
    loadBuffer_p(nullptr),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory))
{
    static_cast<void>(flatBuffer_p);
}

bool FlatCfgFactory::init(flatcfg::FlatCfg& f_flatCfgPhm_r, const ara::core::String& f_nameSwCluster_r)
{
    bool isSuccess{false};

    ara::core::Result<std::shared_ptr<void>> resultLoad = f_flatCfgPhm_r.load(f_nameSwCluster_r);
    if (resultLoad.HasValue())
    {
        loadBuffer_p = resultLoad.Value();
        flatBuffer_p = PHMFlatBuffer::GetPHMEcuCfg(loadBuffer_p.get());

        if (flatBuffer_p != nullptr)
        {
            isSuccess = true;
        }
        else
        {
            logger_r.LogError() << kLogPrefix << "Reading PHM configuration from FlatCfg failed.";
        }
    }
    else
    {
        logger_r.LogError() << kLogPrefix << "Loading Software Cluster (" << f_nameSwCluster_r
                            << ") failed with error: " << resultLoad.Error().Message();
    }

    if (isSuccess)
    {
        auto initResult = processDataBase.Init();
        if (!initResult.HasValue())
        {
            logger_r.LogError() << kLogPrefix << "Failed with initialization error (Process Database Client):"
                                << initResult.Error().Message();
            isSuccess = false;
        }
    }

    return isSuccess;
}

bool FlatCfgFactory::createProcessStates(ara::core::Vector<ifexm::ProcessState>& f_processStates_r,
                                         ifexm::ProcessStateReader& f_processStateReader_r)
{
    bool isSuccess{true};

    if (flatBuffer_p->Process() != nullptr)
    {
        try
        {
            f_processStates_r.reserve(static_cast<size_t>(flatBuffer_p->Process()->size()));
            for (auto process_p : *flatBuffer_p->Process())
            {
                // Construct Process States
                ifexm::ProcessCfg processCfg;
                ara::core::StringView processShortName(process_p->shortName()->c_str());

                processCfg.processShortName = processShortName;
                const ara::core::String processPath(process_p->autosarPath()->c_str());
                processCfg.processId = processDataBase.GetIdByProcess(processPath);
                if (processCfg.processId == -1)
                {
                    isSuccess = false;
                    break;
                }

                f_processStates_r.emplace_back(processCfg);

                isSuccess = f_processStateReader_r.registerProcessState(f_processStates_r.back(), processCfg.processId);
                if (!isSuccess)
                {
                    break;
                }

                const ara::core::String processShortNameRead(f_processStates_r.back().getConfigName());
                logger_r.LogDebug() << kLogPrefix << "Successfully created Process States:" << processShortNameRead;
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix
                                << "Could not create Process States due to exception:" << f_exception_r.what();
        }
    }
    else
    {
        isSuccess = false;
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed Process States:"
                           << static_cast<uint64_t>(f_processStates_r.size());
    }
    else
    {
        // Deregister all constructed process states
        for (auto& processState_r : f_processStates_r)
        {
            f_processStateReader_r.deregisterProcessState(processState_r, processState_r.getProcessId());
        }
        f_processStates_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary Process States.";
    }

    return isSuccess;
}

bool FlatCfgFactory::createSupervisedEntityIfIpcs(ara::core::Vector<ipc::SharedMemory>& f_interfaceIpcs_r)
{
    bool isSuccess{true};
    if (flatBuffer_p->PhmSupervisedEntityInterface() != nullptr)
    {
        try
        {
            f_interfaceIpcs_r.reserve(static_cast<size_t>(flatBuffer_p->PhmSupervisedEntityInterface()->size()));

            for (auto phmSupervisedEntityInterface_p : *flatBuffer_p->PhmSupervisedEntityInterface())
            {
                ara::core::String pathInterface{"/"};
                pathInterface = pathInterface + phmSupervisedEntityInterface_p->interfacePath()->c_str();
                const uint32_t sizeOfSupEntitySharedMemory{
                    ifappl::SupervisedEntityIfDaemon::calculateSizeOfDataExchange(
                        ifappl::k_maxCheckpointBufferElements)};

                f_interfaceIpcs_r.emplace_back(pathInterface.c_str(), sizeOfSupEntitySharedMemory);
                if (f_interfaceIpcs_r.back().create())
                {
                    logger_r.LogDebug() << kLogPrefix
                                        << "Successfully created supervised entity interface IPC with path:"
                                        << f_interfaceIpcs_r.back().getPath();
                }
                else
                {
                    isSuccess = false;
                    logger_r.LogError() << kLogPrefix << "Could not create supervised entity interface IPC with path:"
                                        << f_interfaceIpcs_r.back().getPath();
                    break;
                }
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix << "Could not create supervised entity interface IPC due to exception:"
                                << f_exception_r.what();
        }
    }
    else
    {
        isSuccess = false;
        logger_r.LogError() << kLogPrefix
                            << "Could not create supervised entity interface IPCs due to missing configuration";
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed supervised entity interface IPCs:"
                           << static_cast<uint64_t>(f_interfaceIpcs_r.size());
    }
    else
    {
        for (auto& ipc : f_interfaceIpcs_r)
        {
            static_cast<void>(ipc.destroy());
        }
        f_interfaceIpcs_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary supervised entity interface IPCs.";
    }

    return isSuccess;
}

bool FlatCfgFactory::createSupervisedEntityIf(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                              const ara::core::Vector<ipc::SharedMemory>& f_interfaceIpcs_r,
                                              ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isSuccess{true};
    try
    {
        uint32_t index{0U};
        f_interfaces_r.reserve(f_interfaceIpcs_r.size());
        for (auto& interfaceIpc : f_interfaceIpcs_r)
        {
            /* RULECHECKER_comment(0, 5, check_cast_pointer_void, "FlatCfg generated void pointer must be typecasted to\
             object type.", true_no_defect) */
            f_interfaces_r.emplace_back(static_cast<ifappl::SupervisedEntityHeader*>(interfaceIpc.getPointer()),
                                        interfaceIpc.getPath());
            f_interfaces_r.back().setCheckpointBufferSize(ifappl::k_maxCheckpointBufferElements);

            // Shared Memories (f_interfaceIpcs_r) has also been created from PhmSupervisedEntityInterface config
            // Accessing the same index (vector <-> config vector) is mapping the same configuration.
            auto refProcessIndex = flatBuffer_p->PhmSupervisedEntityInterface()->Get(index)->refProcessIndex();
            f_processStates_r.at(static_cast<size_t>(refProcessIndex)).attachObserver(f_interfaces_r.back());

            logger_r.LogDebug() << kLogPrefix << "Successfully created SupervisedEntityInterface:"
                                << f_interfaces_r.back().getInterfaceName();
            index++;
        }

        logger_r.LogInfo() << kLogPrefix << "Number of constructed supervised entity interfaces:"
                           << static_cast<uint64_t>(f_interfaces_r.size());
    }
    catch (const std::exception& f_exception_r)
    {
        isSuccess = false;
        f_interfaces_r.clear();
        logger_r.LogError() << kLogPrefix
                            << "Could not create all necessary supervised entity interfaces due to exception:"
                            << f_exception_r.what();
    }

    return isSuccess;
}

bool FlatCfgFactory::createSupervisionCheckpoints(ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                  ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r)
{
    bool isSuccess{true};

    if (flatBuffer_p->PhmSupervisionCheckpoint() != nullptr)
    {
        auto numberOfCheckpoints = flatBuffer_p->PhmSupervisionCheckpoint()->size();
        try
        {
            f_checkpoints_r.reserve(static_cast<size_t>(numberOfCheckpoints));

            for (auto phmSupervisionCheckpoint_p : *flatBuffer_p->PhmSupervisionCheckpoint())
            {
                const char* const checkpointCfgName{phmSupervisionCheckpoint_p->shortName()->c_str()};
                const uint32_t checkpointIdTemp = phmSupervisionCheckpoint_p->iref()->checkpointId();
                uint32_t supervisedEntityIdTemp = phmSupervisionCheckpoint_p->iref()->supervisedEntityId();
                ara::core::String processShortNameTemp(phmSupervisionCheckpoint_p->iref()->processShortName()->c_str());
                ara::core::String portPrototypeTemp(phmSupervisionCheckpoint_p->iref()->portPrototype()->c_str());
                ara::core::String pathInterfaceNew;

                f_checkpoints_r.emplace_back(checkpointCfgName, checkpointIdTemp);
                pathInterfaceNew = "/phm_" + processShortNameTemp + "_" + ara::core::to_string(supervisedEntityIdTemp) +
                                   "_" + portPrototypeTemp;

                if (attachCheckpointToInterface(f_checkpoints_r.back(), pathInterfaceNew, f_interfaces_r))
                {
                    logger_r.LogDebug() << kLogPrefix << "Successfully created supervision checkpoint:"
                                        << f_checkpoints_r.back().getConfigName();
                }
                else
                {
                    logger_r.LogError() << kLogPrefix
                                        << "Interface for supervision checkpoint was not found for checkpoint:"
                                        << checkpointCfgName;
                    isSuccess = false;
                    break;
                }
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix << "Could not create supervision worker objects, due to exception:"
                                << f_exception_r.what();
        }
    }
    else
    {
        isSuccess = false;
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed supervision checkpoints:"
                           << static_cast<uint64_t>(f_checkpoints_r.size());
    }
    else
    {
        f_checkpoints_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary supervision checkpoints.";
    }

    return isSuccess;
}

bool FlatCfgFactory::createAliveSupervisions(ara::core::Vector<supervision::Alive>& f_alive_r,
                                             ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                             ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isSuccess{true};

    // If PhmAliveSupervision is not configured in configuration files, nullptr is returned by PhmAliveSupervision().
    // It is valid to have empty (zero) PhmAliveSupervision in the configuration.
    if (flatBuffer_p->PhmAliveSupervision() != nullptr)
    {
        auto numberOfAliveSup = flatBuffer_p->PhmAliveSupervision()->size();
        try
        {
            f_alive_r.reserve(static_cast<size_t>(numberOfAliveSup));

            for (auto phmAliveSupervision_p : *flatBuffer_p->PhmAliveSupervision())
            {
                // Collect Alive Supervision configuration
                const char* nameCfgAlive_p{phmAliveSupervision_p->ruleContextKey()->c_str()};
                saf::timers::NanoSecondType aliveReferenceCycleCfg{
                    timers::TimeConversion::convertMilliSecToNanoSec(phmAliveSupervision_p->aliveReferenceCycle())};
                uint32_t minAliveIndicationsCfg{phmAliveSupervision_p->minAliveIndications()};
                uint32_t maxAliveIndicationsCfg{phmAliveSupervision_p->maxAliveIndications()};
                bool isMinCheckDisabledCfg{phmAliveSupervision_p->isMinCheckDisabled()};
                bool isMaxCheckDisabledCfg{phmAliveSupervision_p->isMaxCheckDisabled()};
                uint32_t failedCyclesToleranceCfg{phmAliveSupervision_p->failedSupervisionCyclesTolerance()};
                uint32_t refCheckPointIndexTemp{phmAliveSupervision_p->refCheckPointIndex()};

                // Collect referenced FunctionGroupStates for Alive Supervision
                ara::core::Vector<ara::core::String> refFunctionGroupStates;
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmAliveSupervision_p->refFunctionGroupStates()->size()));
                for (auto refFunctionGroupState_p : *phmAliveSupervision_p->refFunctionGroupStates())
                {
                    refFunctionGroupStates.push_back(refFunctionGroupState_p->autosarPath()->c_str());
                }

                ara::core::Vector<int16_t> refFunctGroupStateIds;
                refFunctGroupStateIds.resize(refFunctionGroupStates.size());
                refFunctGroupStateIds = processDataBase.GetFunctionGroupStateIdsByNames(refFunctionGroupStates);
                for (const auto& refFGId : refFunctGroupStateIds)
                {
                    if (refFGId == -1)
                    {
                        isSuccess = false;
                        break;
                    }
                }
                if (!isSuccess)
                {
                    break;
                }

                // Construct Alive Supervision
                supervision::AliveSupervisionCfg aliveSupCfg(
                    f_checkpoints_r.at(static_cast<size_t>(refCheckPointIndexTemp)), refFunctGroupStateIds);

                aliveSupCfg.cfgName_p = nameCfgAlive_p;
                aliveSupCfg.aliveReferenceCycle = aliveReferenceCycleCfg;
                aliveSupCfg.minAliveIndications = minAliveIndicationsCfg;
                aliveSupCfg.maxAliveIndications = maxAliveIndicationsCfg;
                aliveSupCfg.isMinCheckDisabled = isMinCheckDisabledCfg;
                aliveSupCfg.isMaxCheckDisabled = isMaxCheckDisabledCfg;
                aliveSupCfg.failedCyclesTolerance = failedCyclesToleranceCfg;
                aliveSupCfg.checkpointBufferSize = bufferConfig.bufferSizeAliveSupervision;
                f_alive_r.emplace_back(aliveSupCfg);

                // Subscribe created Alive Supervision to ProcessState class
                f_processStates_r.at(static_cast<size_t>(phmAliveSupervision_p->refProcessIndex()))
                    .attachObserver(f_alive_r.back());

                logger_r.LogDebug() << kLogPrefix << "Successfully created alive supervision worker object:"
                                    << f_alive_r.back().getConfigName();
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix
                                << "Could not create all necessary alive supervision "
                                   "worker objects, due to exception:"
                                << f_exception_r.what();
        }
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix
                           << "Number of constructed alive supervisions:" << static_cast<uint64_t>(f_alive_r.size());
    }
    else
    {
        f_alive_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary alive supervision worker objects";
    }

    return isSuccess;
}

bool FlatCfgFactory::createLogicalSupervisions(ara::core::Vector<supervision::Logical>& f_logical_r,
                                               ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                               ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isSuccess{true};

    // If PhmLogicalSupervision is not configured in configuration files, nullptr is returned by
    // PhmLogicalSupervision(). It is valid to have empty (zero) PhmLogicalSupervision in the configuration.
    if (flatBuffer_p->PhmLogicalSupervision() != nullptr)
    {
        try
        {
            f_logical_r.reserve(static_cast<size_t>(flatBuffer_p->PhmLogicalSupervision()->size()));
            for (auto* supervision_p : *flatBuffer_p->PhmLogicalSupervision())
            {
                // Collect referenced FunctionGroupStates

                ara::core::Vector<ara::core::String> states;

                // NOTE: Tooling ensures that supervision_p->refFunctionGroupStates() return a valid pointer -> no check
                //       necessary!
                states.reserve(static_cast<size_t>(supervision_p->refFunctionGroupStates()->size()));
                for (auto* state_p : *supervision_p->refFunctionGroupStates())
                {
                    // NOTE: Tooling ensures that state_p->autosarPath() return a valid pointer -> no check
                    //       necessary!
                    states.emplace_back(state_p->autosarPath()->c_str());
                }

                ara::core::Vector<int16_t> stateIds;
                stateIds.resize(states.size());
                stateIds = processDataBase.GetFunctionGroupStateIdsByNames(states);
                for (const auto& refFGId : stateIds)
                {
                    if (refFGId == -1)
                    {
                        isSuccess = false;
                        break;
                    }
                }
                if (!isSuccess)
                {
                    break;
                }

                // Collect referenced Processes

                ara::core::Vector<ifexm::ProcessState*> refProcesses;

                // NOTE: Tooling ensures that supervision_p->refProcesses() return a valid pointer -> no check
                //       necessary!
                refProcesses.reserve(static_cast<size_t>(supervision_p->refProcesses()->size()));
                for (auto* refProcess_p : *supervision_p->refProcesses())
                {
                    refProcesses.push_back(&f_processStates_r.at(static_cast<size_t>(refProcess_p->index())));
                }

                supervision::LogicalSupervisionCfg cfg(stateIds, refProcesses);
                // NOTE: Tooling ensures that supervision_p->ruleContextKey() return a valid pointer -> no check
                //       necessary!
                cfg.cfgName_p = supervision_p->ruleContextKey()->c_str();
                cfg.checkpointBufferSize = bufferConfig.bufferSizeLogicalSupervision;
                // Construct Logical Supervision
                f_logical_r.emplace_back(cfg);

                // NOTE: As elements of "graphEntries" are pointing to elements of
                //       "graph", "graph" elements shall not be moved once they are created!
                ara::core::Vector<supervision::Logical::GraphElement> graph;
                ara::core::Vector<supervision::Logical::GraphElement*> graphEntries;

                // Create the nodes of the graph

                // NOTE: Tooling ensures that supervision_p->checkpoints() return a valid pointer -> no check
                //       necessary!
                graph.reserve(static_cast<size_t>(supervision_p->checkpoints()->size()));
                for (auto* checkpoint_p : *supervision_p->checkpoints())
                {
                    graph.emplace_back(f_checkpoints_r.at(static_cast<size_t>(checkpoint_p->refCheckPointIndex())),
                                       checkpoint_p->isFinal());
                    if (checkpoint_p->isInitial())
                    {
                        graphEntries.emplace_back(&(graph.back()));
                    }
                }

                // Create the graph edges between the nodes

                // NOTE: Tooling ensures that supervision_p->transitions() return a valid pointer -> no check
                //       necessary!
                for (auto* transition_p : *supervision_p->transitions())
                {
                    graph[static_cast<size_t>(transition_p->checkpointSourceIdx())].addValidNextGraphElement(
                        graph[static_cast<size_t>(transition_p->checkpointTargetIdx())]);
                }

                // Add graph data to the created Logical Supervision
                f_logical_r.back().addGraph(graphEntries, graph);

                // Subscribe created Logical Supervision to ProcessState classes

                // NOTE: Tooling ensures that supervision_p->refProcesses() return a valid pointer -> no check
                //       necessary!
                for (auto* refProcess_p : *supervision_p->refProcesses())
                {
                    f_processStates_r.at(static_cast<size_t>(refProcess_p->index())).attachObserver(f_logical_r.back());
                }

                logger_r.LogDebug() << kLogPrefix << "Successfully created logical supervision worker object:"
                                    << f_logical_r.back().getConfigName();
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix
                                << "Could not create all necessary logical supervision "
                                   "worker objects, due to exception:"
                                << f_exception_r.what();
        }
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed logical supervisions:"
                           << static_cast<uint64_t>(f_logical_r.size());
    }
    else
    {
        f_logical_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary logical supervision worker objects";
    }

    return isSuccess;
}

bool FlatCfgFactory::createDeadlineSupervisions(ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                                ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                                ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isDeadlineSupCfgSuccess{true};

    // If PhmDeadlineSupervision is not configured in configuration files, nullptr is returned by
    // PhmDeadlineSupervision(). It is valid to have empty (zero) PhmDeadlineSupervision in the configuration.
    if (flatBuffer_p->PhmDeadlineSupervision() != nullptr)
    {
        auto numberOfDeadlineSup = flatBuffer_p->PhmDeadlineSupervision()->size();
        try
        {
            f_deadline_r.reserve(static_cast<size_t>(numberOfDeadlineSup));

            for (auto phmDeadlineSupervision_p : *flatBuffer_p->PhmDeadlineSupervision())
            {
                // Collect Deadline Supervision configuration
                const char* nameCfgDeadline_p{phmDeadlineSupervision_p->ruleContextKey()->c_str()};
                bosch::vrte::saf::timers::NanoSecondType minDeadlineTemp{0U};
                bosch::vrte::saf::timers::NanoSecondType maxDeadlineTemp{0U};
                bool flagMinCheckDisabled{false};
                bool flagMaxCheckDisabled{false};

                minDeadlineTemp =
                    timers::TimeConversion::convertMilliSecToNanoSec(phmDeadlineSupervision_p->minDeadline());
                if (minDeadlineTemp == 0U)
                {
                    flagMinCheckDisabled = true;
                }

                if (std::isfinite(phmDeadlineSupervision_p->maxDeadline()))
                {
                    maxDeadlineTemp =
                        timers::TimeConversion::convertMilliSecToNanoSec(phmDeadlineSupervision_p->maxDeadline());
                }
                else
                {
                    maxDeadlineTemp = UINT64_MAX;
                    flagMaxCheckDisabled = true;
                }

                // Collect referenced FunctionGroupStates for Deadline Supervision
                ara::core::Vector<ara::core::String> refFunctionGroupStates;
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmDeadlineSupervision_p->refFunctionGroupStates()->size()));
                for (auto refFunctionGroupState_p : *phmDeadlineSupervision_p->refFunctionGroupStates())
                {
                    refFunctionGroupStates.push_back(refFunctionGroupState_p->autosarPath()->c_str());
                }

                ara::core::Vector<int16_t> refFunctGroupStateIds;
                refFunctGroupStateIds.resize(refFunctionGroupStates.size());
                refFunctGroupStateIds = processDataBase.GetFunctionGroupStateIdsByNames(refFunctionGroupStates);
                for (const auto& refFGId : refFunctGroupStateIds)
                {
                    if (refFGId == -1)
                    {
                        isDeadlineSupCfgSuccess = false;
                        break;
                    }
                }
                if (!isDeadlineSupCfgSuccess)
                {
                    break;
                }

                // Collect referenced Processes for Deadline Supervision
                ara::core::Vector<ifexm::ProcessState*> refProcesses;
                refProcesses.reserve(static_cast<size_t>(phmDeadlineSupervision_p->refProcesses()->size()));
                for (auto refProcess_p : *phmDeadlineSupervision_p->refProcesses())
                {
                    refProcesses.push_back(&f_processStates_r.at(static_cast<size_t>(refProcess_p->index())));
                }

                // Construct Deadline Supervision
                uint32_t f_indexSourceCP_r{phmDeadlineSupervision_p->checkpointTransition()->refSourceCPIndex()};
                uint32_t f_indexTargetCP_r{phmDeadlineSupervision_p->checkpointTransition()->refTargetCPIndex()};

                supervision::DeadlineSupervisionCfg deadlineSupCfg(
                    f_checkpoints_r.at(static_cast<size_t>(f_indexSourceCP_r)),
                    f_checkpoints_r.at(static_cast<size_t>(f_indexTargetCP_r)), refFunctGroupStateIds, refProcesses);
                deadlineSupCfg.cfgName_p = nameCfgDeadline_p;
                deadlineSupCfg.minDeadline = minDeadlineTemp;
                deadlineSupCfg.maxDeadline = maxDeadlineTemp;
                deadlineSupCfg.isMinCheckDisabled = flagMinCheckDisabled;
                deadlineSupCfg.isMaxCheckDisabled = flagMaxCheckDisabled;
                deadlineSupCfg.checkpointBufferSize = bufferConfig.bufferSizeDeadlineSupervision;
                f_deadline_r.emplace_back(deadlineSupCfg);

                // Subscribe created Deadline Supervision to ProcessState classes
                for (auto refProcess_p : *phmDeadlineSupervision_p->refProcesses())
                {
                    f_processStates_r.at(static_cast<size_t>(refProcess_p->index()))
                        .attachObserver(f_deadline_r.back());
                }

                logger_r.LogDebug() << kLogPrefix << "Successfully created deadline supervision worker object:"
                                    << f_deadline_r.back().getConfigName();
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isDeadlineSupCfgSuccess = false;
            logger_r.LogError() << kLogPrefix
                                << "Could not create all necessary deadline supervision "
                                   "worker objects, due to exception:"
                                << f_exception_r.what();
        }
    }

    if (isDeadlineSupCfgSuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed deadline supervisions:"
                           << static_cast<uint64_t>(f_deadline_r.size());
    }
    else
    {
        f_deadline_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary deadline supervision worker objects";
    }

    return isDeadlineSupCfgSuccess;
}

/* RULECHECKER_comment(0, 5, check_max_parameters, "The 4 parameters is better handled individually instead of further\
 combining under a data structure", true_no_defect) */
bool FlatCfgFactory::createLocalSupervisions(ara::core::Vector<supervision::Local>& f_local_r,
                                             ara::core::Vector<supervision::Alive>& f_alive_r,
                                             ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                             ara::core::Vector<supervision::Logical>& f_logical_r)
{
    bool isSuccess{true};
    static_cast<void>(f_logical_r);

    // If PhmLocalSupervision is not configured in configuration files, nullptr is returned by PhmLocalSupervision().
    // AR21-11: For each supervised entity instance, a local supervision is created. If PhmLocalSupervision() returns
    // nullptr, supervised entity interface and local supervision are not configured.  This is considered as an error.
    if (flatBuffer_p->PhmLocalSupervision() != nullptr)
    {
        auto numberOfLocalSup = flatBuffer_p->PhmLocalSupervision()->size();
        try
        {
            f_local_r.reserve(static_cast<size_t>(numberOfLocalSup));

            for (auto phmLocalSupervision_p : *flatBuffer_p->PhmLocalSupervision())
            {
                // Collect Local Supervision Config
                supervision::LocalSupervisionCfg localSupervisionCfg;
                localSupervisionCfg.cfgName_p = phmLocalSupervision_p->ruleContextKey()->c_str();
                localSupervisionCfg.checkpointEventBufferSize = bufferConfig.bufferSizeLocalSupervision;

                // Construct Local Supervision
                f_local_r.emplace_back(localSupervisionCfg);

                // Subscribe created Local Supervision to Alive Supervisions
                if (phmLocalSupervision_p->PhmRefAliveSupervision() != nullptr)
                {
                    for (auto* phmRefAlive_p : *phmLocalSupervision_p->PhmRefAliveSupervision())
                    {
                        uint32_t refAliveIndex{phmRefAlive_p->refAliveSupervisionIdx()};
                        supervision::Alive& alive_r{f_alive_r.at(static_cast<size_t>(refAliveIndex))};
                        alive_r.attachObserver(f_local_r.back());
                        f_local_r.back().registerCheckpointSupervision(alive_r);
                    }
                }
                // Subscribe created Local Supervision to Deadline Supervisions
                if (phmLocalSupervision_p->PhmRefDeadlineSupervision() != nullptr)
                {
                    for (auto* phmRefDeadline_p : *phmLocalSupervision_p->PhmRefDeadlineSupervision())
                    {
                        uint32_t refDeadlineIndex{phmRefDeadline_p->refDeadlineSupervisionIdx()};
                        supervision::Deadline& deadline_r{f_deadline_r.at(static_cast<size_t>(refDeadlineIndex))};
                        deadline_r.attachObserver(f_local_r.back());
                        f_local_r.back().registerCheckpointSupervision(deadline_r);
                    }
                }
                // Subscribe created Local Supervision to Logical Supervisions
                if (phmLocalSupervision_p->PhmRefLogicalSupervision() != nullptr)
                {
                    for (auto* phmRefLogical_p : *phmLocalSupervision_p->PhmRefLogicalSupervision())
                    {
                        uint32_t refLogicalIndex{phmRefLogical_p->refLogicalSupervisionIdx()};
                        supervision::Logical& logical_r{f_logical_r.at(static_cast<size_t>(refLogicalIndex))};
                        logical_r.attachObserver(f_local_r.back());
                        f_local_r.back().registerCheckpointSupervision(logical_r);
                    }
                }
                logger_r.LogDebug() << kLogPrefix
                                    << "Successfully created local supervision:" << f_local_r.back().getConfigName();
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isSuccess = false;
            logger_r.LogError() << kLogPrefix << "Could not create local supervision worker objects, due to exception:"
                                << f_exception_r.what();
        }
    }
    else
    {
        isSuccess = false;
    }

    if (isSuccess)
    {
        logger_r.LogInfo() << kLogPrefix
                           << "Number of constructed local supervisions:" << static_cast<uint64_t>(f_local_r.size());
    }
    else
    {
        f_local_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary local supervision worker objects";
    }

    return isSuccess;
}

bool FlatCfgFactory::createGlobalSupervisions(ara::core::Vector<supervision::Global>& f_global_r,
                                              ara::core::Vector<supervision::Local>& f_local_r,
                                              ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isGlobalSupCfgSuccess{true};

    // If PhmGlobalSupervision is not configured in configuration files, nullptr is returned by PhmGlobalSupervision().
    // It is valid to have empty (zero) PhmGlobalSupervision in the configuration.
    if (flatBuffer_p->PhmGlobalSupervision() != nullptr)
    {
        auto numberOfGlobalSup = flatBuffer_p->PhmGlobalSupervision()->size();
        try
        {
            f_global_r.reserve(static_cast<size_t>(numberOfGlobalSup));

            for (auto phmGlobalSupervision_p : *flatBuffer_p->PhmGlobalSupervision())
            {
                // Collect Global Supervision configuration
                const char* name_p = phmGlobalSupervision_p->ruleContextKey()->c_str();

                // Collect referenced FunctionGroupStates and expiredTolerances for Global Supervision
                ara::core::Vector<ara::core::String> refFunctionGroupStates;
                ara::core::Vector<timers::NanoSecondType> expiredSupervisionTolerances;
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmGlobalSupervision_p->refFunctionGroupStates()->size()));
                expiredSupervisionTolerances.reserve(
                    static_cast<size_t>(phmGlobalSupervision_p->refFunctionGroupStates()->size()));
                for (auto refFunctionGroupState_p : *phmGlobalSupervision_p->refFunctionGroupStates())
                {
                    refFunctionGroupStates.push_back(refFunctionGroupState_p->autosarPath()->c_str());
                    double tolerance{refFunctionGroupState_p->expiredSupervisionTolerance()};

                    timers::NanoSecondType toleranceNs;
                    if (std::isfinite(tolerance))
                    {
                        toleranceNs = timers::TimeConversion::convertMilliSecToNanoSec(tolerance);
                    }
                    else
                    {
                        toleranceNs = UINT64_MAX;
                    }
                    expiredSupervisionTolerances.push_back(toleranceNs);
                }

                ara::core::Vector<int16_t> refFunctGroupStateIds;
                refFunctGroupStateIds.resize(refFunctionGroupStates.size());
                refFunctGroupStateIds = processDataBase.GetFunctionGroupStateIdsByNames(refFunctionGroupStates);
                for (auto& refFGId : refFunctGroupStateIds)
                {
                    if (refFGId == -1)
                    {
                        isGlobalSupCfgSuccess = false;
                        break;
                    }
                }
                if (!isGlobalSupCfgSuccess)
                {
                    break;
                }

                // Construct Global Supervision
                supervision::GlobalSupervisionCfg globalSupervisionCfg(refFunctGroupStateIds,
                                                                       expiredSupervisionTolerances);
                globalSupervisionCfg.cfgName_p = name_p;
                globalSupervisionCfg.localEventBufferSize = bufferConfig.bufferSizeGlobalSupervision;
                f_global_r.emplace_back(globalSupervisionCfg);

                // Subscribe created Global Supervision to Local Supervisions
                for (auto localSupervision_p : *phmGlobalSupervision_p->localSupervision())
                {
                    uint32_t refLocalSupIndex{localSupervision_p->refLocalSupervisionIndex()};
                    f_local_r.at(static_cast<size_t>(refLocalSupIndex)).attachObserver(f_global_r.back());
                    f_global_r.back().registerLocalSupervision(f_local_r.at(static_cast<size_t>(refLocalSupIndex)));
                }

                // Subscribe created Global Supervision to ProcessState classes
                for (auto refProcess_p : *phmGlobalSupervision_p->refProcesses())
                {
                    f_processStates_r.at(static_cast<size_t>(refProcess_p->index())).attachObserver(f_global_r.back());
                }

                logger_r.LogDebug() << kLogPrefix
                                    << "Successfully created global supervision:" << f_global_r.back().getConfigName();
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isGlobalSupCfgSuccess = false;
            logger_r.LogError() << kLogPrefix << "Could not create all necessary global supervision due to exception:"
                                << f_exception_r.what();
        }
    }

    if (isGlobalSupCfgSuccess)
    {
        logger_r.LogInfo() << kLogPrefix
                           << "Number of constructed global supervisions:" << static_cast<uint64_t>(f_global_r.size());
    }
    else
    {
        f_global_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary global supervision worker objects";
    }

    return isGlobalSupCfgSuccess;
}

bool FlatCfgFactory::createRecoveryNotifications(ara::core::Vector<recovery::Notification>& f_notification_r,
                                                 ara::core::Vector<supervision::Global>& f_global_r)
{
    bool isRecoverySuccess{true};

    // If PhmRecoveryNotificationToPPortPrototypeMapping is not configured in configuration files, nullptr is returned
    // by PhmRecoveryNotificationToPPortPrototypeMapping(). It is valid to have empty (zero)
    // PhmRecoveryNotificationToPPortPrototypeMapping in the configuration.
    if (flatBuffer_p->PhmRecoveryNotificationToPPortPrototypeMapping() != nullptr)
    {
        auto numberOfNotification = flatBuffer_p->PhmRecoveryNotificationToPPortPrototypeMapping()->size();
        try
        {
            f_notification_r.reserve(static_cast<size_t>(numberOfNotification));

            for (auto phmRecoveryToPPortMapping_p : *flatBuffer_p->PhmRecoveryNotificationToPPortPrototypeMapping())
            {
                // Vector.at() is not available for flatbuffers::Vector.
                // A check if element 0 exists is not required as the new config file generation will assure that a
                // subelement is present via the MANDATORY attribute setting.
                auto recoveryNotification_p = (*phmRecoveryToPPortMapping_p->recoveryNotification())[0U];
                isRecoverySuccess = createNotification(f_notification_r, *recoveryNotification_p);

                if (isRecoverySuccess)
                {
                    uint32_t refGlobalSupIndex{recoveryNotification_p->refGlobalSupervisionIndex()};

                    f_global_r.at(static_cast<size_t>(refGlobalSupIndex))
                        .registerRecoveryNotification(f_notification_r.back());
                    logger_r.LogVerbose()
                        << kLogPrefix << "Successfully registered recovery notification ("
                        << f_notification_r.back().getConfigName() << ") at Global Supervision ("
                        << f_global_r.at(static_cast<size_t>(refGlobalSupIndex)).getConfigName() << ")";
                }
                else
                {
                    break;
                }
            }
        }
        catch (const std::exception& f_exception_r)
        {
            isRecoverySuccess = false;
            f_notification_r.clear();
            logger_r.LogError() << kLogPrefix
                                << "Could not create all necessary recovery notifications "
                                   "due to exception:"
                                << f_exception_r.what();
        }
    }

    if (isRecoverySuccess)
    {
        logger_r.LogInfo() << kLogPrefix << "Number of constructed recovery notifications:"
                           << static_cast<uint64_t>(f_notification_r.size());
    }

    return isRecoverySuccess;
}

bool FlatCfgFactory::attachCheckpointToInterface(ifappl::CheckpointObserver& f_checkpoint_r,
                                                 const ara::core::String& f_pathInterface_r,
                                                 ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r)
{
    bool isSuccess{false};
    for (auto& interface : f_interfaces_r)
    {
        if (interface.getInterfaceName() == f_pathInterface_r)
        {
            interface.attachCheckpoint(f_checkpoint_r);
            isSuccess = true;
            break;
        }
    }

    return isSuccess;
}

bool FlatCfgFactory::createNotification(ara::core::Vector<recovery::Notification>& f_notification_r,
                                        const PHMFlatBuffer::RecoveryNotification& f_recoveryNotificationData_r) const
{
    recovery::NotificationConfig notifConfig;
    ara::core::String pathInstanceSpecifier;
    bool isSuccess{false};

    // Special Case: This is a dummy recovery notification that will fire the watchdog when a global supervison
    // of Exm or SM process fails
    if (f_recoveryNotificationData_r.shouldFireWatchdog())
    {
        f_notification_r.emplace_back();
        logger_r.LogDebug() << kLogPrefix << "Successfully created dummy recovery notification to fire the watchdog";
        return true;
    }

    notifConfig.configName = f_recoveryNotificationData_r.shortName()->c_str();
    isSuccess = PhmEcuCfgTranslator::toComInstanceSpecifier(f_recoveryNotificationData_r.contextkeyIref()->c_str(),
                                                            pathInstanceSpecifier);

    if (isSuccess)
    {
        notifConfig.serviceInstanceSpecifierPath = pathInstanceSpecifier;
        notifConfig.functionGroupInstanceSpecifier =
            f_recoveryNotificationData_r.functionGroupMetaModelIdentifier()->c_str();
        double timeout;
        timeout = f_recoveryNotificationData_r.recoveryNotificationTimeout();
        notifConfig.timeout = timers::TimeConversion::convertMilliSecToNanoSec(timeout);
        f_notification_r.emplace_back(notifConfig);

        logger_r.LogDebug() << kLogPrefix
                            << "Successfully created recovery notification:" << f_notification_r.back().getConfigName();
    }
    else
    {
        logger_r.LogError() << kLogPrefix << "Service Instance Specifier Path is invalid.";
    }

    return isSuccess;
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
