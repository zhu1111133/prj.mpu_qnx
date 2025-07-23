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
/// @file      ListenerAraCom.cpp
/// @brief     class definition for crypto IPC listener  for ara::com
/// @author    VRTE security team
/// @copyright 2019

#ifndef _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERARACOM_HPP_
#define _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERARACOM_HPP_

#include "Listener.hpp"
#include "SecServerImpl.hpp"
#include "bosch/vrte/sec/crypto/seccryptoservice_skeleton.h"
#include <memory>

constexpr char insrance_id[] = "1";

namespace ara
{
namespace crypto
{
namespace ipc
{
class ListenerAraCom : public Listener
{
public:
    ListenerAraCom();
    ListenerAraCom(const ListenerAraCom&) = delete;
    ListenerAraCom& operator=(const ListenerAraCom&) = delete;

    virtual ~ListenerAraCom();

    virtual void Start(ConnectionHandler handler) override;
    virtual void Stop() override;

    bool Init() ;
    bool Deinit();

private:
    std::unique_ptr<SecServerImpl> m_skeletonInst_p;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* _CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERARACOM_HPP_ */
