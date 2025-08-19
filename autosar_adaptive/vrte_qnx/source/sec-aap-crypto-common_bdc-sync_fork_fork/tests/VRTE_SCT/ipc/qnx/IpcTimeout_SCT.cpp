// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ListenerFactory.hpp"

#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace sct
{

namespace
{

class Server
{
public:
    Server(InitHandler initHandler, ConnectionHandler connHandler)
    {
        LOG_INFO << "listen";
        mListener = Listen();

        LOG_INFO << "listener start";
        mListener->Start(initHandler, connHandler);
        LOG_INFO << "listener started";
    }

    ~Server()
    {
        LOG_INFO << "listener stop";
        mListener->Stop();
        LOG_INFO << "listener stopped";
    }

private:
    Listener::Uptr mListener;
};

auto HappyInitHandler(const Connection& conn) -> CryptoErrc
{
    return CryptoErrc::kNoError;
}

} // namespace

TEST(IpcUdsShmTimeoutSCT, CT1)
{
    constexpr auto timeout = 2000U; // 2s

    Server s{HappyInitHandler, [&](Connection::Uptr conn) {
                 while (true)
                 {
                     IPCRequest req;
                     size_t reqSize = sizeof(req);
                     if (!conn->Recv(&req, reqSize))
                     {
                         break;
                     }

                     // sleep more than timeout
                     std::this_thread::sleep_for(std::chrono::milliseconds{2 * timeout});

                     IPCResponse rsp{IPCReturnCode::NO_ERROR};
                     conn->Send(&rsp, sizeof(rsp));
                 }
             }};

    auto connRes =
        Connect(CtxID::AuthCipherCtx, crypto_providers::DEFAULT_PROVIDER, kAlgIdUndefined, timeout);
    ASSERT_TRUE(connRes) << connRes.Error().Message();

    auto conn = std::move(connRes).Value();

    IPCRequest req{ReqID::SetKey};
    ASSERT_TRUE(conn->Send(&req, sizeof(req)));

    IPCResponse rsp{};
    size_t rspSize = sizeof(rsp);
    ASSERT_FALSE(conn->Recv(&rsp, rspSize));
}

} // namespace sct
} // namespace ipc
} // namespace crypto
} // namespace ara
