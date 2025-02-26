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

/// @file      PipcChannel.cpp
/// @brief     PIPC Channel Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#include "utils/PipcChannel.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"
#include <chrono>
#include <fcntl.h>
#include <unistd.h>

namespace exm
{
namespace utils
{
PipcChannel::PipcChannel() : IChannelP(), socket() {}

StdReturnType PipcChannel::Init(const char* name_server, const char* name_client)
{
    if (name_client == nullptr && name_server == nullptr)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (name_server != nullptr)
    {

        /* RULECHECKER_comment(1, 1, check_octal_constant, "The API takes as a parameter an octal constant", true); */
        if (socket.create(name_server, 0660U) != pipc_sa::ReturnCode::kOk)
        {
            log::Log(Severity::ERROR, "PipcChannel::Init - Failed to create socket");
            return StdReturnType::GENERAL_ERROR;
        }
    }

    if (name_client != nullptr)
    {

        if (socket.connect(name_client, pipc_sa::pimp::ConnectionMode::kStraight) != pipc_sa::ReturnCode::kOk)
        {
            log::Log(Severity::ERROR, "PipcChannel::Init - Failed to connect as client to the socket");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType PipcChannel::SendMessage(const PipcMessage& message)
{
    if (socket.trySend(message) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "PipcChannel::SendMessage - Failed to send message");
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    return StdReturnType::OK;
}

bool PipcChannel::QueuedMessagesOverflow()
{
    return socket.getOverflowFlag();
}

StdReturnType PipcChannel::ReadNextMessage(PipcMessage& message)
{
    auto res = socket.tryReceive(message);
    if (res != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "PipcChannel::Read - Failure to read message");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType PipcChannel::WaitForNewData(const uint32_t timeInMs)
{
    bool abortPolling = false;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    auto initalTime = std::chrono::steady_clock::now();

    while (abortPolling == false)
    {
        // 30ms sleep
        struct timespec t_spec;
        t_spec.tv_sec = 0;
        t_spec.tv_nsec = 30000000;
        static_cast<void>(clock_nanosleep(CLOCK_MONOTONIC, 0, &t_spec, nullptr));
        auto currentTime = std::chrono::steady_clock::now();
        auto duration = currentTime - initalTime;

        uint64_t duration_Uint64 = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(duration).count());

        if ((duration_Uint64 > std::numeric_limits<uint32_t>::max()))
        {
            log::Log(Severity::ERROR, "PipcChannel::WaitForNewData - durationInMs data lost.");
            return StdReturnType::GENERAL_ERROR;
        }

        uint32_t durationInMs = static_cast<uint32_t>(duration_Uint64);

        if (durationInMs > timeInMs)
        {
            abortPolling = true;
            rv = StdReturnType::TIMEOUT;
        }
        else
        {
            PipcMessage* auxMessage;
            if (socket.tryPeek(auxMessage) == pipc_sa::ReturnCode::kOk)
            {
                abortPolling = true;
                rv = StdReturnType::OK;
            }

            (void)auxMessage;
        }
    }

    return rv;
}

void PipcChannel::close()
{
    static_cast<void>(socket.close());
}
} /* namespace utils */
} /* namespace exm */
