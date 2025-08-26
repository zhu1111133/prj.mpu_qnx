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
/// @file      IProcessDataBaseProvider.hpp
/// @brief     EXM-PHM API interface IProcessDataBaseProvider
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Paul Puscas
//====================================================================================

#include "ProcessDataBaseProvider.hpp"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "utils/Try.hpp"
#include "utils/PrimaryConfig.hpp"
#include <map>
#include <vector>
#include "log/ILog.hpp"

namespace exm
{
namespace pdbp
{
ProcessDataBaseProvider::ProcessDataBaseProvider() noexcept
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        : IProcessDataBaseProvider{},
          m_ProcessToIdMappings{utils::DaemonMemoryPool::get().get_memory_resource()},
          m_FunctionGroupStateToIdMappings{utils::DaemonMemoryPool::get().get_memory_resource()},
          m_ProcessDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)}
{
}

ara::core::Result<void> ProcessDataBaseProvider::Init() noexcept
{
    auto res = m_ProcessDatabaseMap.create(0240U);
    if (res == pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::CT_DEBUG, "ProcessDataBaseProvider::Init successfully executed");
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Init for ProcessDataBaseProvider failed with pipc error: %s", pipc_sa::ToString(res)));
        log::Log(Severity::ERROR, log_message.AsStr());
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
}

ara::core::Result<void> ProcessDataBaseProvider::WriteProcessDataBase() noexcept
{
    utils::PmrMap<utils::PmrString, int16_t>::iterator it;
    exm::psc::ARPathStruct pathStruct;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> empty = {};
    uint32_t index = 0U;
    for (it = m_ProcessToIdMappings.begin(); it != m_ProcessToIdMappings.end(); it++)
    {
        (void)std::copy(it->first.begin(), it->first.end(), pathArray.data());
        pathStruct.setArPath(pathArray);
        pathStruct.setID(it->second);
        if (m_ProcessDatabaseMap->setProc(index, pathStruct) == false)
        {
            return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kGeneralError);
        }
        index++;
        pathArray = empty;
    }

    index = 0U;
    for (it = m_FunctionGroupStateToIdMappings.begin(); it != m_FunctionGroupStateToIdMappings.end(); it++)
    {
        (void)std::copy(it->first.begin(), it->first.end(), pathArray.data());
        pathStruct.setArPath(pathArray);
        pathStruct.setID(it->second);
        if (m_ProcessDatabaseMap->setState(index, pathStruct) == false)
        {
            return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kGeneralError);
        }
        index++;
        pathArray = empty;
    }

    log::Log(Severity::CT_DEBUG, "ProcessDataBaseProvider::WriteProcessDataBase successfully executed");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> ProcessDataBaseProvider::CleanProcessDataBase() noexcept
{

    exm::psc::ARPathStruct initData = {};

    m_ProcessToIdMappings.clear();
    m_FunctionGroupStateToIdMappings.clear();

    for (uint32_t index = 0U; index < exm::psc::PROCESS_MAX; index++)
    {
        (void)m_ProcessDatabaseMap->setProc(index, initData);
    }
    for (uint32_t index = 0U; index < exm::psc::FUNCTION_GROUP_STATE_MAX; index++)
    {
        (void)m_ProcessDatabaseMap->setState(index, initData);
    }

    log::Log(Severity::CT_DEBUG, "ProcessDataBaseProvider::CleanProcessDataBase successfully executed");
    return ara::core::Result<void>::FromValue();
}

bool ProcessDataBaseProvider::AppendProcessWithId(const utils::PmrString& f_processArPath, const exm::AppInstId f_processId) noexcept
{
    std::pair<utils::PmrMap<utils::PmrString, int16_t>::iterator, bool> ret;
    ret = m_ProcessToIdMappings.insert(std::pair<utils::PmrString, int16_t>(
            utils::PmrString{f_processArPath.c_str(), exm::utils::DaemonMemoryPool::get().get_memory_resource()},
            static_cast<int16_t>(f_processId)));
    if (ret.second == false)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "AppendProcessWithId failed for process:  %s %d", f_processArPath.c_str(), static_cast<int32_t>(f_processId)));
        ;
        log::Log(Severity::ERROR, log_message.AsStr());
        return false;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "AppendProcessWithId: %s %d", f_processArPath.c_str(), static_cast<int32_t>(f_processId)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }
    return true;
}

bool ProcessDataBaseProvider::AppendFuncGroupStateWithId(
        const utils::PmrString& f_funcGroupStateArPath, const int16_t f_funcGroupStateId) noexcept
{
    std::pair<utils::PmrMap<utils::PmrString, int16_t>::iterator, bool> ret;

    ret = m_FunctionGroupStateToIdMappings.insert(std::pair<utils::PmrString, int16_t>(
            utils::PmrString{f_funcGroupStateArPath.c_str(), exm::utils::DaemonMemoryPool::get().get_memory_resource()},
            f_funcGroupStateId));
    if (ret.second == false)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "AppendFuncGroupStateWithId failed for function group state: %s  %d",
                f_funcGroupStateArPath.c_str(),
                static_cast<int32_t>(f_funcGroupStateId)));

        log::Log(Severity::ERROR, log_message.AsStr());
        return false;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "AppendFuncGroupStateWithId: %s %d", f_funcGroupStateArPath.c_str(), static_cast<int32_t>(f_funcGroupStateId)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }

    return true;
}

} // namespace pdbp
} // namespace exm
