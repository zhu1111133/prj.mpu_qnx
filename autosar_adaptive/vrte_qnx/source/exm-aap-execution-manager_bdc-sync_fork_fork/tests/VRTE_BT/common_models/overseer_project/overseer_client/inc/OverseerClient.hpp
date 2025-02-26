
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
/// @file      OverseerClient.hpp
/// @brief     OverseerClient header implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================

#ifndef _OVERSEER_CLIENT_HPP_INCLUDED
#define _OVERSEER_CLIENT_HPP_INCLUDED

#include "pipc_sa/pimp/Socket.hpp"
#include "payload/common.hpp"
#include "payload/ClientPayload.hpp"
#include "ara/log/logger.h"

namespace overseer
{
namespace client
{

class OverseerClient
{

public:
    OverseerClient(ara::log::Logger logger) : overseerSocket{}, logger{logger} {};

    OverseerClient(OverseerClient const&) noexcept = delete;

    OverseerClient(OverseerClient&&) noexcept = delete;

    OverseerClient& operator=(const OverseerClient& other) = delete;

    OverseerClient& operator=(OverseerClient&& other) = delete;

    ~OverseerClient() noexcept = default;

    bool Init() noexcept
    {
        const char* env_var = std::getenv("OVERSEER_CLIENT");
        if (env_var == nullptr)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> OVERSEER_CLIENT env var is not set";
            return false;
        }
        auto result = overseerSocket.connect(env_var, pipc_sa::pimp::ConnectionMode::kStraight);

        if (result != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Connection to Overseer failed with pipc error: " << pipc_sa::ToString(result);
            return false;
        }

        return true;
    };

    void Ready() noexcept
    {
        auto result = overseerSocket.trySend(overseer::payload::ClientPayload::kReady);

        if (result != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to send kReady to Overseer with pipc error: " << pipc_sa::ToString(result);
        }
    };

    void Wait() noexcept
    {
        overseerSocket.wait();
    }

    void ReadyAndWait() noexcept
    {
        auto result = overseerSocket.trySend(overseer::payload::ClientPayload::kReady);

        if (result != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to send kReady to Overseer with pipc error: " << pipc_sa::ToString(result);
        }

        overseerSocket.wait();
    };

    void Done() noexcept
    {
        auto result = overseerSocket.trySend(overseer::payload::ClientPayload::kDone);

        if (result != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to send kReady to Overseer with pipc error: " << pipc_sa::ToString(result);
        }
    };

private:
    pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true> overseerSocket;

    ara::log::Logger logger;
};

} // namespace client
} // namespace overseer

#endif
