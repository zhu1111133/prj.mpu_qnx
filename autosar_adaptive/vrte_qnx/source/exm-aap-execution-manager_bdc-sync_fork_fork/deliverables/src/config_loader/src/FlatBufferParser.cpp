//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      FlatBufferParser.cpp
/// @brief     Implementation for the Flatbuffer parser class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    David Bogdan
//====================================================================================
#include "cfgldr/FlatBufferParser.hpp"
#include "log/ILog.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/DaemonMemoryPool.hpp"

namespace exm
{
namespace cfgldr
{
using namespace EXMFlatBuffer;
using namespace ara::core;

FlatBufferParser::FlatBufferParser()
        : IFlatBufferParser(),
          rootNode{nullptr},
          flatCfg{},
          m_swClusters{utils::DaemonMemoryPool::get().get_memory_resource()},
          m_mapAccessMutex{},
          m_clusterMap{utils::DaemonMemoryPool::get().get_memory_resource()},
          m_processMap{utils::DaemonMemoryPool::get().get_memory_resource()},
          m_modeGroupMap{utils::DaemonMemoryPool::get().get_memory_resource()},
          configResult{ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr)}
{
    //
    // If the environment variable has not been provided, set it up.
    //
    if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT cannot cover false state as setenv is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design..>
        #    pragma CTC SKIP
        #endif
        const int ret{setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11", 1)};
        if (ret != 0)
        {
            // improve return value handling.
            log::Log(Severity::ERROR, "[Flatbuffer Parser] setenv() failed!");
        }
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on
    }

    flatCfg = std::make_unique<flatcfg::FlatCfg>(flatbuffers::vrte::EXM{});

    if (loadSWClusters() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Could not load SW Clusters !");
        // TODO we should ERROR if there is no config and stop.
    }

    if (loadConfiguration(0U) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Couldn't read configuration !");

        loadedCluster = 0U;
    }
}

FlatBufferParser::~FlatBufferParser()
{
    rootNode = nullptr;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatBufferParser::getProcessShortNames(IConfigLoaderDriver::ShortNames& container)
{
    if (isOperational() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getProcessShortNames - m_mapAccessMutex acquisition failed.", StdReturnType::FATAL_ERROR);
    for (unsigned index = 0U; index < m_swClusters.size(); index++)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Could not load SW Cluster %u", index));

        TRY_MSG(loadConfiguration(index), log_message.AsStr());

        // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
        // coverity[NULL_RETURNS:FALSE] nullptr is already checked.
        for (unsigned i = 0U; i < rootNode->Process()->size(); i++)
        {
            // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
            // coverity[NULL_RETURNS:FALSE] nullptr is already checked.
            const Process* node = rootNode->Process()->Get(i);

            if ((node != nullptr) && (node->shortName()->c_str() != nullptr))
            {
                IConfigLoaderDriver::ShortName name;
                TRY_MSG(name.TrySetNonEmptyStr(node->shortName()->c_str()), "Could not initialize short name.");
                TRY(container.try_push_back(name));
            }
        }
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatBufferParser::getModeGroupARPaths(IConfigLoaderDriver::FGsArPathList& container)
{
    if (isOperational() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getModeGroupARPaths - m_mapAccessMutex acquisition failed.", StdReturnType::FATAL_ERROR);
    for (unsigned index = 0U; index < m_swClusters.size(); index++)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Could not load SW Cluster %u", index));

        TRY_MSG(loadConfiguration(index), log_message.AsStr());

        // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
        // coverity[NULL_RETURNS:FALSE] nullptr is already checked.
        for (unsigned i = 0U; i < rootNode->ModeGroup()->size(); i++)
        {
            // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
            // coverity[NULL_RETURNS:FALSE] nullptr is already checked.
            const ModeGroup* node = rootNode->ModeGroup()->Get(i);

            if ((node != nullptr) && (node->ruleContextKey()->c_str() != nullptr))
            {
                IConfigLoaderDriver::AutosarArPath name;

                TRY_MSG(name.TrySetNonEmptyStr(node->ruleContextKey()->c_str()), "Could not initialize group path.");
                TRY(container.try_push_back(name));
            }
        }
    }

    return StdReturnType::OK;
}

const Machine* FlatBufferParser::getMachineNode()
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getMachineNode - m_mapAccessMutex acquisition failed.", nullptr);
    unsigned requiredCluster = m_clusterMap["Machine"];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (rootNode->Machine() != nullptr)
    {
        return rootNode->Machine()->Get(0U);
    }

    return nullptr;
}

const Process* FlatBufferParser::getProcessNode(const IConfigLoaderDriver::ShortName& processName)
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getProcessNode - m_mapAccessMutex acquisition failed.", nullptr);
    utils::PmrString pmrProcessName{processName.AsStr(), utils::DaemonMemoryPool::get().get_memory_resource()};

    unsigned requiredCluster = m_clusterMap[pmrProcessName];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (m_processMap.find(pmrProcessName) != m_processMap.end())
    {
        return m_processMap[pmrProcessName];
    }

    return nullptr;
}

const ModeGroup* FlatBufferParser::getModeGroupNode(const IConfigLoaderDriver::AutosarArPath& groupName)
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getModeGroupNode - m_mapAccessMutex acquisition failed.", nullptr);
    utils::PmrString pmrGroupName{groupName.AsStr(), utils::DaemonMemoryPool::get().get_memory_resource()};

    unsigned requiredCluster = m_clusterMap[pmrGroupName];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (m_modeGroupMap.find(pmrGroupName) != m_modeGroupMap.end())
    {
        return m_modeGroupMap[pmrGroupName];
    }

    return nullptr;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
const Process* FlatBufferParser::getEmProcessNode()
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    LOCK(m_mapAccessMutex, "FlatBufferParser::getEmProcessNode - m_mapAccessMutex acquisition failed.", nullptr);

    for (unsigned index = 0U; index < m_swClusters.size(); index++)
    {
        if (loadConfiguration(index) != StdReturnType::OK)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Error loading software cluster %u", index));

            log::Log(Severity::ERROR, log_message.AsStr());
            return nullptr;
        }

        if (rootNode->Process())
        {
            for (unsigned i = 0U; i < rootNode->Process()->size(); i++)
            {
                const Process* node = rootNode->Process()->Get(i);

                if (node != nullptr)
                {
                    auto attribute = node->functionClusterAffiliation();
                    if (attribute != nullptr)
                    {
                        if (strcmp(attribute->c_str(), "EXECUTION_MANAGEMENT") == 0)
                        {
                            return node;
                        }
                    }
                }
            }
        }
    }

    return nullptr;
}

StdReturnType FlatBufferParser::isOperational()
{
    if (rootNode == nullptr)
    {
        return StdReturnType::INVALID_STATE;
    }

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::reloadConfiguration()
{
    LOCK(m_mapAccessMutex, "FlatBufferParser::reloadConfiguration - m_mapAccessMutex acquisition failed.", StdReturnType::FATAL_ERROR);

    TRY(loadSWClusters());
    TRY(loadConfiguration(0U));

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::loadSWClusters()
{
    Result<Vector<String>> listSwClusters = flatCfg->getSwClusterList();

    if (!listSwClusters)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "[Flatbufer Parser] Getting the list of software clusters failed with error %s", listSwClusters.Error().Message().data()));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::FATAL_ERROR;
    }

    if (listSwClusters.Value().empty())
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] No software clusters found ! No configuration available !");
        return StdReturnType::FATAL_ERROR;
    }

    m_swClusters.clear();
    for (unsigned index = 0U; index < listSwClusters.Value().size(); index++)
    {
        m_swClusters.push_back(
                exm::utils::PmrString{(listSwClusters.Value().at(index)).c_str(), utils::DaemonMemoryPool::get().get_memory_resource()});
    }

    TRY_MSG(buildClusterMap(), "Couldn't map elements to their clusters !");

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::buildClusterMap()
{
    // Ensure there are no left-over residuals
    m_clusterMap.clear();

    for (unsigned index = 0U; index < m_swClusters.size(); index++)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Error loading software cluster %u", index));

        TRY_MSG(loadConfiguration(index), log_message.AsStr());

        if (rootNode->Machine() != nullptr)
        {
            m_clusterMap["Machine"] = index;
        }

        if (rootNode->Process())
        {

            for (unsigned processIndex = 0U; processIndex < rootNode->Process()->size(); processIndex++)
            {
                const Process* node = rootNode->Process()->Get(processIndex);

                if ((node != nullptr) && (node->shortName() != nullptr) && (node->shortName()->c_str() != nullptr))
                {
                    static_cast<void>(m_clusterMap.insert(std::make_pair(
                            utils::PmrString{node->shortName()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()}, index)));
                }
            }
        }
        if (rootNode->ModeGroup())
        {
            for (unsigned groupIndex = 0U; groupIndex < rootNode->ModeGroup()->size(); groupIndex++)
            {
                const ModeGroup* node = rootNode->ModeGroup()->Get(groupIndex);

                if ((node != nullptr) && (node->ruleContextKey() != nullptr) && (node->ruleContextKey()->c_str() != nullptr))
                {
                    static_cast<void>(m_clusterMap.insert(std::make_pair(
                            utils::PmrString{node->ruleContextKey()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()},
                            index)));
                }
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::buildProcessMap()
{
    m_processMap.clear();

    if (rootNode->Process())
    {
        for (unsigned index = 0U; index < rootNode->Process()->size(); index++)
        {
            const Process* node = rootNode->Process()->Get(index);

            if ((node != nullptr) && (node->shortName() != nullptr) && (node->shortName()->c_str() != nullptr))
            {
                // std::pair<utils::PmrString, const EXMFlatBuffer::Process*> pair =
                // std::make_pair(utils::PmrString{node->shortName()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()}, node);
                static_cast<void>(m_processMap.insert(std::make_pair(
                        utils::PmrString{node->shortName()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()}, node)));
            }
        }

        return StdReturnType::OK;
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }
}

StdReturnType FlatBufferParser::buildModeGroupMap()
{
    m_modeGroupMap.clear();

    if (rootNode->ModeGroup())
    {
        for (unsigned index = 0U; index < rootNode->ModeGroup()->size(); index++)
        {
            const ModeGroup* node = rootNode->ModeGroup()->Get(index);

            if ((node != nullptr) && (node->ruleContextKey() != nullptr) && (node->ruleContextKey()->c_str() != nullptr))
            {
                // std::pair<utils::PmrString, const EXMFlatBuffer::ModeGroup*> pair =
                // std::make_pair(utils::PmrString{node->ruleContextKey()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()},
                // node);
                static_cast<void>(m_modeGroupMap.insert(std::make_pair(
                        utils::PmrString{node->ruleContextKey()->c_str(), utils::DaemonMemoryPool::get().get_memory_resource()}, node)));
            }
        }

        return StdReturnType::OK;
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }
}

StdReturnType FlatBufferParser::loadConfiguration(unsigned index)
{
    if (index < m_swClusters.size())
    {
        configResult = flatCfg->load(m_swClusters[index].c_str());
    }

    if (!configResult)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "[Flatbuffer Parser] Getting configuration failed with error %s", configResult.Error().Message().data()));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::FATAL_ERROR;
    }

    rootNode = GetEXMEcuCfg(configResult.Value().get());

    if (rootNode == nullptr)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Empty configuration.");
        return StdReturnType::FATAL_ERROR;
    }

    TRY(buildModeGroupMap());
    TRY(buildProcessMap());

    loadedCluster = index;

    return StdReturnType::OK;
}

} // namespace cfgldr
} // namespace exm
