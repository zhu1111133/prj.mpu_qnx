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
/// @file      ProcessStateNotifier.cpp
/// @brief     EXM-PHM API implementation of ProcessStateNotifier
/// @copyright DENSO Corporation 2022
/// @author    Paul Puscas
//=============================================================================
#include "../inc/ProcessStateNotifier.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "log/Log.hpp"
namespace exm
{
namespace psn
{

ProcessStateNotifier::ProcessStateNotifier() noexcept
    : m_EXM_PHM_socket {} {};
ProcessStateNotifier::~ProcessStateNotifier() noexcept
{
    m_EXM_PHM_socket.close();
};

ara::core::Result<void> ProcessStateNotifier::Init() noexcept
{
    if (m_EXM_PHM_socket.create(m_socket_name.c_str(), 0600U, m_nodeId) != exmpipc::ReturnVal::kOk)
    {
        log::Log(Severity::ERROR, "Failed to create EXM-PHM socket");
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }

    return ara::core::Result<void>::FromValue();
};

ara::core::Result<void> ProcessStateNotifier::QueuePosixProcess(const exm::psc::PosixProcess& f_posixProcess) noexcept
{
    if (m_EXM_PHM_socket.send(f_posixProcess) == exmpipc::ReturnVal::kOk)
    {
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        log::Log(Severity::ERROR, "Failed to queue posix process");
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kPosixProcessOverflow);
    }
};

ara::core::String ProcessStateNotifier::getSocketName() const
{
    return m_socket_name;
}

void ProcessStateNotifier::setSocketName(ara::core::String& name)
{
    m_socket_name = name;
}

} // namespace psc
} // namespace exm