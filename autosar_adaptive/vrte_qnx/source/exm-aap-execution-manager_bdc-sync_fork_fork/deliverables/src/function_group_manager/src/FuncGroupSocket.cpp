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
/// @file      FuncGroupSocket.cpp
/// @brief     Class that handles communication between FuncGroupManager and STM
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "fgm/FuncGroupSocket.hpp"
#include "log/Log.hpp"

namespace exm
{
namespace fgm
{

void FuncGroupSocket::createSocket()
{
    /* RULECHECKER_comment(1, 1, check_octal_constant, "The API takes an octal constant as a parameter", true); */
    if (m_pipc_socket.create(m_socket_name.c_str(), 0660U) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupSocket::createFunctionGroupSocket Failed to create FGM-STM socket");
        m_socket_created = false;
    }
    else
    {
        m_socket_created = true;
    }
}

StdReturnType FuncGroupSocket::sendError(const ara::exec::fgStopped& error)
{
    if (!m_socket_created)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupSocket::sendError Failed to queue execution error event because socket was not created");
        return StdReturnType::FATAL_ERROR;
    }
    if (m_pipc_socket.trySend(error) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupSocket::sendError Failed to queue execution error event");
        return StdReturnType::FATAL_ERROR;
    }
    return StdReturnType::OK;
}

} /* namespace fgm */
} /* namespace exm */
