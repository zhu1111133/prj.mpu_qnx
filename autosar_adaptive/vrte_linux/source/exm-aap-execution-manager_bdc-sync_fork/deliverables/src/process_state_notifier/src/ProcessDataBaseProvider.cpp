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
/// @file      IProcessDataBaseProvider.hpp
/// @brief     EXM-PHM API interface IProcessDataBaseProvider
/// @copyright DENSO Corporation 2022
/// @author    Paul Puscas
//=============================================================================

#include "../inc/ProcessDataBaseProvider.hpp"
#include "ara/core/result.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "utils/Try.hpp"
#include <map>
#include <vector>

namespace exm
{
namespace pdbp
{
ProcessDataBaseProvider::ProcessDataBaseProvider() noexcept
    : IProcessDataBaseProvider {}, m_ProcessToIdMappings {}, m_FunctionGroupStateToIdMappings {} { }

ProcessDataBaseProvider::~ProcessDataBaseProvider() noexcept { }

ara::core::Result<void> ProcessDataBaseProvider::Init() noexcept
{
    m_ProcessDatabaseMap.create();
    if (m_ProcessDatabaseMap.get() != nullptr)
    {
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        log::Log(Severity::ERROR, "Init for ProcessDataBaseProvider failed");
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
}

ara::core::Result<void> ProcessDataBaseProvider::WriteProcessDataBase() noexcept
{
    std::map<ara::core::String, int16_t>::iterator it;
    exm::psc::ARPathStruct pathStruct;
    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> empty = {};
    unsigned long index = 0U;
    char* ret;
    for (it = m_ProcessToIdMappings.begin(); it != m_ProcessToIdMappings.end(); it++)
    {
        ret = std::copy(it->first.begin(), it->first.end(), pathArray.data());
        if (ret == nullptr)
        {
            return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
        }
        pathStruct.setArPath(pathArray);
        pathStruct.setID(it->second);
        procArray[index] = pathStruct;
        index++;
        pathArray = empty;
    }
    m_ProcessDatabaseMap->setProcArray(procArray);
    index = 0U;
    for (it = m_FunctionGroupStateToIdMappings.begin(); it != m_FunctionGroupStateToIdMappings.end(); it++)
    {
        ret = std::copy(it->first.begin(), it->first.end(), pathArray.data());
        if (ret == nullptr)
        {
            return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
        }
        pathStruct.setArPath(pathArray);
        pathStruct.setID(it->second);
        stateArray[index] = pathStruct;
        index++;
        pathArray = empty;
    }
    m_ProcessDatabaseMap->setStateArray(stateArray);

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> ProcessDataBaseProvider::CleanProcessDataBase() noexcept
{

    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray = {};
    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray = {};

    m_ProcessToIdMappings.clear();
    m_FunctionGroupStateToIdMappings.clear();

    m_ProcessDatabaseMap->setProcArray(procArray);
    m_ProcessDatabaseMap->setStateArray(stateArray);

    return ara::core::Result<void>::FromValue();
}

bool ProcessDataBaseProvider::AppendProcessWithId(const ara::core::String& f_processArPath, const exm::AppInstId f_processId) noexcept
{
    std::pair<std::map<ara::core::String, int16_t>::iterator, bool> ret;
    ret = m_ProcessToIdMappings.insert(std::pair<ara::core::String, int16_t>(f_processArPath.c_str(), static_cast<int16_t>(f_processId)));
    if (ret.second == false)
    {
        log::Log(Severity::ERROR, "AppendProcessWithId failed for process: %hd %s", static_cast<int32_t>(f_processId), f_processArPath.c_str());
        return false;
    }
    else
    {
        log::Log(Severity::DEBUG, "AppendProcessWithId: %hd %s", static_cast<int32_t>(f_processId), f_processArPath.c_str());
    }
    return true;
}

bool ProcessDataBaseProvider::AppendFuncGroupStateWithId(const ara::core::String& f_funcGroupStateArPath, const int16_t f_funcGroupStateId) noexcept
{
    std::pair<std::map<ara::core::String, int16_t>::iterator, bool> ret;
    ret = m_FunctionGroupStateToIdMappings.insert(std::pair<ara::core::String, int16_t>(f_funcGroupStateArPath.c_str(), f_funcGroupStateId));
    if (ret.second == false)
    {
        log::Log(Severity::ERROR, "AppendFuncGroupStateWithId failed for function group state: %hd %s", static_cast<int32_t>(f_funcGroupStateId), f_funcGroupStateArPath.c_str());
        return false;
    }
    else
    {
        log::Log(Severity::DEBUG, "AppendFuncGroupStateWithId: %hd %s", static_cast<int32_t>(f_funcGroupStateId), f_funcGroupStateArPath.c_str());
    }

    return true;
}

} // namespace pdbp
} // namespace exm
