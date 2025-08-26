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

#ifndef RB_EXM_PLUGIN_PROCESS_STATE_SERVER_HPP_INCLUDED
#define RB_EXM_PLUGIN_PROCESS_STATE_SERVER_HPP_INCLUDED

#include "bosch/vrte/saf/ipc/IpcServer.hpp"
#include "exm/psc/PosixProcess.hpp"
#include "pipc/shmem/MappedPtr.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

/// @brief Shared Memory Representation of a PosixProcess
/// Not using the PosixProcess directly because the mapping information is only available
/// within the exm shared library implementation. AUTOSAR path mapping information is build on the fly so the
/// test writer does not need to be aware of it.
struct PosixProcessShmem
{
    /// @brief AUTOSAR path of the process
    char asrPath[256]{};
    /// @brief AUTOSAR path of the FGState
    char asrFGState[256]{};
    /// @brief Id of the processs state
    exm::apl::State processStateId{exm::apl::State::TERMINATED};
    /// @brief Timestamp of the event
    uint64_t timestamp{0};
};

/// @brief Shared Memory representation for maintaining failure injection flags of ProcessStateClient interface
struct ProcessStateClientFailuresShmem
{
    std::atomic<bool> initFailure{false};
    std::atomic<bool> getNextChangedPosixProcessFailure{false};
    std::atomic<int> errorCode{-1};
};

/// @brief The server of the IPC communication to PHM
/// This class creates and owns the shared memory that is used to communicate with PHM.
class ProcessStateServer
{
public:
    /// @brief Maximum number of supported PosixProcess entries
    static constexpr std::size_t kProcessBufferSize = 512;
    /// @brief The name of the shared memory path for sending posix process events
    static constexpr const char* const StateServerShmemPath = "phm_exm_process_state_server";
    /// @brief The name of the shared memory path for controlling failure injection
    static constexpr const char* const StateServerErrorsShmemPath = "phm_exm_process_state_server_errors";

    /// @brief Creates the shared memory
    ProcessStateServer();

    /// @brief Destroys the shared memory
    ~ProcessStateServer();

    /// @brief Add a PosixProcess entry to the shared memory
    /// @param[in] process The new process entry
    void addPosixProcess(const PosixProcessShmem& process);

    /// @brief Set the flag to trigger init failure
    /// @param[in] f_errorCode The error code to return within ara::core::Result
    void setInitFailure(int f_errorCode);

    /// @brief Set the flag to return an error when GetNextChangedPosixProcess() is called
    /// @param[in] f_errorCode The error code to return within ara::core::Result
    void setGetNextChangedPosixProcessError(int f_errorCode);

private:
    using ProcessStateClientErrorIpc = pipc::shmem::MappedPtr<ProcessStateClientFailuresShmem>;
    using ProcessIpcServer = ipc::IpcServer<PosixProcessShmem, kProcessBufferSize>;
    ProcessIpcServer ipcServer;
    ProcessStateClientErrorIpc stateClientErrorIpc;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif