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
/// @file      ProcessStateNotifier.cpp
/// @brief     EXM-PHM API implementation of ProcessStateNotifier
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Paul Puscas
//====================================================================================
#include "ProcessStateNotifier.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "log/Log.hpp"
#include "utils/DaemonMemoryPool.hpp"
namespace exm
{
namespace psn
{

ProcessStateNotifier::ProcessStateNotifier() noexcept : m_socket_name{"ProcessState", utils::DaemonMemoryPool::get().get_memory_resource()}
{
}

ProcessStateNotifier::~ProcessStateNotifier() noexcept
{
    static_cast<void>(m_EXM_PHM_socket.close());
}

ara::core::Result<void> ProcessStateNotifier::Init() noexcept
{
    /* RULECHECKER_comment(1, 1, check_octal_constant, "The API takes as a parameter an octal constant", true); */
    if (m_EXM_PHM_socket.create(m_socket_name.c_str(), 0260U) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "Failed to create EXM-PHM socket");
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
    log::Log(Severity::CT_DEBUG, "ProcessStateNotifier::Init successfully executed");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> ProcessStateNotifier::QueuePosixProcess(const exm::psc::PosixProcess& f_posixProcess) noexcept
{
    if (m_EXM_PHM_socket.trySend(f_posixProcess) == pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::CT_DEBUG, "ProcessStateNotifier::QueuePosixProcess successfully executed");
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        log::Log(Severity::ERROR, "Failed to queue posix process");
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kPosixProcessOverflow);
    }
}

utils::PmrString ProcessStateNotifier::getSocketName() const
{
    return m_socket_name;
}

void ProcessStateNotifier::setSocketName(utils::PmrString& name)
{
    m_socket_name = name;
}

} // namespace psn
} // namespace exm