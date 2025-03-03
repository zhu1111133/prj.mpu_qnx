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
/// @file      ConnectionServerAraCom.hpp
/// @brief     Class definition for crypto IPC connection server  for ara::com
/// @author    VRTE security team
/// @copyright 2019

#ifndef _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVERARACOM_HPP_
#define _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVERARACOM_HPP_

#include "AraComDataHandler.hpp"
#include "Connection.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
class ConnectionServerAraCom : public Connection
{
public:
    ConnectionServerAraCom(uint32_t clientId,
                           ReqID request_id,
                           crypto_providers::CryptoProviderId provider,
                           std::shared_ptr<AraComDataHandler> data_handler,
                           int exitFd) noexcept;
    ~ConnectionServerAraCom() noexcept;
    ConnectionServerAraCom(const ConnectionServerAraCom&) = delete;
    ConnectionServerAraCom& operator=(const ConnectionServerAraCom&) = delete;

    CryptoDataType* GetTargetMem() const override;

    ReqID GetCtxId() const override;
    /**
     * @brief Get the service provider(wolfcrypt, botan etc.) for this connection
     * @return type of service provider
     */
    crypto_providers::CryptoProviderId GetServiceProvider() const override;

    /**
     * @brief Get the unique ID for this connection
     * @return unique ID
     */
    std::uint64_t GetConnectionID() const override;

    bool GetPeerCredentials(PeerCredentials& credentials) const override;

    /**
     * @brief Send a request, header only
     * @param[in] buf: pointer to the request header
     * @param[in] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    bool Send(const void* buf, size_t bufSize) override;

    /**
     * @brief Receive response, header only
     * @param[out] buf: pointer to the response header
     * @param[in/out] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    bool Recv(void* buf, size_t& bufSize) override;

protected:
private:
    std::uint64_t m_client_id;
    ReqID m_ctx_id;
    crypto_providers::CryptoProviderId m_provider;

    std::shared_ptr<AraComDataHandlerInterface> m_data_handler;
    int m_ExitFd;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVERARACOM_HPP_ */
