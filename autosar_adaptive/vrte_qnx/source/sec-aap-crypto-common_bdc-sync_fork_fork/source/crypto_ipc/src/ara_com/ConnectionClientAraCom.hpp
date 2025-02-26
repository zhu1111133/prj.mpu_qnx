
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
/// @file      ConnectionClientAraCom.hpp
/// @brief     Class definition for crypto IPC connection client  for ara::com
/// @author    VRTE security team
/// @copyright 2019
#ifndef _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENTARACOM_HPP_
#define _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENTARACOM_HPP_

#include "Connection.hpp"
#include "bosch/vrte/sec/crypto/seccryptoservice_proxy.h"
#include <atomic>

namespace ara
{
namespace crypto
{
namespace ipc
{
class ConnectionClientAraCom : public Connection
{
public:
    ConnectionClientAraCom(ReqID id, crypto_providers::CryptoProviderId provider) noexcept;
    ~ConnectionClientAraCom() noexcept;

    ConnectionClientAraCom(const ConnectionClientAraCom&) = delete;
    ConnectionClientAraCom& operator=(const ConnectionClientAraCom&) = delete;

    CryptoDataType* GetTargetMem() const override;

    ReqID GetCtxId() const override;                       // todo : make it const
                                                           /**
                                                            * @brief Get the service provider(wolfcrypt, botan etc.) for this connection
                                                            * @return type of service provider
                                                            */
    crypto_providers::CryptoProviderId GetServiceProvider() const override; // todo : make it const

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

    /**
     * @brief Acquire needed resources(create unix socket, init shm etc.)
     * @param[in] id: id of calling the context
     * @return true on success, false otherwise
     */
    bool Init();

    /**
     * @brief Cleanup resources(close socket, release shm etc.)
     * @return true on success, false otherwise
     */
    bool Deinit();

protected:
private:
    static std::atomic<bool> s_runtime_init;
    ReqID m_CtxId;
    crypto_providers::CryptoProviderId m_provider;
    std::unique_ptr<bosch::vrte::sec::crypto::proxy::SecCryptoServiceProxy> m_proxyInst_p = nullptr;

    std::uint64_t m_clientId;
    bosch::vrte::sec::crypto::OutputprocessRequest m_output;
    std::unique_ptr<CryptoDataType> m_crypto_data;
    ReqID m_current_request;

    // std::mutex m_response_mutex;
    // std::condition_variable m_response_cv;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENTARACOM_HPP_ */
