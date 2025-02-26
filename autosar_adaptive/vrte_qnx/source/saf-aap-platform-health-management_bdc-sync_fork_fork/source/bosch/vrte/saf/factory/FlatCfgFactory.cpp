//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"

#include <cmath>
#include <cstring>

#include "bosch/vrte/saf/factory/IPhmFactory.hpp"
#include "bosch/vrte/saf/factory/StaticConfig.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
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
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] Empty namespace ensures uniqueness for cpp file scope
static constexpr char const* kLogPrefix{"Factory for FlatCfg AR21-11:"};
}  // namespace

/* RULECHECKER_comment(0, 7, check_incomplete_data_member_construction, "Members processDataBase is not \
required to be initialized using member initializer list.", true_no_defect) */
FlatCfgFactory::FlatCfgFactory(const factory::MachineConfigFactory::SupervisionBufferConfig& f_bufferConfig_r) :
    IPhmFactory(),
    bufferConfig_r(f_bufferConfig_r),
    flatBuffer_p(nullptr),
    loadBuffer_p(nullptr),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory))
{
    static_cast<void>(flatBuffer_p);
}

bool FlatCfgFactory::init(flatcfg::FlatCfg& f_flatCfgPhm_r, const ara::core::String& f_nameSwCluster_r)
{
    bool isSuccess{false};

    ara::core::Result<std::shared_ptr<void>> resultLoad{f_flatCfgPhm_r.load(f_nameSwCluster_r)};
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
        ara::core::Result<void> initResult{processDataBase.Init()};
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
            for (const auto process_p : *flatBuffer_p->Process())
            {
                // Construct Process States
                ifexm::ProcessCfg processCfg{};
                const auto* shortName = process_p->shortName();
                const char* shortNameStr = shortName->c_str();
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl Process.shortName MANDATORY
                // coverity[dereference] PHM.ecucfgdsl Process.shortName MANDATORY
                const std::size_t shortNameLen = shortName->size();
                processCfg.processShortName = ara::core::StringView(shortNameStr, shortNameLen);

                // Get configured function group states
                ara::core::Vector<ara::core::String> refFunctionGroupStatePaths{};
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl Process.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl Process.refFunctionGroupStates MANDATORY
                const auto* fgStates_p{process_p->refFunctionGroupStates()};
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl Process.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl Process.refFunctionGroupStates MANDATORY
                refFunctionGroupStatePaths.reserve(static_cast<size_t>(fgStates_p->size()));
                for (const auto& fgState_p : *fgStates_p)
                {
                    refFunctionGroupStatePaths.push_back(fgState_p->autosarPath()->c_str());
                }
                auto funcGroupIdResult_p{getFunctionGroupStateIds(refFunctionGroupStatePaths)};
                if (!funcGroupIdResult_p)
                {
                    isSuccess = false;
                    break;
                }
                processCfg.configuredFunctionGroupStates = std::move(*funcGroupIdResult_p);

                // Get configured ProcessExecutionErrors
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl Process.processExecutionErrors MANDATORY
                // coverity[dereference] PHM.ecucfgdsl Process.processExecutionErrors MANDATORY
                processCfg.processExecutionErrors.reserve(
                    static_cast<std::size_t>(process_p->processExecutionErrors()->size()));
                for (const auto execError_p : *(process_p->processExecutionErrors()))
                {
                    const auto err{execError_p->processExecutionError()};
                    processCfg.processExecutionErrors.push_back(
                        static_cast<ifexm::ProcessCfg::ProcessExecutionError>(err));
                }

                // Not an EXM Process
                if (process_p->processType() != PHMFlatBuffer::ProcessType::ProcessType_EXM_PROCESS)
                {
                    // coverity[cert_exp34_c_violation] PHM.ecucfgdsl Process.autosarPath MANDATORY
                    // coverity[dereference] PHM.ecucfgdsl Process.autosarPath MANDATORY
                    const ara::core::String processPath{process_p->autosarPath()->c_str()};
                    const auto processIdResult_p{getProcessId(processPath)};
                    if (!processIdResult_p)
                    {
                        isSuccess = false;
                        break;
                    }
                    processCfg.processId = *processIdResult_p;

                    f_processStates_r.emplace_back(processCfg);
                    isSuccess =
                        f_processStateReader_r.registerProcessState(f_processStates_r.back(), processCfg.processId);
                    if (!isSuccess)
                    {
                        break;
                    }
                }
                else
                {
                    // EXM processId
                    processCfg.processId = -2;

                    // Ensured in DSL that there will only be one entry of function group reference for the EXM process
                    std::int16_t machineFGStartupId{processCfg.configuredFunctionGroupStates.back()};

                    f_processStates_r.emplace_back(processCfg);
                    f_processStates_r.back().setFunctionGroupState(machineFGStartupId);

                    f_processStateReader_r.registerExmProcessState(f_processStates_r.back());
                }

                const ara::core::String processShortNameRead{f_processStates_r.back().getConfigName()};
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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed Process States:"
                            << static_cast<uint64_t>(f_processStates_r.size());
    }
    else
    {
        // Deregister all constructed process states
        for (auto& processState_r : f_processStates_r)
        {
            f_processStateReader_r.deregisterProcessState(processState_r.getProcessId());
        }
        f_processStates_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary Process States.";
    }

    return isSuccess;
}

bool FlatCfgFactory::createSupervisedEntityIfIpcs(ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r)
{
    bool isSuccess{true};
    if (flatBuffer_p->PhmSupervisedEntityInterface() != nullptr)
    {
        try
        {
            f_interfaceIpcs_r.reserve(static_cast<size_t>(flatBuffer_p->PhmSupervisedEntityInterface()->size()));

            for (auto phmSupervisedEntityInterface_p : *flatBuffer_p->PhmSupervisedEntityInterface())
            {
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmSupervisedEntityInterface.interfacePath MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmSupervisedEntityInterface.interfacePath MANDATORY
                const ara::core::String pathInterface{phmSupervisedEntityInterface_p->interfacePath()->c_str()};

                f_interfaceIpcs_r.emplace_back();

                // Daemon (Owner) should read from IPC
                // Application (Within same group) should write to IPC (but requires read permission as well)
                constexpr mode_t kOwnerReadGroupReadWrite{304U};  // 0460 in octal

                if (f_interfaceIpcs_r.back().init(pathInterface, kOwnerReadGroupReadWrite))
                {
                    logger_r.LogDebug() << kLogPrefix
                                        << "Successfully created supervised entity interface IPC with path:"
                                        << pathInterface;
                }
                else
                {
                    isSuccess = false;
                    logger_r.LogError() << kLogPrefix << "Could not create supervised entity interface IPC with path:"
                                        << pathInterface;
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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed supervised entity interface IPCs:"
                            << static_cast<uint64_t>(f_interfaceIpcs_r.size());
    }
    else
    {
        f_interfaceIpcs_r.clear();
        logger_r.LogError() << kLogPrefix << "Could not create all necessary supervised entity interface IPCs.";
    }

    return isSuccess;
}

bool FlatCfgFactory::createSupervisedEntityIf(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                              ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r,
                                              ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isSuccess{true};
    try
    {
        uint32_t index{0U};
        f_interfaces_r.reserve(f_interfaceIpcs_r.size());
        for (auto& interfaceIpc : f_interfaceIpcs_r)
        {
            f_interfaces_r.emplace_back(interfaceIpc, interfaceIpc.getPath().data());

            // Shared Memories (f_interfaceIpcs_r) has also been created from PhmSupervisedEntityInterface config
            // Accessing the same index (vector <-> config vector) is mapping the same configuration.
            // coverity[cert_exp34_c_violation] f_interfaceIpcs_r is created from PhmSupervisedEntityInterface
            // coverity[dereference] f_interfaceIpcs_r is created from PhmSupervisedEntityInterface same size assured
            auto refProcessIndex{flatBuffer_p->PhmSupervisedEntityInterface()->Get(index)->refProcessIndex()};

            f_processStates_r.at(static_cast<size_t>(refProcessIndex)).attachObserver(f_interfaces_r.back());

            logger_r.LogDebug() << kLogPrefix << "Successfully created SupervisedEntityInterface:"
                                << f_interfaces_r.back().getInterfaceName();
            // coverity[autosar_cpp14_a4_7_1_violation] Value limited by amount of interfaces, which is smaller.
            index++;
        }

        logger_r.LogDebug() << kLogPrefix << "Number of constructed supervised entity interfaces:"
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
                                                  ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
{
    bool isSuccess{true};

    if (flatBuffer_p->PhmSupervisionCheckpoint() != nullptr)
    {
        auto numberOfCheckpoints{flatBuffer_p->PhmSupervisionCheckpoint()->size()};
        try
        {
            f_checkpoints_r.reserve(static_cast<size_t>(numberOfCheckpoints));

            for (auto phmSupervisionCheckpoint_p : *flatBuffer_p->PhmSupervisionCheckpoint())
            {
                const char* const checkpointCfgName{phmSupervisionCheckpoint_p->shortName()->c_str()};
                const uint32_t checkpointId{phmSupervisionCheckpoint_p->checkpointId()};
                const uint32_t refInterfaceIndex{phmSupervisionCheckpoint_p->refInterfaceIndex()};
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl ensures valid link btw. PhmSupervisionCheckpoint and PhmSupervisedEntityInterface
                // coverity[dereference] PHM.ecucfgdsl ensures valid link btw. PhmSupervisionCheckpoint and PhmSupervisedEntityInterface
                const auto refProcessIndex{
                    flatBuffer_p->PhmSupervisedEntityInterface()->Get(refInterfaceIndex)->refProcessIndex()};
                const ifexm::ProcessState* process_p{&f_processStates_r.at(static_cast<size_t>(refProcessIndex))};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmSupervisionCheckpoint.shortName is MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmSupervisionCheckpoint.shortName is MANDATORY
                f_checkpoints_r.emplace_back(checkpointCfgName, checkpointId, process_p);
                f_interfaces_r.at(refInterfaceIndex).attachCheckpoint(f_checkpoints_r.back());

                logger_r.LogDebug() << kLogPrefix << "Successfully created supervision checkpoint:"
                                    << f_checkpoints_r.back().getConfigName();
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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed supervision checkpoints:"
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
        auto numberOfAliveSup{flatBuffer_p->PhmAliveSupervision()->size()};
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
                ara::core::Vector<ara::core::String> refFunctionGroupStates{};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmAliveSupervision.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmAliveSupervision.refFunctionGroupStates MANDATORY
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmAliveSupervision_p->refFunctionGroupStates()->size()));

                for (auto refFunctionGroupState_p : *phmAliveSupervision_p->refFunctionGroupStates())
                {
                    // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath
                    // coverity[dereference] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath MANDATORY
                    refFunctionGroupStates.push_back(refFunctionGroupState_p->autosarPath()->c_str());
                }

                const auto result{getFunctionGroupStateIds(refFunctionGroupStates)};
                if (!result)
                {
                    isSuccess = false;
                    break;
                }
                ara::core::Vector<int16_t> refFunctGroupStateIds{std::move(*result)};

                const auto processIndex{phmAliveSupervision_p->refProcessIndex()};
                ara::core::Vector<ifexm::ProcessState*> refProcesses{};

                refProcesses.push_back(&f_processStates_r.at(static_cast<size_t>(processIndex)));

                // Construct Alive Supervision
                supervision::AliveSupervisionCfg aliveSupCfg{
                    f_checkpoints_r.at(static_cast<size_t>(refCheckPointIndexTemp)), refFunctGroupStateIds,
                    refProcesses};

                aliveSupCfg.cfgName_p = nameCfgAlive_p;
                aliveSupCfg.aliveReferenceCycle = aliveReferenceCycleCfg;
                aliveSupCfg.minAliveIndications = minAliveIndicationsCfg;
                aliveSupCfg.maxAliveIndications = maxAliveIndicationsCfg;
                aliveSupCfg.isMinCheckDisabled = isMinCheckDisabledCfg;
                aliveSupCfg.isMaxCheckDisabled = isMaxCheckDisabledCfg;
                aliveSupCfg.failedCyclesTolerance = failedCyclesToleranceCfg;
                aliveSupCfg.checkpointBufferSize = bufferConfig_r.bufferSizeAliveSupervision;

                f_alive_r.emplace_back(aliveSupCfg);

                // Subscribe created Alive Supervision to ProcessState class
                f_processStates_r.at(static_cast<size_t>(processIndex)).attachObserver(f_alive_r.back());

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
        logger_r.LogDebug() << kLogPrefix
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

                ara::core::Vector<ara::core::String> states{};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmLogicalSupervision.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmLogicalSupervision.refFunctionGroupStates MANDATORY
                states.reserve(static_cast<size_t>(supervision_p->refFunctionGroupStates()->size()));
                for (auto* state_p : *supervision_p->refFunctionGroupStates())
                {
                    // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath MANDATORY
                    // coverity[dereference] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath MANDATORY
                    states.emplace_back(state_p->autosarPath()->c_str());
                }

                const auto result{getFunctionGroupStateIds(states)};
                if (!result)
                {
                    isSuccess = false;
                    break;
                }
                ara::core::Vector<int16_t> stateIds{std::move(*result)};

                // Collect referenced Processes

                ara::core::Vector<ifexm::ProcessState*> refProcesses{};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmLogicalSupervision.refProcesses MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmLogicalSupervision.refProcesses MANDATORY
                refProcesses.reserve(static_cast<size_t>(supervision_p->refProcesses()->size()));
                for (auto* refProcess_p : *supervision_p->refProcesses())
                {
                    refProcesses.push_back(&f_processStates_r.at(static_cast<size_t>(refProcess_p->index())));
                }

                supervision::LogicalSupervisionCfg cfg{stateIds, refProcesses};
                // NOTE: Tooling ensures that supervision_p->ruleContextKey() return a valid pointer -> no check
                //       necessary!
                cfg.cfgName_p = supervision_p->ruleContextKey()->c_str();
                cfg.checkpointBufferSize = bufferConfig_r.bufferSizeLogicalSupervision;
                // Construct Logical Supervision
                f_logical_r.emplace_back(cfg);

                // NOTE: As elements of "graphEntries" are pointing to elements of
                //       "graph", "graph" elements shall not be moved once they are created!
                ara::core::Vector<supervision::Logical::GraphElement> graph{};
                ara::core::Vector<supervision::Logical::GraphElement*> graphEntries{};

                // Create the nodes of the graph

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmLogicalSupervision.checkpoints MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmLogicalSupervision.checkpoints MANDATORY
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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed logical supervisions:"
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
        auto numberOfDeadlineSup{flatBuffer_p->PhmDeadlineSupervision()->size()};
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
                ara::core::Vector<ara::core::String> refFunctionGroupStates{};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmDeadlineSupervision.refFunctionGroupStates
                // coverity[dereference] PHM.ecucfgdsl PhmDeadlineSupervision.refFunctionGroupStates MANDATORY
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmDeadlineSupervision_p->refFunctionGroupStates()->size()));

                for (auto refFunctionGroupState_p : *phmDeadlineSupervision_p->refFunctionGroupStates())
                {
                    // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath MANDATORY
                    // coverity[dereference] PHM.ecucfgdsl PhmRefFunctionGroupStates.autosarPath MANDATORY
                    refFunctionGroupStates.push_back(refFunctionGroupState_p->autosarPath()->c_str());
                }

                const auto result{getFunctionGroupStateIds(refFunctionGroupStates)};
                if (!result)
                {
                    isDeadlineSupCfgSuccess = false;
                    break;
                }
                ara::core::Vector<int16_t> refFunctGroupStateIds{std::move(*result)};

                // Collect referenced Processes for Deadline Supervision
                ara::core::Vector<ifexm::ProcessState*> refProcesses{};

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmDeadlineSupervision.refProcesses MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmDeadlineSupervision.refProcesses MANDATORY
                refProcesses.reserve(static_cast<size_t>(phmDeadlineSupervision_p->refProcesses()->size()));

                for (auto refProcess_p : *phmDeadlineSupervision_p->refProcesses())
                {
                    refProcesses.push_back(&f_processStates_r.at(static_cast<size_t>(refProcess_p->index())));
                }

                // Construct Deadline Supervision
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmCheckpointTransition.refSourceCPIndex MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmCheckpointTransition.refSourceCPIndex MANDATORY
                uint32_t f_indexSourceCP_r{phmDeadlineSupervision_p->checkpointTransition()->refSourceCPIndex()};
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmCheckpointTransition.refTargetCPIndex MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmCheckpointTransition.refTargetCPIndex MANDATORY
                uint32_t f_indexTargetCP_r{phmDeadlineSupervision_p->checkpointTransition()->refTargetCPIndex()};

                supervision::DeadlineSupervisionCfg deadlineSupCfg{
                    f_checkpoints_r.at(static_cast<size_t>(f_indexSourceCP_r)),
                    f_checkpoints_r.at(static_cast<size_t>(f_indexTargetCP_r)), refFunctGroupStateIds, refProcesses};
                deadlineSupCfg.cfgName_p = nameCfgDeadline_p;
                deadlineSupCfg.minDeadline = minDeadlineTemp;
                deadlineSupCfg.maxDeadline = maxDeadlineTemp;
                deadlineSupCfg.isMinCheckDisabled = flagMinCheckDisabled;
                deadlineSupCfg.isMaxCheckDisabled = flagMaxCheckDisabled;
                deadlineSupCfg.checkpointBufferSize = bufferConfig_r.bufferSizeDeadlineSupervision;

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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed deadline supervisions:"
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
        auto numberOfLocalSup{flatBuffer_p->PhmLocalSupervision()->size()};
        try
        {
            f_local_r.reserve(static_cast<size_t>(numberOfLocalSup));

            for (auto phmLocalSupervision_p : *flatBuffer_p->PhmLocalSupervision())
            {
                // Collect Local Supervision Config
                supervision::LocalSupervisionCfg localSupervisionCfg{};
                localSupervisionCfg.cfgName_p = phmLocalSupervision_p->ruleContextKey()->c_str();
                localSupervisionCfg.checkpointEventBufferSize = bufferConfig_r.bufferSizeLocalSupervision;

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
        logger_r.LogDebug() << kLogPrefix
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
        auto numberOfGlobalSup{flatBuffer_p->PhmGlobalSupervision()->size()};
        try
        {
            f_global_r.reserve(static_cast<size_t>(numberOfGlobalSup));

            for (auto phmGlobalSupervision_p : *flatBuffer_p->PhmGlobalSupervision())
            {
                // Collect Global Supervision configuration
                const char* name_p{phmGlobalSupervision_p->ruleContextKey()->c_str()};

                // Collect referenced FunctionGroupStates and expiredTolerances for Global Supervision
                ara::core::Vector<ara::core::String> refFunctionGroupStates{};

                ara::core::Vector<timers::NanoSecondType> expiredSupervisionTolerances{};
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmGlobalSupervision.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmGlobalSupervision.refFunctionGroupStates MANDATORY
                refFunctionGroupStates.reserve(
                    static_cast<size_t>(phmGlobalSupervision_p->refFunctionGroupStates()->size()));

                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmGlobalSupervision.refFunctionGroupStates MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmGlobalSupervision.refFunctionGroupStates MANDATORY
                expiredSupervisionTolerances.reserve(
                    static_cast<size_t>(phmGlobalSupervision_p->refFunctionGroupStates()->size()));

                for (auto refFunctionGroupState_p : *phmGlobalSupervision_p->refFunctionGroupStates())
                {
                    // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmRefFunctionGroupStatesGlobal.autosarPath
                    // coverity[dereference] PHM.ecucfgdsl PhmRefFunctionGroupStatesGlobal.autosarPath MANDATORY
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

                const auto result{getFunctionGroupStateIds(refFunctionGroupStates)};
                if (!result)
                {
                    isGlobalSupCfgSuccess = false;
                    break;
                }
                ara::core::Vector<int16_t> refFunctGroupStateIds{std::move(*result)};

                // Construct Global Supervision
                supervision::GlobalSupervisionCfg globalSupervisionCfg{refFunctGroupStateIds,
                                                                       expiredSupervisionTolerances};
                globalSupervisionCfg.cfgName_p = name_p;
                globalSupervisionCfg.localEventBufferSize = bufferConfig_r.bufferSizeGlobalSupervision;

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
    else
    {
        isGlobalSupCfgSuccess = false;
    }

    if (isGlobalSupCfgSuccess)
    {
        logger_r.LogDebug() << kLogPrefix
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

    if (flatBuffer_p->PhmRecoveryNotification() != nullptr)
    {
        const auto numberOfNotification{flatBuffer_p->PhmRecoveryNotification()->size()};
        try
        {
            f_notification_r.reserve(static_cast<size_t>(numberOfNotification));
            for (auto recoveryNotification_p : *flatBuffer_p->PhmRecoveryNotification())
            {
                createNotification(f_notification_r, *recoveryNotification_p);
                uint32_t refGlobalSupIndex{recoveryNotification_p->refGlobalSupervisionIndex()};

                f_global_r.at(static_cast<size_t>(refGlobalSupIndex))
                    .registerRecoveryNotification(f_notification_r.back());
                logger_r.LogVerbose() << kLogPrefix << "Successfully registered recovery notification ("
                                      << f_notification_r.back().getConfigName() << ") at Global Supervision ("
                                      << f_global_r.at(static_cast<size_t>(refGlobalSupIndex)).getConfigName() << ")";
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
        logger_r.LogDebug() << kLogPrefix << "Number of constructed recovery notifications:"
                            << static_cast<uint64_t>(f_notification_r.size());
    }

    return isRecoverySuccess;
}

void FlatCfgFactory::createNotification(ara::core::Vector<recovery::Notification>& f_notification_r,
                                        const PHMFlatBuffer::RecoveryNotification& f_recoveryNotificationData_r) const
    noexcept(false)
{
    recovery::NotificationConfig notifConfig{};
    ara::core::String pathInstanceSpecifier{};

    // Special Case: This is a dummy recovery notification that will fire the watchdog when a global supervision
    // of Exm or SM process fails
    if (f_recoveryNotificationData_r.shouldFireWatchdog())
    {
        f_notification_r.emplace_back();
        logger_r.LogDebug() << kLogPrefix << "Successfully created dummy recovery notification to fire the watchdog";
        return;
    }

    notifConfig.configName = f_recoveryNotificationData_r.shortName()->c_str();
    notifConfig.serviceInstanceSpecifierPath = f_recoveryNotificationData_r.instanceSpecifier()->c_str();
    notifConfig.functionGroupMetaModelIdentifier =
        f_recoveryNotificationData_r.functionGroupMetaModelIdentifier()->c_str();
    double timeout;
    timeout = f_recoveryNotificationData_r.recoveryNotificationTimeout();
    notifConfig.timeout = timers::TimeConversion::convertMilliSecToNanoSec(timeout);

    f_notification_r.emplace_back(notifConfig);

    logger_r.LogDebug() << kLogPrefix
                        << "Successfully created recovery notification:" << f_notification_r.back().getConfigName();
}

ara::core::Optional<ara::core::Vector<int16_t>> FlatCfgFactory::getFunctionGroupStateIds(
    ara::core::Vector<ara::core::String>& f_fgStatePaths_r) noexcept(false)
{
    ara::core::Vector<int16_t> stateIds{};
    stateIds.resize(f_fgStatePaths_r.size(), -1);

    auto resultStateIds{processDataBase.GetFunctionGroupStateIdsByNames(f_fgStatePaths_r)};

    if (resultStateIds.HasValue())
    {
        stateIds = resultStateIds.Value();
        const bool hasValidIds{
            std::all_of(stateIds.begin(), stateIds.end(), [](const int16_t id) { return id != -1; })};
        if (hasValidIds && (stateIds.size() == f_fgStatePaths_r.size()))
        {
            return stateIds;
        }
        else
        {
            return ara::core::nullopt;
        }
    }
    else
    {
        logger_r.LogError() << kLogPrefix << "Retrieving Function Group State Ids from EXM failed with error:"
                            << resultStateIds.Error().Message();
        return ara::core::nullopt;
    }
}

ara::core::Optional<int16_t> FlatCfgFactory::getProcessId(const ara::core::String& f_processPath_r) noexcept(true)
{
    auto resultProcId{processDataBase.GetIdByProcess(f_processPath_r)};

    if (resultProcId.HasValue())
    {
        int16_t processId{resultProcId.Value()};
        if (processId != -1)
        {
            return processId;
        }
        else
        {
            return ara::core::nullopt;
        }
    }
    else
    {
        logger_r.LogError() << kLogPrefix
                            << "Retrieving Process Id from EXM failed with error:" << resultProcId.Error().Message();
        return ara::core::nullopt;
    }
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
