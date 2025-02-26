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

#include "exm/psc/ProcessDataBaseClient.hpp"

#include <cstring>
#include <numeric>

#include "ara/core/map.h"
#include "bosch/vrte/saf/rb_exm_plugin_process_database_server.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc/shmem/MappedPtr.hpp"

namespace exm
{
namespace psc
{

using namespace bosch::vrte::saf;

constexpr std::size_t numberOfAsrPaths{500};
constexpr std::size_t lengthOfAsrPath{200};
char s_asrPathsDatabase[numberOfAsrPaths][lengthOfAsrPath];
int16_t s_asrIdCount{0};

int16_t getExmId(const char* f_asrPath)
{
    // Find if input asrPath is found in stored database
    auto isPathFound{false};
    int16_t pathId{-1};
    for (int16_t iterVar = 0; iterVar < s_asrIdCount; iterVar++)
    {
        if (strcmp(f_asrPath, s_asrPathsDatabase[iterVar]) == 0)
        {
            isPathFound = true;
            pathId = iterVar;
            break;
        }
    }

    // If input asrPath is not found, store it in database.
    if (!isPathFound)
    {
        if (s_asrIdCount == numberOfAsrPaths)
        {
            std::cout << "ERROR: ProcessDataBaseClient is unable to store " << f_asrPath
                      << " as the database storage is full. "
                      << "Current database capacity for asr paths: " << numberOfAsrPaths << std::endl;
            pathId = -1;
        }
        else if (strlen(f_asrPath) >= lengthOfAsrPath)
        {
            std::cout << "ERROR: ProcessDataBaseClient cannot store " << f_asrPath
                      << " as the current length of asr path is not supported. "
                      << "Maximum supported length of asr path: " << lengthOfAsrPath << std::endl;
            pathId = -1;
        }
        else
        {
            strcpy(s_asrPathsDatabase[s_asrIdCount], f_asrPath);
            pathId = s_asrIdCount;
            s_asrIdCount++;
        }
    }

    return pathId;
}

namespace
{
// Those members below are explicitly shared across instances
// to make the mapping information also accessible within the ProcessStateClient

using ProcessDatabaseErrorIpc = pipc::shmem::MappedPtr<phm::ProcessDatabaseFailuresShmem>;
ProcessDatabaseErrorIpc s_processDatabaseErrorIpc;
}  // namespace

ProcessDataBaseClient::ProcessDataBaseClient() noexcept
{
    for (auto iterVar = 0U; iterVar < numberOfAsrPaths; iterVar++)
    {
        s_asrPathsDatabase[iterVar][0] = '\0';
    }
}

ProcessDataBaseClient::~ProcessDataBaseClient() noexcept = default;

ara::core::Result<void> ProcessDataBaseClient::Init() noexcept
{
    s_processDatabaseErrorIpc.init(pipc::utils::StringView(phm::ProcessDatabaseServer::DatabaseServerShmemPath));
    if (pipc::ReturnCode::kOk != s_processDatabaseErrorIpc.open())
    {
        std::cerr << "Could not connect to " << phm::ProcessDatabaseServer::DatabaseServerShmemPath;
        return ara::core::Result<void>(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }

    // Failure injection: Return init failure
    if (s_processDatabaseErrorIpc->initFailure)
    {
        auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_processDatabaseErrorIpc->errorCode);
        return ara::core::Result<void>(errorCode);
    }

    return ara::core::Result<void>{};
}

ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    // Failure injection: Return lookup error (invalid fg id)
    if (s_processDatabaseErrorIpc->fgLookupInvalidIdFailure)
    {
        return ara::core::Result<ara::core::Vector<int16_t>>({-1});
    }
    // Failure injection: Return lookup error (unrecoverable state)
    else if (s_processDatabaseErrorIpc->fgLookupUnrecoverableFailure)
    {
        auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_processDatabaseErrorIpc->errorCode);
        return ara::core::Result<ara::core::Vector<int16_t>>(errorCode);
    }
    else
    {
        // none
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.

    ara::core::Vector<int16_t> mappedIds;
    mappedIds.reserve(f_listFgStateNames.size());

    std::transform(std::begin(f_listFgStateNames), std::end(f_listFgStateNames), std::back_inserter(mappedIds),
                   [](const auto& fgStateName) { return getExmId(fgStateName.c_str()); });

    return ara::core::Result<ara::core::Vector<int16_t>>(mappedIds);
}

ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetProcessIdsByNames(
    ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    // Failure injection: Return lookup error
    if (s_processDatabaseErrorIpc->processLookupInvalidIdFailure)
    {
        return ara::core::Result<ara::core::Vector<int16_t>>({-1});
    }
    // Failure injection: Return lookup error (unrecoverable state)
    else if (s_processDatabaseErrorIpc->processLookupUnrecoverableFailure)
    {
        auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_processDatabaseErrorIpc->errorCode);
        return ara::core::Result<ara::core::Vector<int16_t>>(errorCode);
    }
    else
    {
        // none
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.

    ara::core::Vector<int16_t> mappedIds;
    mappedIds.reserve(f_listProcessNames.size());

    std::transform(std::begin(f_listProcessNames), std::end(f_listProcessNames), std::back_inserter(mappedIds),
                   [](const auto& processName) { return getExmId(processName.c_str()); });

    return ara::core::Result<ara::core::Vector<int16_t>>(mappedIds);
}

ara::core::Result<int16_t> ProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    // Failure injection: Return lookup error
    if (s_processDatabaseErrorIpc->processLookupInvalidIdFailure)
    {
        return static_cast<ara::core::Result<int16_t>>(-1);
    }
    // Failure injection: Return lookup error (unrecoverable state)
    else if (s_processDatabaseErrorIpc->processLookupUnrecoverableFailure)
    {
        auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_processDatabaseErrorIpc->errorCode);
        return ara::core::Result<int16_t>(errorCode);
    }
    else
    {
        // none
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.

    return ara::core::Result<int16_t>(getExmId(f_processPath.c_str()));
}

}  // namespace psc
}  // namespace exm