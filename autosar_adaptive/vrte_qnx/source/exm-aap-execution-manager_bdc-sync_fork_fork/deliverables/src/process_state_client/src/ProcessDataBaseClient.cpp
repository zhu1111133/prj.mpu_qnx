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
/// @file      ProcessDataBaseClient.cpp
/// @brief     Implementation of ProcessDataBaseClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================
#include "exm/psc/ProcessDataBaseClient.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "ara/core/array.h"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/PmrTypes.hpp"
#include "exm/psc/MemoryPool.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace psc
{

ProcessDataBaseClient::ProcessDataBaseClient() noexcept
        : IProcessDataBaseClient{},
          m_ProcessToIdMappings{PscMemoryPool::get().get_memory_resource()},
          m_FunctionGroupStateToIdMappings{PscMemoryPool::get().get_memory_resource()},
          m_unrecoverableStateHolder{pipc_sa::utils::StringView(utils::UNRECOVERABLE_STATE_NAME)},
          m_processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)}
{
}

ProcessDataBaseClient::~ProcessDataBaseClient() noexcept {}

ara::core::Result<void> ProcessDataBaseClient::Init() noexcept
{
    // first open the unrecoverable state holder
    auto res = m_unrecoverableStateHolder.open();
    if (res != pipc_sa::ReturnCode::kOk)
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
    std::pair<utils::PmrMap<utils::PmrString, int16_t>::iterator, bool> ret;

    if (m_processDatabaseMap.open() == pipc_sa::ReturnCode::kOk)
    {
        m_FunctionGroupStateToIdMappings.clear();
        m_ProcessToIdMappings.clear();

        for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
        {
            ARPathStruct state;
            (void)m_processDatabaseMap->getState(i, &state);

            if (utils::PmrString(state.getArPath().data(), exm::psc::PscMemoryPool::get().get_memory_resource()).length() == 0U)
            {
                break;
            }

            ret = m_FunctionGroupStateToIdMappings.insert(std::make_pair<utils::PmrString, int16_t>(
                    utils::PmrString(state.getArPath().data(), PscMemoryPool::get().get_memory_resource()), state.getID()));

            if (ret.second == false)
            {
                return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
            }
        }
        for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
        {
            ARPathStruct proc;
            (void)m_processDatabaseMap->getProc(i, &proc);

            if (utils::PmrString(proc.getArPath().data(), PscMemoryPool::get().get_memory_resource()).length() == 0U)
            {
                break;
            }

            ret = m_ProcessToIdMappings.insert(std::make_pair<utils::PmrString, int16_t>(
                    utils::PmrString(proc.getArPath().data(), PscMemoryPool::get().get_memory_resource()), proc.getID()));

            if (ret.second == false)
            {
                return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
            }
        }
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
}

ara::core::Result<ara::core::Vector<int16_t>>
ProcessDataBaseClient::GetFunctionGroupStateIdsByNames(ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    if (m_unrecoverableStateHolder->InState())
    {
        // here if we are in an unrecoverable state we need to return directly the error
        return ara::core::Result<ara::core::Vector<int16_t>>::FromError(m_unrecoverableStateHolder->GetUnrecoverableState());
    }

    ara::core::Vector<int16_t> statesIds;
    for (auto state : f_listFgStateNames)
    {
        auto stateId = m_FunctionGroupStateToIdMappings.find(utils::PmrString(state.data(), PscMemoryPool::get().get_memory_resource()));
        if (stateId != m_FunctionGroupStateToIdMappings.end())
        {
            statesIds.push_back(stateId->second);
        }
        else
        {
            statesIds.push_back(-1);
        }
    }

    return ara::core::Result<ara::core::Vector<int16_t>>::FromValue(std::move(statesIds));
}

ara::core::Result<ara::core::Vector<int16_t>>
ProcessDataBaseClient::GetProcessIdsByNames(ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    if (m_unrecoverableStateHolder->InState())
    {
        // here if we are in an unrecoverable state we need to return directly the error
        return ara::core::Result<ara::core::Vector<int16_t>>::FromError(m_unrecoverableStateHolder->GetUnrecoverableState());
    }

    ara::core::Vector<int16_t> processesIds;
    for (auto process : f_listProcessNames)
    {
        auto processId = m_ProcessToIdMappings.find(utils::PmrString(process.data(), PscMemoryPool::get().get_memory_resource()));
        if (processId != m_ProcessToIdMappings.end())
        {
            processesIds.push_back(processId->second);
        }
        else
        {
            processesIds.push_back(-1);
        }
    }

    return ara::core::Result<ara::core::Vector<int16_t>>::FromValue(std::move(processesIds));
}

ara::core::Result<int16_t> ProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    if (m_unrecoverableStateHolder->InState())
    {
        // here if we are in an unrecoverable state we need to return directly the error
        return ara::core::Result<int16_t>::FromError(m_unrecoverableStateHolder->GetUnrecoverableState());
    }

    auto processId = m_ProcessToIdMappings.find(utils::PmrString(f_processPath.data(), PscMemoryPool::get().get_memory_resource()));
    int16_t ret = 0;
    if (processId != m_ProcessToIdMappings.end())
    {
        ret = processId->second;
    }
    else
    {
        ret = -1;
    }

    return ara::core::Result<int16_t>::FromValue(std::move(ret));
}
} // namespace psc
} // namespace exm
