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

// WARNING: This dummy header is to be removed from this repository after EXM package for these headers are available.

#ifndef _IPROCESSSTATE_CLIENT_HPP_INCLUDED
#define _IPROCESSSTATE_CLIENT_HPP_INCLUDED

#include "PosixProcess.hpp"
#include "ara/core/result.h"

namespace xaap
{
namespace exm
{
namespace psc
{

/// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100160}@tracestatus{draft}
/// @brief IProcessStateClient interface for handling the information about each Processe current state.
///        Platform Health Management shall use this interface in order to properly retrieve
///        information about the current state from the posix processes running in the scope of an Adaptie Machine.
///        Each posix process state change is stored by Execution Management (EXM) and can be read by PHM.
///
class IProcessStateClient
{

public:
    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100161}@tracestatus{draft}
    /// @brief Constructor that creates the IProcessStateClient.
    /// @details PHM shall create an instance of this class to collect the process state changes the provided API.
    IProcessStateClient() noexcept;

    /// @brief Disable copy constructor.
    /// @param other  the other instance
    IProcessStateClient(const IProcessStateClient&) = delete;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100163}@tracestatus{draft}
    /// @brief Disable copy-assign another IProcessStateClient to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessStateClient& operator=(const IProcessStateClient& other) = delete;

    /// @brief Move constructor.
    /// @param other  the other instance
    IProcessStateClient(IProcessStateClient&&) = default;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100164}@tracestatus{draft}
    /// @brief Move-assign another IProcessStateClient to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessStateClient& operator=(xaap::exm::psc::IProcessStateClient&& other) noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100162}@tracestatus{draft}
    /// @brief Destructor.
    virtual ~IProcessStateClient() noexcept {};

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100165}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessState PosixProcess
    /// changes.
    /// @returns An instance of ara::core::Result. The instance holds an xaap::exm::psc::ProcessStateClientErrc error
    /// code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() const noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100166}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if some process state was changed since the last time
    ///        when PHM read the data.
    /// @returns true if at least one posix process changed its process state.
    bool AnyProcessStateChanged() noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100167}@tracestatus{draft}
    /// @brief This call shall give PHM an overview, if an overflow happened. After each PHM polling, this flag is set
    /// to false.
    /// @details Meaning PHM did not managed to parse all changed PosixProcesses before the maximum queue size was
    /// reached.
    ///          in this case information gets lost and PHM cannot retrieve it anymore.
    /// @returns true if an overflow happened since the last time PHM retrieved the queued posix process information.
    bool QueuedPosixProcessesOverflow() noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100168}@tracestatus{draft}
    /// @brief Returns the queued PosixProcess, which changed and PHM has not yet parsed.
    /// @details the maximum number of queued PosixProcesses will be set during implementation phase and
    ///          is tighly related to the maximum amount of shared memory defined in a project
    /// @returns An instance of ara::core::Result. The instance holds a PosixProcess struct, which contains all relevant
    /// information about the current posix process. Or the error code kNoPosixProcess, if there are no more processes
    /// to parse.
    ara::core::Result<xaap::exm::psc::PosixProcess> GetNextChangedPosixProcess() noexcept;
};

}  // namespace psc
}  // namespace exm
}  // namespace xaap

#endif