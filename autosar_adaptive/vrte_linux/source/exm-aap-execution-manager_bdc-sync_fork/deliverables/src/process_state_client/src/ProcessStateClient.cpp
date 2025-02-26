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
/// @file      ProcessStateClient.cpp
/// @brief     Implementation of ProcessStateClient
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================
#include "exm/psc/ProcessStateClient.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
namespace exm
{
namespace psc
{

ProcessStateClient::ProcessStateClient() noexcept
    : IProcessStateClient {}, m_EXM_PHM_socket {} {};
ProcessStateClient::~ProcessStateClient() noexcept
{
    m_EXM_PHM_socket.close();
};

ara::core::Result<void> ProcessStateClient::Init() noexcept
{
    if (m_EXM_PHM_socket.connect(m_socket_name.c_str(), exmpipc::pimp::internal::ConnectionMode::kStraight, m_nodeId) != exmpipc::ReturnVal::kOk)
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
    else
    {
        return ara::core::Result<void>::FromValue();
    }
};

bool ProcessStateClient::AnyProcessStateChanged() noexcept
{
    exm::psc::PosixProcess* changedProcess;
    if (m_EXM_PHM_socket.try_peek(changedProcess) == exmpipc::ReturnVal::kOk)
    {
        return true;
    }
    else
    {
        return false;
    }
};

bool ProcessStateClient::QueuedPosixProcessesOverflow() noexcept
{
    return m_EXM_PHM_socket.checkOverflow();
};

ara::core::Result<exm::psc::PosixProcess> ProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    exm::psc::PosixProcess changedProcess;
    auto res = m_EXM_PHM_socket.try_receive(changedProcess);
    if (res == exmpipc::ReturnVal::kOk)
    {
        return ara::core::Result<exm::psc::PosixProcess>::FromValue(changedProcess);
    }
    else
    {
        return ara::core::Result<exm::psc::PosixProcess>::FromError(exm::psc::ProcessStateClientErrc::kNoPosixProcess);
    }
};

} // namespace psc
} // namespace exm