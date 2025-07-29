//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "xaap/exm/psc/IProcessStateClient.hpp"

#include <memory>

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_RingBufferHelper.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"
#include "xaap/exm/psc/IProcessDataBaseClient.hpp"
#include "xaap/exm/psc/ProcessStateClientErrorCodes.hpp"

namespace xaap
{
namespace exm
{
namespace psc
{
using namespace bosch::vrte::saf;
namespace
{
std::unique_ptr<ipc::SharedMemory> sharedMemory;
std::unique_ptr<ifappl::RingBufferHelper> ringBufferHelper;

/// @brief Get the number of processes that can be read from shared memory
/// @return Number of processes ready to read
std::uint16_t numProcessesReady()
{
    const auto writeIndex{ringBufferHelper->getWriteIndex()};
    uint16_t readIndex{ringBufferHelper->getReadIndex()};
    const auto amountOfReceivedProcesses = ringBufferHelper->getIndexDifference(readIndex, writeIndex);
    return amountOfReceivedProcesses;
}

// Note that the implementation of IProcessDataBaseClient has a static map
// which allows us to access consistent mapping information across instances of IProcessDataBaseClient
IProcessDataBaseClient databaseClient;
}  // namespace

IProcessStateClient::IProcessStateClient() noexcept
{
}

ara::core::Result<void> IProcessStateClient::Init() const noexcept
{
    sharedMemory = std::make_unique<ipc::SharedMemory>(
        ipc::SharedMemory(phm::ProcessStateServer::StateServerShmemPath, phm::ProcessStateServer::kShmemSize));

    if (sharedMemory->connectReadWrite())
    {
        ifappl::RingBufferInfo* m_shmemStartPtr = static_cast<ifappl::RingBufferInfo*>(sharedMemory->getPointer());
        ringBufferHelper = std::make_unique<ifappl::RingBufferHelper>(*m_shmemStartPtr);
        ringBufferHelper->initialize();
        ringBufferHelper->setSize(phm::ProcessStateServer::kProcessBufferSize);
        return ara::core::Result<void>{};
    }

    ara::core::Result<void> result(xaap::exm::psc::ProcessStateClientErrc::kCommunicationError);
    return result;
}

bool IProcessStateClient::AnyProcessStateChanged() noexcept
{
    const auto amountOfReceivedProcesses = numProcessesReady();

    return amountOfReceivedProcesses > 0;
}

bool IProcessStateClient::QueuedPosixProcessesOverflow() noexcept
{
    const bool hasOverflow = ringBufferHelper->getOverflowIndication();
    return hasOverflow;
}

ara::core::Result<xaap::exm::psc::PosixProcess> IProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    const auto amountOfReceivedProcesses = numProcessesReady();

    if (amountOfReceivedProcesses == 0)
    {
        return ara::core::Result<xaap::exm::psc::PosixProcess>(xaap::exm::psc::ProcessStateClientErrc::kNoPosixProcess);
    }

    const auto readIndex = ringBufferHelper->getReadIndex();
    ringBufferHelper->incrementReadIndex();

    ifappl::RingBufferInfo* m_shmemStartPtr = static_cast<ifappl::RingBufferInfo*>(sharedMemory->getPointer());
    phm::PosixProcessShmem* process = reinterpret_cast<phm::PosixProcessShmem*>(m_shmemStartPtr + 1);
    process += readIndex;

    xaap::exm::psc::PosixProcess resolvedProcess{};
    resolvedProcess.id = databaseClient.GetIdByProcess(ara::core::String(process->asrPath));
    resolvedProcess.funcGroupStateId =
        databaseClient.GetFunctionGroupStateIdsByNames({ara::core::String(process->asrFGState)}).front();
    resolvedProcess.timestamp = process->timestamp;
    resolvedProcess.parsedByPHM = true;
    resolvedProcess.processStateId = process->processStateId;

    std::cout << "IProcessStateClient readProcess, id: " << static_cast<int>(resolvedProcess.id) << " pstateid "
              << static_cast<int>(resolvedProcess.processStateId)
              << " fgStateId: " << static_cast<int>(resolvedProcess.funcGroupStateId) << " timestamp "
              << process->timestamp << std::endl;

    return resolvedProcess;
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap
