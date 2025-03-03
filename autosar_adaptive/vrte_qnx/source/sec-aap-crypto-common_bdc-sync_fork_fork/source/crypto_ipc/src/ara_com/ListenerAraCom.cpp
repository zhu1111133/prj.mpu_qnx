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
/// @brief     Class implementation for crypto IPC listener  for ara::com
/// @author    VRTE security team
/// @copyright 2019

#include "ListenerAraCom.hpp"
#include "CryptoLog.hpp"
#include "IpcAraComConfigParams.hpp"
#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
static const int LISTEN_BACKLOG{20};
static const char EXIT_MSG[] = "stop";

ListenerAraCom::ListenerAraCom(): m_skeletonInst_p{nullptr}

{
    Init();
}

ListenerAraCom::~ListenerAraCom()
{
    Deinit();
}

void ListenerAraCom::Start(ConnectionHandler handler)
{
    m_skeletonInst_p.reset(
        new SecServerImpl(kCryptoInstanceIdentifier, handler)); // change it to make_uniqe in c++14
    m_skeletonInst_p->OfferService();
    bool isInit = m_skeletonInst_p->Init();
    if (!isInit)
    {
        LOG_ERROR << "Memory allocation failed for Listener Instance! \n";
    }
    LOG_INFO << "[COM_ARA::COM]: Service started successfully\n";
}

void ListenerAraCom::Stop()
{
    m_skeletonInst_p->Stop();
    m_skeletonInst_p->StopOfferService();
    LOG_INFO << "Service stopped\n";
}

bool ListenerAraCom::Init()
{
    LOG_INFO << "[COM_ARA::COM]:calling get instance \n";
    // initialize runtime and connect to RouDi
    ara::Runtime::GetInstance(std::string(kDaemonRuntimeInstance));
    LOG_INFO << "[COM_ARA::COM]: Listener Init Successful \n";
    return true;
}

bool ListenerAraCom::Deinit()
{
    return true;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
