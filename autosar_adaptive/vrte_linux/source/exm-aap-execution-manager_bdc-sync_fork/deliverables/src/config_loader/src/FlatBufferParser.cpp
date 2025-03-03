//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FlatBufferParser.cpp
/// @brief     Implementation for the Flatbuffer parser class
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================
#include "cfgldr/FlatBufferParser.hpp"

namespace exm
{
namespace cfgldr
{
using namespace EXMFlatBuffer;
using namespace ara::core;

FlatBufferParser::FlatBufferParser()
{
    //
    // If the environment variable has not been provided, set it up.
    //
    if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
        // improve return value handling.
        static_cast<void>(setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11", 1));
    }

    flatCfg = std::make_unique<flatcfg::FlatCfg>(flatbuffers::vrte::EXM {});

    if (loadSWClusters() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Could not load SW Clusters !");
        // TODO we should ERROR if there is no config and stop.
    }

    if (loadConfiguration(0) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Couldn't read configuration !");

        loadedCluster = 0;
    }
}

FlatBufferParser::~FlatBufferParser() { }

StdReturnType FlatBufferParser::getProcessShortNames(IConfigLoaderDriver::ShortNames& container)
{
    if (isOperational() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    for (unsigned index = 0; index < swClusters.size(); index++)
    {
        TRY_MSG(loadConfiguration(index), "Could not load SW Cluster %d", index);

        for (unsigned i = 0; i < rootNode->Process()->size(); i++)
        {
            const Process* node = rootNode->Process()->Get(i);

            if (node != nullptr)
            {
                IConfigLoaderDriver::ShortName name;
                IConfigLoaderDriver::ShortName arPath;
                TRY_MSG(name.TrySetNonEmptyStr(node->shortName()->c_str()), "Could not initialize short name.");
                TRY(container.try_push_back(name));
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::getModeGroupShortNames(IConfigLoaderDriver::ShortNames& container)
{
    if (isOperational() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    for (unsigned index = 0; index < swClusters.size(); index++)
    {
        TRY_MSG(loadConfiguration(index), "Could not load SW Clusters %d", index);

        for (unsigned i = 0; i < rootNode->ModeGroup()->size(); i++)
        {
            const ModeGroup* node = rootNode->ModeGroup()->Get(i);

            if (node != nullptr)
            {
                IConfigLoaderDriver::ShortName name;

                TRY_MSG(name.TrySetNonEmptyStr(node->shortName()->c_str()), "Could not initialize short name.");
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

    unsigned requiredCluster = clusterMap["Machine"];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (rootNode->Machine() != nullptr)
    {
        return rootNode->Machine()->Get(0);
    }

    return nullptr;
}

const Process* FlatBufferParser::getProcessNode(const IConfigLoaderDriver::ShortName& processName)
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    unsigned requiredCluster = clusterMap[std::string(processName.AsStr())];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (processMap.find(std::string(processName.AsStr())) != processMap.end())
    {
        return processMap[std::string(processName.AsStr())];
    }

    return nullptr;
}

const ModeGroup* FlatBufferParser::getModeGroupNode(const IConfigLoaderDriver::ShortName& groupName)
{
    if (isOperational() != StdReturnType::OK)
    {
        return nullptr;
    }

    unsigned requiredCluster = clusterMap[std::string(groupName.AsStr())];

    if (requiredCluster != loadedCluster)
    {
        if (loadConfiguration(requiredCluster) != StdReturnType::OK)
        {
            return nullptr;
        }
    }

    if (modeGroupMap.find(std::string(groupName.AsStr())) != modeGroupMap.end())
    {
        return modeGroupMap[std::string(groupName.AsStr())];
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
    TRY(loadSWClusters());
    TRY(loadConfiguration(0));

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::loadSWClusters()
{
    Result<Vector<String>> listSwClusters = flatCfg->getSwClusterList();

    if (!listSwClusters)
    {
        log::Log(Severity::ERROR, "[Flatbufer Parser] Getting the list of software clusters failed with error %s", listSwClusters.Error().Message());
        return StdReturnType::FATAL_ERROR;
    }

    if (listSwClusters.Value().empty())
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] No software clusters found ! No configuration available !");
        return StdReturnType::FATAL_ERROR;
    }

    swClusters = listSwClusters.Value();

    TRY_MSG(buildClusterMap(), "Couldn't map elements to their clusters !");

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::buildClusterMap()
{
    // Ensure there are no left-over residuals
    clusterMap.clear();

    for (unsigned index = 0; index < swClusters.size(); index++)
    {
        TRY_MSG(loadConfiguration(index), "Error loading software cluster %d", index);

        if (rootNode->Machine() != nullptr)
        {
            clusterMap["Machine"] = index;
        }

        if (rootNode->Process())
        {

            for (unsigned processIndex = 0; processIndex < rootNode->Process()->size(); processIndex++)
            {
                const Process* node = rootNode->Process()->Get(processIndex);

                if (node != nullptr)
                {
                    clusterMap[std::string(node->shortName()->c_str())] = index;
                }
            }
        }
        if (rootNode->ModeGroup())
        {
            for (unsigned groupIndex = 0; groupIndex < rootNode->ModeGroup()->size(); groupIndex++)
            {
                const ModeGroup* node = rootNode->ModeGroup()->Get(groupIndex);

                if (node != nullptr)
                {
                    clusterMap[std::string(node->shortName()->c_str())] = index;
                }
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatBufferParser::buildProcessMap()
{
    processMap.clear();

    if (rootNode->Process())
    {
        for (unsigned index = 0; index < rootNode->Process()->size(); index++)
        {
            const Process* node = rootNode->Process()->Get(index);

            if (node != nullptr)
            {
                processMap[std::string(node->shortName()->c_str())] = node;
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
    modeGroupMap.clear();

    if (rootNode->ModeGroup())
    {
        for (unsigned index = 0; index < rootNode->ModeGroup()->size(); index++)
        {
            const ModeGroup* node = rootNode->ModeGroup()->Get(index);

            if (node != nullptr)
            {
                modeGroupMap[std::string(node->shortName()->c_str())] = node;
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

    static Result<std::shared_ptr<void>> configResult = Result<std::shared_ptr<void>>::FromValue(nullptr);
    configResult = flatCfg->load(swClusters[index]);

    if (!configResult)
    {
        log::Log(Severity::ERROR, "[Flatbuffer Parser] Getting configuration failed with error %s", configResult.Error().Message());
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

}
}
