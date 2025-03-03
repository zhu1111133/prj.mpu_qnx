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

#include "exm/psc/ProcessStateClient.hpp"

#include <chrono>
#include <memory>

#include "bosch/vrte/saf/ipc/IpcClient.hpp"
#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"
#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc/shmem/MappedPtr.hpp"

namespace exm
{
namespace psc
{
using namespace bosch::vrte::saf;

extern int16_t getExmId(const char* asrPath);

namespace
{
/// @brief convert NanoSecondType to timespec
/// @param f_time  time in nanoseconds
/// @return        time in timespec
timespec convertToTimeSpec(const timers::NanoSecondType f_time) noexcept(true)
{
    timespec result;
    result.tv_sec = f_time / timers::TimeConversion::k_nanoSecInSec;
    result.tv_nsec = f_time % timers::TimeConversion::k_nanoSecInSec;

    return result;
}

using ProcessIpcClient = ipc::IpcClient<phm::PosixProcessShmem, phm::ProcessStateServer::kProcessBufferSize>;
std::unique_ptr<ProcessIpcClient> ipcClient;

using ProcessStateClientErrorIpc = pipc::shmem::MappedPtr<phm::ProcessStateClientFailuresShmem>;
ProcessStateClientErrorIpc s_stateClientErrorIpc;

// Note that the implementation of ProcessDataBaseClient has a static map
// which allows us to access consistent mapping information across instances of ProcessDataBaseClient
ProcessDataBaseClient databaseClient;
}  // namespace

ProcessStateClient::ProcessStateClient() noexcept
{
}

ProcessStateClient::~ProcessStateClient() noexcept = default;

ara::core::Result<void> ProcessStateClient::Init() noexcept
{
    ipcClient = std::make_unique<ProcessIpcClient>();
    if (!ipcClient->init(phm::ProcessStateServer::StateServerShmemPath))
    {
        std::cerr << "Could not connect to " << phm::ProcessStateServer::StateServerShmemPath;
        return ara::core::Result<void>(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }

    s_stateClientErrorIpc.init(pipc::utils::StringView(phm::ProcessStateServer::StateServerErrorsShmemPath));
    if (pipc::ReturnCode::kOk != s_stateClientErrorIpc.open())
    {
        std::cerr << "Could not connect to " << phm::ProcessStateServer::StateServerErrorsShmemPath;
        return ara::core::Result<void>(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }

    // Failure injection: Return init failure
    if (s_stateClientErrorIpc->initFailure)
    {
        const auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_stateClientErrorIpc->errorCode.load());
        return ara::core::Result<void>(errorCode);
    }

    return ara::core::Result<void>{};
}

ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> ProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    // Failure injection: Return error code
    if (s_stateClientErrorIpc->getNextChangedPosixProcessFailure)
    {
        const auto errorCode = static_cast<exm::psc::ProcessStateClientErrc>(s_stateClientErrorIpc->errorCode.load());
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(errorCode);
    }

    phm::PosixProcessShmem* process{nullptr};
    const auto result = ipcClient->peek(process);
    if (result == ProcessIpcClient::EIpcPeekResult::kOk)
    {
        exm::psc::PosixProcess resolvedProcess{};

        resolvedProcess.id = getExmId(process->asrPath);
        if (resolvedProcess.id == -1)
        {
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
                exm::psc::ProcessStateClientErrc::kGeneralError);
        }

        resolvedProcess.funcGroupStateId = getExmId(process->asrFGState);
        if (resolvedProcess.funcGroupStateId == -1)
        {
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
                exm::psc::ProcessStateClientErrc::kGeneralError);
        }

        resolvedProcess.systemClockTimestamp = convertToTimeSpec(process->timestamp);
        resolvedProcess.processStateId = process->processStateId;

        std::cout << "ProcessStateClient readProcess, id: " << static_cast<int>(resolvedProcess.id) << " pstateid "
                  << static_cast<int>(resolvedProcess.processStateId)
                  << " fgStateId: " << static_cast<int>(resolvedProcess.funcGroupStateId) << " timestamp "
                  << process->timestamp << std::endl;

        if (!ipcClient->pop())
        {
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
                exm::psc::ProcessStateClientErrc::kGeneralError);
        }
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(resolvedProcess);
    }

    if (result == ProcessIpcClient::EIpcPeekResult::kNoDataToRead)
    {
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(ara::core::nullopt);
    }

    return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
        exm::psc::ProcessStateClientErrc::kGeneralError);
}

}  // namespace psc
}  // namespace exm
