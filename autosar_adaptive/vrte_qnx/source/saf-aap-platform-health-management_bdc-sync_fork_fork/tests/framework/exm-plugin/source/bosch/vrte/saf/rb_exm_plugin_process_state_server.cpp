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

#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"

#include <string>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

ProcessStateServer::ProcessStateServer() : stateClientErrorIpc(pipc::utils::StringView(StateServerErrorsShmemPath))
{
    if (!ipcServer.init(StateServerShmemPath))
    {
        throw std::runtime_error("Failed to create shared memory at " + std::string(StateServerShmemPath));
    }

    constexpr mode_t ownerReadWrite = 384U;
    if (stateClientErrorIpc.create(ownerReadWrite) != pipc::ReturnCode::kOk)
    {
        throw std::runtime_error("Could not create shared memory " + std::string(StateServerErrorsShmemPath));
    }
}

ProcessStateServer::~ProcessStateServer()
{
}

void ProcessStateServer::addPosixProcess(const PosixProcessShmem& process)
{
    if (!ipcServer.sendEmplace(process))
    {
        throw std::runtime_error("Failed to send update for process " + std::string{process.asrPath});
    }
}

void ProcessStateServer::setInitFailure(int f_errorCode)
{
    stateClientErrorIpc->errorCode = f_errorCode;
    stateClientErrorIpc->initFailure = true;
}

void ProcessStateServer::setGetNextChangedPosixProcessError(int f_errorCode)
{
    stateClientErrorIpc->errorCode = f_errorCode;
    stateClientErrorIpc->getNextChangedPosixProcessFailure = true;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch