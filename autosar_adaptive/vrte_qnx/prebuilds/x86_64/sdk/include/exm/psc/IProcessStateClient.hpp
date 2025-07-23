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
/// @file      IProcessStateClient.hpp
/// @brief     EXM-PHM API interface IProcessStateClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Salvador Ruiz Cabrera
//====================================================================================

#ifndef _IPROCESSSTATE_CLIENT_HPP_INCLUDED
#define _IPROCESSSTATE_CLIENT_HPP_INCLUDED

#include "ara/core/result.h"
#include "exm/psc/PosixProcess.hpp"

namespace exm
{
namespace psc
{

/// @traceid{SWS_EM_EXT_100160}@tracestatus{draft}
/// @brief IProcessStateClient interface for handling the information about each Process current state.
///        Platform Health Management shall use this interface in order to properly retrieve
///        information about the current state from the posix processes running in the scope of an Adaptive Machine.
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
    ///          or a void-value if no error occurred.
    virtual ara::core::Result<void> Init() noexcept = 0;

    /// @traceid{SWS_EM_EXT_100168}@tracestatus{draft}
    /// @brief Returns the queued PosixProcess, which changed and PHM has not yet parsed.
    /// @details the maximum number of queued PosixProcesses will be set during implementation phase and
    ///          is tightly related to the maximum amount of shared memory defined in a project
    /// @returns Returns the queued PosixProcess, which PHM has not yet parsed.
    virtual ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> GetNextChangedPosixProcess() noexcept = 0;
};

} // namespace psc
} // namespace exm

#endif