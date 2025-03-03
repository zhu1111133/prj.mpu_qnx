//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/rb_exm_plugin_process_database_server.hpp"

#include <string>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

ProcessDatabaseServer::ProcessDatabaseServer() :
    databaseClientErrorIpc(pipc::utils::StringView(DatabaseServerShmemPath))
{
    constexpr mode_t ownerReadWrite = 384U;
    if (databaseClientErrorIpc.create(ownerReadWrite) != pipc::ReturnCode::kOk)
    {
        throw std::runtime_error("Could not create shared memory " + std::string(DatabaseServerShmemPath));
    }
}

ProcessDatabaseServer::~ProcessDatabaseServer()
{
}

void ProcessDatabaseServer::setInitFailure(int errorCode)
{
    databaseClientErrorIpc->initFailure = true;
    databaseClientErrorIpc->errorCode = errorCode;
}

void ProcessDatabaseServer::setGetFunctionGroupStateIdsByNamesInvalidId()
{
    databaseClientErrorIpc->fgLookupInvalidIdFailure = true;
}

void ProcessDatabaseServer::setGetFunctionGroupStateIdsByNamesError(int f_errorCode)
{
    databaseClientErrorIpc->errorCode = f_errorCode;
    databaseClientErrorIpc->fgLookupUnrecoverableFailure = true;
}

void ProcessDatabaseServer::setGetIdByProcessInvalidId()
{
    databaseClientErrorIpc->processLookupInvalidIdFailure = true;
}

void ProcessDatabaseServer::setGetIdByProcessError(int f_errorCode)
{
    databaseClientErrorIpc->errorCode = f_errorCode;
    databaseClientErrorIpc->processLookupUnrecoverableFailure = true;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch