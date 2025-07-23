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

/// @file      PipcChannelSTM.cpp
/// @brief     PIPC Channel STM Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita

#include "utils/PipcChannelSTM.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"
#include <chrono>
#include <fcntl.h>
#include <unistd.h>
#include "iostream"
#include "cstdlib"

namespace exm
{
namespace utils
{
PipcChannelSTM::PipcChannelSTM() : socket(), mutex(), condition(){}

StdReturnType PipcChannelSTM::Init(const char* nameSocketCreate)
{
    /* RULECHECKER_comment(1, 1, check_octal_constant, "The API takes as a parameter an octal constant", true); */
    if (socket.create(nameSocketCreate, 0660U) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "PipcChannelSTM::Init - Failed to create server socket");
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType PipcChannelSTM::Connect(const char* nameSocketConnect)
{
    pipc_sa::ReturnCode retCode = socket.connect(nameSocketConnect, pipc_sa::pimp::ConnectionMode::kStraight);
    if (retCode != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "PipcChannelSTM::Connect - Failed to connect client socket");
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType PipcChannelSTM::SendMessage(const PipcMessageSTM& message)
{
    if (socket.trySend(message) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "PipcChannelSTM::SendMessage - Failed to send message");
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    log::Log(Severity::CT_DEBUG, "PipcChannelSTM::SendMessage successfully executed");
    return StdReturnType::OK;
}

bool PipcChannelSTM::QueuedMessagesOverflow()
{
    return socket.getOverflowFlag();
}

bool PipcChannelSTM::AnyMessageChanged() noexcept
{
    PipcMessageSTM* changedMsg = nullptr;
    if (socket.tryPeek(changedMsg) == pipc_sa::ReturnCode::kOk)
    {
        return true;
    }
    else
    {
        return false;
    }
}

StdReturnType PipcChannelSTM::ReadNextMessage(PipcMessageSTM& message)
{
    auto res = socket.tryReceive(message);
    if (res != pipc_sa::ReturnCode::kOk)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType PipcChannelSTM::WaitForNewData(const uint32_t timeInMs)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    PipcMessageSTM* changedMsg = nullptr;
    std::unique_lock<std::mutex> lock(mutex);

    if (!condition.wait_for(lock, std::chrono::milliseconds(abs(static_cast<int>(timeInMs))), [&] {
            return socket.tryPeek(changedMsg) == pipc_sa::ReturnCode::kOk;
        }))
    {
        // Timeout occurred
        rv = StdReturnType::TIMEOUT;
    }
    else
    {
        rv = StdReturnType::OK;
    }

    return rv;
    // Else: New data has arrived, continue processing
}

void PipcChannelSTM::WaitForNewData()
{
    socket.wait();
}

void PipcChannelSTM::WakeUp()
{
    socket.notifySelf();
}

void PipcChannelSTM::Close()
{
    static_cast<void>(socket.close());
}
} /* namespace utils */
} /* namespace exm */
