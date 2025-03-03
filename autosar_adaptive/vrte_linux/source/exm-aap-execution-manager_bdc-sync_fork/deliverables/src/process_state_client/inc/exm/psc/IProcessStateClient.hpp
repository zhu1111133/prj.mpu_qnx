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
/// @file      IProcessStateClient.hpp
/// @brief     EXM-PHM API interface IProcessStateClient
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

#ifndef _IPROCESSSTATE_CLIENT_HPP_INCLUDED
#define _IPROCESSSTATE_CLIENT_HPP_INCLUDED

#include "ara/core/result.h"
#include "exm/psc/PosixProcess.hpp"

namespace exm
{
namespace psc
{

/// @traceid{SWS_EM_EXT_100160}@tracestatus{draft}
/// @brief IProcessStateClient interface for handling the information about each Processe current state.
///        Platform Health Management shall use this interface in order to properly retrieve
///        information about the current state from the posix processes running in the scope of an Adaptie Machine.
///        Each posix process state change is stored by Execution Management (EXM) and can be read by PHM.
///
class IProcessStateClient
{

public:
    /// @traceid{SWS_EM_EXT_100161}@tracestatus{draft}
    /// @brief Constructor that creates the IProcessStateClient.
    /// @details PHM shall create an instance of this class to collect the process state changes the provided API.
    IProcessStateClient() noexcept = default;

    /// @brief Copy constructor that creates the IProcessStateClient.
    IProcessStateClient(IProcessStateClient const&) noexcept = delete;

    /// @brief Move constructor that creates the IProcessStateClient.
    IProcessStateClient(IProcessStateClient&&) noexcept = delete;

    /// @traceid{SWS_EM_EXT_100163}@tracestatus{draft}
    /// @brief Disable copy-assign another IProcessStateClient to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessStateClient& operator=(const IProcessStateClient& other) = delete;

    /// @traceid{SWS_EM_EXT_100164}@tracestatus{draft}
    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessStateClient& operator=(exm::psc::IProcessStateClient&& other) = delete;

    /// @traceid{SWS_EM_EXT_100162}@tracestatus{draft}
    /// @brief Destructor.
    virtual ~IProcessStateClient() noexcept = default;

    /// @traceid{SWS_EM_EXT_100165}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessState PosixProcess changes.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError
    ///          or a void-value if no error occured.
    virtual ara::core::Result<void> Init() noexcept = 0;

    /// @traceid{SWS_EM_EXT_100166}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if some process state was changed since the last time
    ///        when PHM read the data.
    /// @returns This call shall give PHM an overview, if there are PosixProcesses to be parsed.
    virtual bool AnyProcessStateChanged() noexcept = 0;

    /// @traceid{SWS_EM_EXT_100167}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if an overflow happened. After each PHM polling, this flag is set to false.
    /// @details Meaning PHM did not managed to parse all changed PosixProcesses before the maximum queue size was reached.
    ///          in this case information gets lost and PHM cannot retrieve it anymore.
    /// @returns true if an overflow happened since the last time PHM retrieved the queued posix process information.
    virtual bool QueuedPosixProcessesOverflow() noexcept = 0;

    /// @traceid{SWS_EM_EXT_100168}@tracestatus{draft}
    /// @brief Returns the queued PosixProcess, which changed and PHM has not yet parsed.
    /// @details the maximum number of queued PosixProcesses will be set during implementation phase and
    ///          is tighly related to the maximum amount of shared memory defined in a project
    /// @returns Returns the queued PosixProcess, which PHM has not yet parsed.
    virtual ara::core::Result<exm::psc::PosixProcess> GetNextChangedPosixProcess() noexcept = 0;
};

} // namespace psc
} // namespace exm

#endif