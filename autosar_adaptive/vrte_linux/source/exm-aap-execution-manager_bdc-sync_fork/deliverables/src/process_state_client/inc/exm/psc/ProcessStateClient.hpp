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
/// @file      ProcessStateClient.hpp
/// @brief     Header of ProcessStateClient implementation
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================

#ifndef _PROCESSSTATE_CLIENT_HPP_INCLUDED
#define _PROCESSSTATE_CLIENT_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "exm/pipc/pimp/Socket.hpp"
#include "exm/psc/IProcessStateClient.hpp"
#include "exm/psc/PosixProcess.hpp"

namespace exm
{
namespace psc
{
/// @traceid{SWS_EM_EXT_100160}@tracestatus{draft}
/// @brief IProcessStateClient interface implementation for handling the information about each Processe current state.
class ProcessStateClient : public IProcessStateClient
{

public:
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

    /// @traceid{SWS_EM_EXT_100166}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if some process state was changed since the last time
    ///        when PHM read the data.
    /// @returns This call shall give PHM an overview, if there are PosixProcesses to be parsed.
    bool AnyProcessStateChanged() noexcept override;

    /// @traceid{SWS_EM_EXT_100167}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if an overflow happened. After each PHM polling, this flag is set to false.
    /// @details Meaning PHM did not managed to parse all changed PosixProcesses before the maximum queue size was reached.
    ///          in this case information gets lost and PHM cannot retrieve it anymore.
    /// @returns true if an overflow happened since the last time PHM retrieved the queued posix process information.
    bool QueuedPosixProcessesOverflow() noexcept override;

    /// @traceid{SWS_EM_EXT_100168}@tracestatus{draft}
    /// @brief Returns the queued PosixProcess, which changed and PHM has not yet parsed.
    /// @details the maximum number of queued PosixProcesses will be set during implementation phase and
    ///          is tighly related to the maximum amount of shared memory defined in a project
    /// @returns Returns the queued PosixProcess, which PHM has not yet parsed.
    ara::core::Result<exm::psc::PosixProcess> GetNextChangedPosixProcess() noexcept override;

private:
    /// @brief exmpipc::pimp::Socket through which we retrive process state updates from EXM
    exmpipc::pimp::Socket m_EXM_PHM_socket;

    /// @brief path of the exmpipc::pimp::Socket
    ara::core::String m_socket_name { "EXM_PHM" };

    /// @brief exmpipc::pimp::Socket node id
    exmpipc::NodeId m_nodeId = 100;
};

} // namespace psc
} // namespace exm

#endif
