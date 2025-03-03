// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ProcessStateNotifier.hpp
/// @brief     EXM-PHM API implementation of ProcessStateNotifier
/// @copyright DENSO Corporation 2022
/// @author    Paul Puscas
//=============================================================================

#ifndef _PROCESSSTATE_NOTIFIER_HPP_INCLUDED
#define _PROCESSSTATE_NOTIFIER_HPP_INCLUDED

#include "ara/core/result.h"

#include "IProcessStateNotifier.hpp"
#include "ara/core/string.h"
#include "exm/pipc/pimp/Socket.hpp"
#include "exm/psc/PosixProcess.hpp"
#include "log/Log.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace psn
{

///
/// @brief ProcessStateNotifier implementation for handling the information about each Process current state.
///        Execution Management (EXM) shall use this implementation in order to properly store
///        information about the current state from the posix processes running in the scope of an Adaptie Machine.
///        Each posix process state change is stored by Execution Management (EXM) and can be read by PHM.
///
class ProcessStateNotifier
{

public:
    /// @brief Constructor that creates the ProcessStateNotifier.
    /// @details EXM shall create an instance of this class to write the process state changes via the provided API.
    ProcessStateNotifier() noexcept;

    /// @brief Copy constructor that creates the ProcessStateNotifier.
    ProcessStateNotifier(ProcessStateNotifier const&) noexcept = delete;

    /// @brief Move constructor that creates the ProcessStateNotifier.
    ProcessStateNotifier(ProcessStateNotifier&&) noexcept = delete;

    /// @brief Copy-assign another ProcessStateNotifier to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessStateNotifier& operator=(const ProcessStateNotifier& other) = delete;

    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessStateNotifier& operator=(ProcessStateNotifier&& other) = delete;

    /// @brief Destructor.
    virtual ~ProcessStateNotifier() noexcept;

    // >>>>>>>>>>>>>> Handling Database at IPC level <<<<<<<<<<<<<<<<<<

    /// @traceid{SWS_EM_EXT_100107}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for writing the PosixProcess.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() noexcept;

    /// @traceid{SWS_EM_EXT_100103}@tracestatus{draft}
    /// @traceid{SWS_EM_EXT_100108}@tracestatus{draft}
    /// @traceid{SWS_EM_EXT_100109}@tracestatus{draft}
    /// @brief Writes via IPC the latests Process State change, so that PHM can be informed about it.
    /// @details the PosixProcess structure should be complete at his moment. That means:
    ///          FunctionGroupStateId, ProcessModelled Id, current ProcessState, timestamp are known and set.
    ///          if no more free shared memory, oldest writen PosixProcess shall be removed and the new PosixProcess added.
    /// @param[in]   f_posixProcess   The PosixProcess to be queued
    /// @returns false if an error occurs.
    ara::core::Result<void> QueuePosixProcess(const exm::psc::PosixProcess& f_posixProcess) noexcept;

    // Note: opening, closing IPC connection, writing, erasing, re-writing data via IPC, are methods, which need to be added during the
    //          implementation of this API. Since only at that time, the details of implementation will be clear and known.

    ara::core::String getSocketName() const;

    void setSocketName(ara::core::String& name);

    exmpipc::pimp::Socket m_EXM_PHM_socket;

private:
    ara::core::String m_socket_name { "EXM_PHM" };
    exmpipc::NodeId m_nodeId = 100;
};

} // namespace psn
} // namespace exm
#endif
