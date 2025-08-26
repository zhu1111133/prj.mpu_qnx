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
/// @file      ProcessDataBaseClient.cpp
/// @brief     Implementation of ProcessDataBaseClient
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================
#include "exm/psc/ProcessDataBaseClient.hpp"

#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "exm/psc/common.hpp"

#include "ara/core/array.h"
#include "exm/pipc/shmem/MappedPtr.hpp"
namespace exm
{
namespace psc
{

ProcessDataBaseClient::ProcessDataBaseClient() noexcept
    : IProcessDataBaseClient {}, m_ProcessToIdMappings {}, m_FunctionGroupStateToIdMappings {} { }

ProcessDataBaseClient::~ProcessDataBaseClient() noexcept { }

ara::core::Result<void> ProcessDataBaseClient::Init() noexcept
{
    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray;
    exmpipc::shmem::MappedPtr<ProcessDatabase> processDatabaseMap { "ProcessDatabase" };
    processDatabaseMap.open();

    std::pair<std::map<ara::core::String, int16_t>::iterator, bool> ret;

    if (processDatabaseMap.get() != nullptr)
    {
        procArray = processDatabaseMap->getProcArray();
        stateArray = processDatabaseMap->getStateArray();
        unsigned long i = 0U;
        m_FunctionGroupStateToIdMappings.clear();
        m_ProcessToIdMappings.clear();

        while (ara::core::String(stateArray[i].getArPath().data()).length() != 0U)
        {
            ret = m_FunctionGroupStateToIdMappings.insert({ ara::core::String(stateArray[i].getArPath().data()), stateArray[i].getID() });
            if (ret.second == false)
            {
                return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
            }
            i++;
        }
        i = 0U;
        while (ara::core::String(procArray[i].getArPath().data()).length() != 0U)
        {
            ret = m_ProcessToIdMappings.insert({ ara::core::String(procArray[i].getArPath().data()), procArray[i].getID() });
            if (ret.second == false)
            {
                return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
            }
            i++;
        }
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
}

ara::core::Vector<int16_t> ProcessDataBaseClient::GetFunctionGroupStateIdsByNames(ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    ara::core::Vector<int16_t> statesIds;
    for (auto state : f_listFgStateNames)
    {
        auto stateId = m_FunctionGroupStateToIdMappings.find(state);
        if (stateId != m_FunctionGroupStateToIdMappings.end())
        {
            statesIds.push_back(stateId->second);
        }
        else
        {
            statesIds.push_back(-1);
        }
    }
    return statesIds;
}

ara::core::Vector<int16_t> ProcessDataBaseClient::GetProcessIdsByNames(ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    ara::core::Vector<int16_t> processesIds;
    for (auto process : f_listProcessNames)
    {
        auto processId = m_ProcessToIdMappings.find(process);
        if (processId != m_ProcessToIdMappings.end())
        {
            processesIds.push_back(processId->second);
        }
        else
        {
            processesIds.push_back(-1);
        }
    }
    return processesIds;
}

int16_t ProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    auto processId = m_ProcessToIdMappings.find(f_processPath);
    int16_t ret = 0;
    if (processId != m_ProcessToIdMappings.end())
    {
        ret = processId->second;
    }
    else
    {
        ret = -1;
    }
    return ret;
}
} // namespace psc
} // namespace exm