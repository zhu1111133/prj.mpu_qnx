//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       tests/VRTE_SCT/Connection_ipc_sct.cpp
/// @brief      testing the public interfaces provided by IPC_Crypto
/// @copyright  Robert Bosch GmbH 2022
/// @author     Jayanthi Guruswamy
/// @version    Inital version
/// @remarks    Test cases used by BOSCH for components

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ListenerFactory.hpp"

#include "gtest/gtest.h"

using namespace ara::crypto::ipc;

namespace
{

class Server
{
public:
    Server(ConnectionHandler handler)
    {
        CLOG_INFO("listen");
        mListener = Listen();

        CLOG_INFO("listener start");
        mListener->Start(handler);
        CLOG_INFO("listener started");
    }

    ~Server()
    {
        CLOG_INFO("listener stop");
        mListener->Stop();
        CLOG_INFO("listener stopped");
    }

private:
    Listener::Uptr mListener;
};

} // namespace

TEST(IpcUdsShmSCT, CT1)
{
    const auto expectedRetCode = IPCReturnCode::NO_ERROR;
    const auto expectedCtxId = CtxID::MacCtx;
    const auto expectedProviderId = crypto_providers::WOLFCRYPT_PROVIDER;
    const auto expectedReqId = ReqID::SetKey;
    const auto expectedAlgId = 1;

    std::uint64_t serverSideConnectionId{0};

    Server s{[&](Connection::Uptr conn) {
        while (true)
        {
            IPCRequest req;
            size_t reqSize = sizeof(req);
            if (!conn->Recv(&req, reqSize))
            {
                break;
            }

            ASSERT_EQ(req.reqId, expectedReqId);

            ASSERT_NE(conn->GetTargetMem(), nullptr);
            ASSERT_EQ(conn->GetCtxId(), expectedCtxId);
            ASSERT_EQ(conn->GetServiceProvider(), expectedProviderId);
            ASSERT_EQ(conn->GetAlgId(), expectedAlgId);

            serverSideConnectionId = conn->GetConnectionID();

            IPCResponse rsp{expectedRetCode};
            conn->Send(&rsp, sizeof(rsp));
        }
    }};

    auto conn = Connect(expectedCtxId, expectedProviderId, expectedAlgId);
    ASSERT_NE(conn, nullptr);

    IPCRequest req{expectedReqId};
    ASSERT_TRUE(conn->Send(&req, sizeof(req)));

    IPCResponse rsp;
    size_t rspSize = sizeof(rsp);
    ASSERT_TRUE(conn->Recv(&rsp, rspSize));

    ASSERT_NE(conn->GetTargetMem(), nullptr);
    ASSERT_EQ(conn->GetCtxId(), expectedCtxId);
    ASSERT_EQ(conn->GetServiceProvider(), expectedProviderId);
    ASSERT_EQ(conn->GetAlgId(), expectedAlgId);

    ASSERT_EQ(conn->GetConnectionID(), serverSideConnectionId);

    ASSERT_EQ(rsp.returnCode, expectedRetCode);
}

TEST(IpcUdsShmSCT, CT2)
{
    ASSERT_EQ(Connect(CtxID::MacCtx, crypto_providers::WOLFCRYPT_PROVIDER), nullptr);
}

TEST(IpcUdsShmSCT, CT3)
{
    constexpr auto expectedReqId{ReqID::Encrypt};
    constexpr auto expectedCtxId{CtxID::AuthCipherCtx};
    constexpr auto expectedAlgId{1};
    constexpr auto expectedProviderId{crypto_providers::WOLFCRYPT_PROVIDER};
    constexpr auto expectedRetCode{IPCReturnCode::NO_ERROR};

    Server s{[&](Connection::Uptr conn) {
        CLOG_INFO("handler thread started for %lu", conn->GetConnectionID());
        while (true)
        {
            IPCRequest req;
            size_t reqSize = sizeof(req);
            if (!conn->Recv(&req, reqSize))
            {
                break;
            }

            ASSERT_EQ(req.reqId, expectedReqId);

            ASSERT_NE(conn->GetTargetMem(), nullptr);
            ASSERT_EQ(conn->GetCtxId(), expectedCtxId);
            ASSERT_EQ(conn->GetServiceProvider(), expectedProviderId);
            ASSERT_EQ(conn->GetAlgId(), expectedAlgId);

            IPCResponse rsp{expectedRetCode};
            conn->Send(&rsp, sizeof(rsp));
        }
    }};

    constexpr size_t nclients{5};

    std::vector<Connection::Uptr> conns;
    for (size_t i = 0; i < nclients; ++i)
    {
        auto conn = Connect(expectedCtxId, expectedProviderId, expectedAlgId);
        ASSERT_NE(conn, nullptr);

        conns.emplace_back(std::move(conn));
    }

    std::vector<std::thread> clients;
    for (size_t i = 0; i < nclients; ++i)
    {
        const auto& conn = conns[i];

        clients.emplace_back(std::thread{[&]() {
            IPCRequest req{expectedReqId};
            ASSERT_TRUE(conn->Send(&req, sizeof(req)));

            IPCResponse rsp;
            size_t rspSize = sizeof(rsp);
            ASSERT_TRUE(conn->Recv(&rsp, rspSize));

            ASSERT_NE(conn->GetTargetMem(), nullptr);
            ASSERT_EQ(conn->GetCtxId(), expectedCtxId);
            ASSERT_EQ(conn->GetServiceProvider(), expectedProviderId);
            ASSERT_EQ(conn->GetAlgId(), expectedAlgId);

            ASSERT_EQ(rsp.returnCode, expectedRetCode);
        }});
    }

    for (auto& t: clients)
    {
        t.join();
    }
}
