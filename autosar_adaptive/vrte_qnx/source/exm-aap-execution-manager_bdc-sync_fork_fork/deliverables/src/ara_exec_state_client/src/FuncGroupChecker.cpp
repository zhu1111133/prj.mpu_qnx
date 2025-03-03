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
/// @file      FuncGroupChecker.cpp
/// @brief     FuncGroupChecker implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================
#include "utils/PrimaryConfig.hpp"
#include "ara_exec_state_client/FuncGroupChecker.hpp"
#include "ara/core/array.h"
#include "UnrecoverableStateAccessor.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace exm
{
namespace state_client
{
FuncGroupChecker::FuncGroupChecker()
        : m_FunctionGroupsPaths{ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()}, m_processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)}
{
}

StdReturnType FuncGroupChecker::Init()
{
    if (m_processDatabaseMap.open() == pipc_sa::ReturnCode::kOk)
    {
        m_FunctionGroupsPaths.clear();

        for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
        {
            exm::psc::ARPathStruct state;
            (void)m_processDatabaseMap->getState(i, &state);

            ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> emptyArPath{""};
            if (state.getArPath() == emptyArPath)
            {
                break;
            }
            m_FunctionGroupsPaths.push_back(
                    utils::PmrString(state.getArPath().data(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()));
        }
        return exm::StdReturnType::OK;
    }
    else
    {
        return exm::StdReturnType::GENERAL_ERROR;
    }
}

StdReturnType FuncGroupChecker::TryValidateFgName(ara::core::StringView functionGroupName)
{
    if (m_FunctionGroupsPaths.empty())
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (functionGroupName.empty() || (functionGroupName.find("/") == std::string::npos))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    utils::PmrVector<utils::PmrString>::iterator it;
    for (it = m_FunctionGroupsPaths.begin(); it != m_FunctionGroupsPaths.end(); it++)
    {
        size_t find;
        utils::PmrString functionGropARPath{"", ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
        utils::PmrString functionGroup{(*it).c_str(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
        find = functionGroup.find_last_of("/");
        functionGropARPath = functionGroup.erase(find);
        if (functionGropARPath == functionGroupName)
        {
            return StdReturnType::OK;
        }
    }
    return StdReturnType::INVALID_STATE;
}

StdReturnType FuncGroupChecker::TryValidateFGStateForGrp(ara::core::StringView functionGroupStateName, ara::core::StringView functionGroupName)
{
    if (m_FunctionGroupsPaths.empty())
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (functionGroupStateName.empty() || (functionGroupStateName.find("/") == std::string::npos))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (TryValidateFgName(functionGroupName) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    utils::PmrVector<utils::PmrString>::iterator it;
    for (it = m_FunctionGroupsPaths.begin(); it != m_FunctionGroupsPaths.end(); it++)
    {
        utils::PmrString s{functionGroupStateName, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
        utils::PmrString functionGroupState{(*it).c_str(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};

        if (functionGroupState == s)
        {
            return StdReturnType::OK;
        }
    }
    return StdReturnType::INVALID_STATE;
}
} // namespace state_client
} // namespace exm
