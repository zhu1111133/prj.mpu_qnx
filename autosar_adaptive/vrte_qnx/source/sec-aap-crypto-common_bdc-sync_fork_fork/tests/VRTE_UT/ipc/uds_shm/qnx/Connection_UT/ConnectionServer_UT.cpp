/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "ConnectionServer.hpp"
#include "Message.hpp"
#include "MockShm.hpp"
#include "MockSyscallerQnx.hpp"
#include "MockAcl.hpp"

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

class IpcUdsShmConnectionServer : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
    NiceMock<shm::ut::MockShm> mShm;
};

TEST_F(IpcUdsShmConnectionServer, Ok)
{
    constexpr auto connectionId{1};

    IPCHandshakeRequest handshakeReq{
        .ctxId = CtxID::AuthCipherCtx,
        .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
        .algId = 1,
    };

    PeerCredentials cred{.Uid = 1000};

    ConnectionServer c{mSys, mAcl, 1, 2, connectionId, handshakeReq, cred};

    ASSERT_TRUE(c.Init());

    ASSERT_EQ(c.GetCtxId(), handshakeReq.ctxId);
    ASSERT_EQ(c.GetServiceProvider(), handshakeReq.serviceProvider);
    ASSERT_EQ(c.GetConnectionID(), connectionId);
    ASSERT_EQ(c.GetAlgId(), handshakeReq.algId);
    ASSERT_NE(c.GetTargetMem(), nullptr);

    PeerCredentials actualCred;
    ASSERT_TRUE(c.GetPeerCredentials(actualCred));
    ASSERT_EQ(actualCred.Uid, cred.Uid);
}

TEST_F(IpcUdsShmConnectionServer, InitFails)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    EXPECT_CALL(mShm, Create).WillOnce(Return(std::pair<udsshm::shm::Shm, bool>{{}, false}));
    ASSERT_FALSE(c.Init());
}

TEST_F(IpcUdsShmConnectionServer, DeinitFails)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    EXPECT_CALL(mShm, Destroy).WillRepeatedly(Return(false));
    ASSERT_FALSE(c.Deinit());
}

TEST_F(IpcUdsShmConnectionServer, SendFails)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    ASSERT_FALSE(c.Send(nullptr, 0));

    IPCResponse rsp;
    ASSERT_FALSE(c.Send(&rsp, 2 * sizeof(rsp)));

    EXPECT_CALL(mSys, MsgReply).WillOnce(Return(-1));
    ASSERT_FALSE(c.Send(&rsp, sizeof(rsp)));
}

TEST_F(IpcUdsShmConnectionServer, SendOk)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    IPCResponse rsp;
    ASSERT_TRUE(c.Send(&rsp, sizeof(rsp)));
}

TEST_F(IpcUdsShmConnectionServer, RecvBufferErrors)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    size_t bufSize = 0;
    ASSERT_FALSE(c.Recv(nullptr, bufSize));

    IPCResponse rsp;
    bufSize = 0;
    ASSERT_FALSE(c.Recv(&rsp, bufSize));
}

TEST_F(IpcUdsShmConnectionServer, RecvHandleError)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 1000},
    };

    IPCResponse rsp;
    auto bufSize = sizeof(rsp);

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Return(-1));

    errno = ESRCH;
    ASSERT_FALSE(c.Recv(&rsp, bufSize));

    errno = ENOMEM;
    ASSERT_FALSE(c.Recv(&rsp, bufSize));
}

TEST_F(IpcUdsShmConnectionServer, RecvHandlePulse)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 3},
    };

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        Message<IPCRequest> req;
        if (callCount == 1)
        {
            req.pulse.code = _PULSE_CODE_UNBLOCK;
        }
        else
        {
            req.pulse.code = _PULSE_CODE_DISCONNECT;
        }
        memcpy(msg, &req, sizeof(req));
        return 0;
    };

    int connectionCount = 0;
    const auto connClientInfo = 
        [&connectionCount](int scoid, struct _client_info* clientInfo, int ngroups) -> int {
        ++connectionCount;
        if (connectionCount == 1)
        {   
            clientInfo->cred.euid = 3;
            return 1;
        }

        return -1;
           
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ConnectClientInfo).WillRepeatedly(Invoke(connClientInfo));

    IPCResponse rsp;
    auto bufSize = sizeof(rsp);
    ASSERT_FALSE(c.Recv(&rsp, bufSize));
}

TEST_F(IpcUdsShmConnectionServer, RecvHandleMessage)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 3},
    };

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        Message<IPCRequest> req;
        if (callCount == 1)
        {
            req.pulse.type = _IO_BASE + 1;
        }
        else
        {
            req.pulse.type = _IO_MAX + 1;
        }
        memcpy(msg, &req, sizeof(req));
        return 1;
    };

    int connectionCount = 0;
    const auto connClientInfo = 
        [&connectionCount](int scoid, struct _client_info* clientInfo, int ngroups) -> int {
        ++connectionCount;
        if (connectionCount == 1)
        {   
            clientInfo->cred.euid = 3;
            return 1;
        }

        if (connectionCount == 2)
        {   
            clientInfo->cred.euid = 3;
            return 1;
        }

        return -1;
           
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ConnectClientInfo).WillRepeatedly(Invoke(connClientInfo));

    IPCResponse rsp;
    auto bufSize = sizeof(rsp);
    ASSERT_TRUE(c.Recv(&rsp, bufSize));
}


TEST_F(IpcUdsShmConnectionServer, RecvHandleMessageDifferentId)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 9},
    };

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        Message<IPCRequest> req;
        if (callCount == 1)
        {
            req.pulse.type = _IO_BASE + 1;
        }
        else
        {
            req.pulse.type = _IO_MAX + 1;
        }
        memcpy(msg, &req, sizeof(req));
        return 1;
    };

    int connectionCount = 0;
      const auto connClientInfo = 
        [&connectionCount](int scoid, struct _client_info* clientInfo, int ngroups) -> int {
        ++connectionCount;
        if (connectionCount == 1)
        {   
            clientInfo->cred.euid = 3;
            return 1;
        }

        if (connectionCount == 2)
        {   
            clientInfo->cred.euid = 9;
            return 1;
        }
        return -1;
           
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ConnectClientInfo).WillRepeatedly(Invoke(connClientInfo));

    IPCResponse rsp;
    auto bufSize = sizeof(rsp);

    errno = ENOSYS;
    ASSERT_TRUE(c.Recv(&rsp, bufSize));
}


TEST_F(IpcUdsShmConnectionServer, RecvHandleMessageConnectClientInfoFails)
{
    ConnectionServer c{
        mSys,
        mAcl,
        1,
        2,
        3,
        IPCHandshakeRequest{
            .ctxId = CtxID::AuthCipherCtx,
            .serviceProvider = crypto_providers::PROVIDER_NOT_DEFINED,
            .algId = 1,
        },
        PeerCredentials{.Uid = 9},
    };

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        Message<IPCRequest> req;
        if (callCount == 1)
        {
            req.pulse.type = _IO_BASE + 1;
        }
        else
        {
            req.pulse.type = _IO_MAX + 1;
        }
        memcpy(msg, &req, sizeof(req));
        return 1;
    };
    int connectionCount = 0;
      const auto connClientInfo = 
        [&connectionCount](int scoid, struct _client_info* clientInfo, int ngroups) -> int {
        ++connectionCount;
        if (connectionCount == 1)
        {   
            clientInfo->cred.euid = 9;
            return -1;
        }

        if (connectionCount == 2)
        {   
            clientInfo->cred.euid = 9;
            return 1;
        }
        return -1;
           
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ConnectClientInfo).WillRepeatedly(Invoke(connClientInfo));

    IPCResponse rsp;
    auto bufSize = sizeof(rsp);

    errno = ENOSYS;
    ASSERT_TRUE(c.Recv(&rsp, bufSize));
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
