/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "ConnectionClient.hpp"
#include "MockAcl.hpp"
#include "MockShm.hpp"
#include "MockSyscallerQnx.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{

class IpcUdsShmConnectionClient : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
    NiceMock<shm::ut::MockShm> mShm;
};

TEST_F(IpcUdsShmConnectionClient, Ok)
{
    constexpr auto ctxId{CtxID::AuthCipherCtx};
    constexpr auto providerId{crypto_providers::PROVIDER_NOT_DEFINED};
    constexpr auto algId{1};

    auto c = std::make_unique<ConnectionClient>(mSys, mAcl, ctxId, providerId, algId);

    ASSERT_TRUE(c->Init());

    ASSERT_EQ(c->GetCtxId(), ctxId);
    ASSERT_EQ(c->GetServiceProvider(), providerId);
    ASSERT_EQ(c->GetConnectionID(), 0);
    ASSERT_EQ(c->GetAlgId(), algId);
    ASSERT_NE(c->GetTargetMem(), nullptr);

    PeerCredentials cred;
    ASSERT_FALSE(c->GetPeerCredentials(cred));

    IPCRequest req;
    ASSERT_TRUE(c->Send(&req, sizeof(req)));

    IPCResponse rsp;
    auto rspSize = sizeof(rsp);
    ASSERT_TRUE(c->Recv(&rsp, rspSize));
}

TEST_F(IpcUdsShmConnectionClient, DeinitFails)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    ASSERT_TRUE(c.Deinit());

    ASSERT_TRUE(c.Init());
    EXPECT_CALL(mSys, ConnectDetach).WillOnce(Return(-1));
    ASSERT_TRUE(c.Deinit());

    EXPECT_CALL(mSys, ConnectDetach).WillOnce(Return(0));

    ASSERT_TRUE(c.Init());
    EXPECT_CALL(mShm, Close).WillOnce(Return(false));
    ASSERT_FALSE(c.Deinit());
}

TEST_F(IpcUdsShmConnectionClient, SendBufferErrors)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    ASSERT_FALSE(c.Send(nullptr, 0));

    IPCRequest req;
    ASSERT_FALSE(c.Send(&req, 2 * sizeof(req)));
}

TEST_F(IpcUdsShmConnectionClient, RecvBufferErrors)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    size_t bufSize = 0;
    ASSERT_FALSE(c.Recv(nullptr, bufSize));

    IPCResponse rsp;

    bufSize = 0;
    ASSERT_FALSE(c.Recv(&rsp, bufSize));
}

TEST_F(IpcUdsShmConnectionClient, RecvMsgSendFails)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    EXPECT_CALL(mSys, MsgSend).WillOnce(Return(-1));

    IPCResponse rsp;
    size_t rspSize = sizeof(rspSize);
    ASSERT_FALSE(c.Recv(&rsp, rspSize));
}

TEST_F(IpcUdsShmConnectionClient, RecvTimerTimeoutFails)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    EXPECT_CALL(mSys, TimerTimeout).WillOnce(Return(-1));

    IPCResponse rsp;
    size_t rspSize = sizeof(rspSize);
    ASSERT_FALSE(c.Recv(&rsp, rspSize));
}

TEST_F(IpcUdsShmConnectionClient, PerformHandshakeFails)
{
    ConnectionClient c{
        mSys,
        mAcl,
        CtxID::AuthCipherCtx,
        crypto_providers::PROVIDER_NOT_DEFINED,
        1,
    };

    EXPECT_CALL(mSys, name_open).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());
    EXPECT_CALL(mSys, name_open).WillRepeatedly(Return(0));

    EXPECT_CALL(mSys, MsgSend).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());
    EXPECT_CALL(mSys, MsgSend).WillRepeatedly(Return(0));

    EXPECT_CALL(mShm, Open).WillOnce(Return(std::pair<udsshm::shm::Shm, bool>{{}, false}));
    ASSERT_FALSE(c.Init());
    EXPECT_CALL(mShm, Open)
        .WillRepeatedly(Return(std::pair<udsshm::shm::Shm, bool>{mShm.shm, true}));

    EXPECT_CALL(mSys, name_close).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());
    EXPECT_CALL(mSys, name_close).WillRepeatedly(Return(0));

    EXPECT_CALL(mSys, ConnectAttach).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());
    EXPECT_CALL(mSys, ConnectAttach).WillRepeatedly(Return(0));

    EXPECT_CALL(mSys, MsgSend)
        .WillOnce(Invoke(
            [](int coid, const void* smsg, size_t sbytes, void* rmsg, size_t rbytes) -> long {
                Message<HandshakeResponse> rsp{};
                rsp.payload.base.returnCode = IPCReturnCode::SERVER_CONN_INIT_FAILED;
                memcpy(rmsg, &rsp, sizeof(rsp));
                return 0;
            }));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, MsgSend)
        .WillOnce(Invoke(
            [](int coid, const void* smsg, size_t sbytes, void* rmsg, size_t rbytes) -> long {
                Message<HandshakeResponse> rsp{};
                rsp.payload.base.error = CryptoErrc::kInvalidInputSize;
                memcpy(rmsg, &rsp, sizeof(rsp));
                return 0;
            }));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, MsgSend).WillRepeatedly(Return(0));
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
