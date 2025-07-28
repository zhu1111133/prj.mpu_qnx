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
/// @file      SecServImpl.hpp
/// @brief     Class definition for the ARA::COM implementation
/// @author    VRTE security team
/// @copyright 2019

#ifndef _SECSERVERIMPL_HPP_
#define _SECSERVERIMPL_HPP_

#include "AraComDataHandler.hpp"
#include "ConnectionServerAraCom.hpp"
#include "Listener.hpp"
#include "bosch/vrte/sec/crypto/seccryptoservice_skeleton.h"
#include <thread>
#include <unordered_map>
#include <vector>

namespace ara
{
namespace crypto
{
namespace ipc
{
class SecServerImpl : public bosch::vrte::sec::crypto::skeleton::SecCryptoServiceSkeleton
{
public:
    SecServerImpl(const ara::com::InstanceIdentifier& f_instance,
                  ConnectionHandler handler) noexcept;
    SecServerImpl(const SecServerImpl&) = delete;
    SecServerImpl& operator=(const SecServerImpl&) = delete;
    virtual ~SecServerImpl() noexcept;
    ara::core::Future<bosch::vrte::sec::crypto::OutputprocessRequest>
    processRequest(const uint16_t input0, const uint32_t input1, const InOutStruct input2) override;
    ara::core::Future<bosch::vrte::sec::crypto::OutputcryptoHandshake>
    cryptoHandshake(const uint16_t input0, const uint16_t input1) override;
    void setKey(const uint16_t input0, const uint32_t input1, const guidstruct input2) override;

    // additional method to cleanup threads
    void Stop();
    bool Init();

private:
    std::string m_instance;
    ConnectionHandler m_connection_handler;
    static uint32_t s_latest_client_id;
    std::unordered_map<uint32_t, std::shared_ptr<AraComDataHandlerInterface>> m_client_map;
    std::mutex m_ara_com_mutex;
    std::vector<std::thread> m_ctx_threads;
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> m_crypto_data;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* End of _SECSERVERIMPL_HPP_ */
