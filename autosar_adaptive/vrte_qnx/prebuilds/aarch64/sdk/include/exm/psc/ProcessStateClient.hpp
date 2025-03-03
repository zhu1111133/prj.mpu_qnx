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
/// @file      ProcessStateClient.hpp
/// @brief     Header of ProcessStateClient implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================

#ifndef _PROCESSSTATE_CLIENT_HPP_INCLUDED
#define _PROCESSSTATE_CLIENT_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "exm/psc/IProcessStateClient.hpp"
#include "exm/psc/PosixProcess.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "exm/psc/common.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "exm/psc/MemoryPool.hpp"
#include "utils/PmrTypes.hpp"

namespace exm
{
namespace psc
{
/// @traceid{SWS_EM_EXT_100160}@tracestatus{draft}
/// @brief IProcessStateClient interface implementation for handling the information about each Processe current state.
class ProcessStateClient : public IProcessStateClient
{

public:
    /// @brief Constructor that creates the ProcessStateClient
    ProcessStateClient() noexcept;

    /// @brief Copy constructor that creates the ProcessStateClient.
    ProcessStateClient(ProcessStateClient const&) noexcept = delete;

    /// @brief Move constructor that creates the ProcessStateClient.
    ProcessStateClient(ProcessStateClient&&) noexcept = delete;

    /// @traceid{SWS_EM_EXT_100163}@tracestatus{draft}
    /// @brief Disable copy-assign another IProcessStateClient to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessStateClient& operator=(const ProcessStateClient& other) = delete;

    /// @traceid{SWS_EM_EXT_100164}@tracestatus{draft}
    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessStateClient& operator=(exm::psc::ProcessStateClient&& other) = delete;

    /// @traceid{SWS_EM_EXT_100162}@tracestatus{draft}
    /// @brief Destructor.
    ~ProcessStateClient() noexcept override;

    /// @traceid{SWS_EM_EXT_100165}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessState PosixProcess changes.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() noexcept override;

    /// @traceid{SWS_EM_EXT_100168}@tracestatus{draft}
    /// @brief Returns the queued PosixProcess, which changed and PHM has not yet parsed.
    /// @details the maximum number of queued PosixProcesses will be set during implementation phase and
    ///          is tightly related to the maximum amount of shared memory defined in a project
    /// @returns Returns the queued PosixProcess, which PHM has not yet parsed.
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> GetNextChangedPosixProcess() noexcept override;

private:
    /// @brief pipc_sa::pimp::Socket through which we retrieve process state updates from EXM
    pipc_sa::pimp::Socket<exm::psc::PIPC_MAXPAYLOAD, exm::psc::PIPC_QUEUE_SIZE> m_EXM_PHM_socket;

    /// @brief path of the pipc_sa::pimp::Socket
    exm::utils::PmrString m_socket_name;

    pipc_sa::shmem::MappedPtr<const exm::psc::UnrecoverableState> m_unrecoverableStateHolder;
};

} // namespace psc
} // namespace exm

#endif
