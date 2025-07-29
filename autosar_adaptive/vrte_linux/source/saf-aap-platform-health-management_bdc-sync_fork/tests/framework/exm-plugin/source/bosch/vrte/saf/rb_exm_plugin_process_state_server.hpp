//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_EXM_PLUGIN_PROCESS_STATE_SERVER_HPP_INCLUDED
#define RB_EXM_PLUGIN_PROCESS_STATE_SERVER_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_RingBufferHelper.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "xaap/exm/psc/PosixProcess.hpp"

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
    xaap::exm::apl::ApplicationInstance::State processStateId{xaap::exm::apl::ApplicationInstance::State::TERMINATED};
    /// @brief Timestamp of the event
    uint64_t timestamp{0};
};

/// @brief The server of the IPC communication to PHM
/// This class creates and owns the shared memory that is used to communicate with PHM.
class ProcessStateServer
{
public:
    /// @brief Maximum number of supported PosixProcess entires
    static constexpr std::size_t kProcessBufferSize = 250;
    /// @brief The shared memory size in bytes
    static constexpr std::size_t kShmemSize =
        (kProcessBufferSize * sizeof(PosixProcessShmem)) + sizeof(ifappl::RingBufferInfo);
    /// @brief The name of the shared memory path
    static constexpr const char* const StateServerShmemPath = "/phm_exm_process_state_server";

    /// @brief Creates the shared memory
    ProcessStateServer();

    /// @brief Destroys the shared memory
    ~ProcessStateServer();

    /// @brief Add a PosixProcess entry to the shared memory
    /// @param[in] process The new process entry
    void addPosixProcess(const PosixProcessShmem& process);

    /// @brief Sets the overflow status to true
    void setQueueOverflowStatus();

private:
    ipc::SharedMemory m_memory;
    ifappl::RingBufferInfo* m_shmemStartPtr;
    std::unique_ptr<ifappl::RingBufferHelper> ringBufferHelper;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif