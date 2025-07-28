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
/// @file      CallbackStateClient.cpp
/// @brief     Intermediate class between StateClient and FuncGroup
/// @details   where the data received via PiPC will be stored and the callback function will be called
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis GURITA
//====================================================================================

#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "log/Debug.hpp"
#include "log/Logger.hpp"

namespace ara
{
namespace exec
{
CallbackStateClient* CallbackStateClient::_sharedCallback = nullptr;
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Will be analysed with Problem WI #35645", false); */
std::function<void(const ara::exec::ExecutionErrorEvent&)> CallbackStateClient::_undefinedStateCallback;

CallbackStateClient::CallbackStateClient() noexcept
        : m_socket_name{"FGM_STM", ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()}
{
}

CallbackStateClient::~CallbackStateClient() noexcept
{
    if (m_socketConnected)
    {
        m_FGM_STM_socket.close();
    }
    else
    {
        // if the connection with the socket is not successful then we don't need to close it
    }
}

void CallbackStateClient::setSharedCallback(CallbackStateClient* callback) noexcept
{
    _sharedCallback = callback;
}

CallbackStateClient* CallbackStateClient::getSharedCallback() noexcept
{
    return _sharedCallback;
}

void CallbackStateClient::SendAdressOfCallback(std::function<void(const ara::exec::ExecutionErrorEvent&)> error) noexcept
{
    _undefinedStateCallback = error;
}

void CallbackStateClient::SetParameters(ara::exec::ExecutionErrorEvent& error) noexcept
{
    if (_undefinedStateCallback == nullptr)
    {
        exm::log::Log(exm::Severity::ERROR, "CallbackStateClient::SetParameters The callback function has not yet been set!");
        return;
    }

    _undefinedStateCallback(error);
}

ara::core::Result<void> CallbackStateClient::InitSocket() noexcept
{
    if (m_FGM_STM_socket.connect(m_socket_name.c_str(), pipc_sa::pimp::ConnectionMode::kStraight) != pipc_sa::ReturnCode::kOk)
    {
        m_socketConnected = false;
        exm::log::Log(exm::Severity::ERROR, "CallbackStateClient::InitSocket Failed to receive connect to socket!");
        return ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError);
    }
    else
    {
        m_socketConnected = true;
    }

    return ara::core::Result<void>::FromValue();
}

bool CallbackStateClient::AnyExecErrorEventChanged() noexcept
{
    if (m_socketConnected)
    {
        ara::exec::fgStopped* changedFG = nullptr;
        if (m_FGM_STM_socket.tryPeek(changedFG) == pipc_sa::ReturnCode::kOk)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        // if the connection with the socket is not successful then return false by default
        return false;
    }
}

bool CallbackStateClient::QueuedExecErrorEvent() noexcept
{
    if (m_socketConnected)
    {
        return m_FGM_STM_socket.getOverflowFlag();
    }
    else
    {
        // if the connection with the socket is not successful then return false by default
        return false;
    }
}

ara::core::Result<ara::exec::fgStopped> CallbackStateClient::GetNextChangedExecErrorEvent() noexcept
{
    if (m_socketConnected)
    {
        ara::exec::fgStopped execErrEv;
        auto res = m_FGM_STM_socket.tryReceive(execErrEv);
        if (res != pipc_sa::ReturnCode::kOk)
        {
            exm::log::Log(exm::Severity::ERROR, "CallbackStateClient::GetNextChangedExecErrorEvent Failed to receive ExecErrEv!");
            return ara::core::Result<ara::exec::fgStopped>::FromError(ara::exec::ExecErrc::kFailed);
        }

        return ara::core::Result<ara::exec::fgStopped>::FromValue(execErrEv);
    }
    else
    {
        // if the connection with the socket is not successful then return kFailed by default
        return ara::core::Result<ara::exec::fgStopped>::FromError(ara::exec::ExecErrc::kFailed);
    }
}

void CallbackStateClient::WaitForMessage() noexcept
{
    if (m_socketConnected)
    {
        m_FGM_STM_socket.wait();
    }
    else
    {
        // if the connection with the socket is not successful then exit directly
    }
}

void CallbackStateClient::StopThread() noexcept
{
    if (m_socketConnected)
    {
        m_FGM_STM_socket.notifySelf();
    }
    else
    {
        // if the connection with the socket is not successful then we don't need to notify the socket
    }
}

} // namespace exec
} // namespace ara
