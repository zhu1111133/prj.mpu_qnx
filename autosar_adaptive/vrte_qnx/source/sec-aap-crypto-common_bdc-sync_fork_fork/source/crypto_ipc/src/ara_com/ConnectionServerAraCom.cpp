
//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      ConnectionServerAraCom.cpp
/// @brief     Class implementation for crypto IPC connection server  for ara::com
/// @author    VRTE security team
/// @copyright 2019
#include "ConnectionServerAraCom.hpp"

#include "IpcCommonTypes.hpp"
#include <string>

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
static const char EXIT_MSG[] = "done";

ConnectionServerAraCom::ConnectionServerAraCom(uint32_t clientId,
                                               ReqID request_id,
                                               crypto_providers::CryptoProviderId provider,
                                               std::shared_ptr<AraComDataHandler> data_handler,
                                               int exitFd) noexcept:
    m_client_id{clientId},
    m_ctx_id{request_id},
    m_provider{provider},
    m_data_handler{data_handler},
    m_ExitFd{exitFd}
{
}

ConnectionServerAraCom::~ConnectionServerAraCom() noexcept
{
}

std::uint64_t ConnectionServerAraCom::GetConnectionID() const
{
    return m_client_id;
}

bool ConnectionServerAraCom::GetPeerCredentials(PeerCredentials& credentials) const
{
    return false;
}

bool ConnectionServerAraCom::Send(const void* buf, size_t bufSize)
{
    uint16_t res = static_cast<uint16_t>(((static_cast<const IPCRequest*>(buf))->reqId));
    m_data_handler->PostOutgoingResponse(res);
    return true;
}

bool ConnectionServerAraCom::Recv(void* buf, size_t& bufSize)
{
    uint16_t request = m_data_handler->WaitForIncomingRequest();
    (static_cast<IPCRequest*>(buf))->reqId = static_cast<ReqID>(request);
    return true;
}

CryptoDataType* ConnectionServerAraCom::GetTargetMem() const
{
    return m_data_handler->GetTargetMem();
}
ReqID ConnectionServerAraCom::GetCtxId() const
{
    return m_ctx_id;
}

crypto_providers::CryptoProviderId ConnectionServerAraCom::GetServiceProvider() const
{
    return m_provider;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
