/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "AcceptHandler.hpp"
#include "MockConnectionServer.hpp"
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

namespace
{

CryptoErrc InitCallback(const Connection& c)
{
    return CryptoErrc::kNoError;
}

} // namespace

class IpcUdsShmAcceptHandler : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
    NiceMock<MockConnectionServer> mConn;
};

TEST_F(IpcUdsShmAcceptHandler, HandleError)
{
    AcceptHandler a{mSys, mAcl};

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Return(-1));

    errno = ESRCH;
    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});

    errno = ENOMEM;
    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandlePulse)
{
    AcceptHandler a{mSys, mAcl};

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1)
        {
            Message<IPCHandshakeRequest> req;
            req.pulse.code = _PULSE_CODE_DISCONNECT;
            memcpy(msg, &req, sizeof(req));
            return 0;
        }
        if (callCount == 2)
        {
            Message<IPCHandshakeRequest> req;
            req.pulse.code = _PULSE_CODE_UNBLOCK;
            memcpy(msg, &req, sizeof(req));
            return 0;
        }
        return -1;
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandleMessageIOConnectAndSystemMessages)
{
    AcceptHandler a{mSys, mAcl};

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1)
        {
            Message<IPCHandshakeRequest> req;
            req.pulse.type = _IO_BASE + 1;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        if (callCount == 2)
        {
            Message<IPCHandshakeRequest> req;
            req.pulse.type = _IO_MAX + 1;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        if (callCount == 3)
        {
            Message<IPCHandshakeRequest> req;
            req.pulse.type = _IO_CONNECT;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        return -1;
    };

    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandleMessage)
{
    AcceptHandler a{mSys, mAcl};

    constexpr int invalidChannelId = 0;
    constexpr int validChannelId = invalidChannelId + 1;

    int channelIdCounter = validChannelId;
    const auto channelCreateMock = [&channelIdCounter](unsigned flags) -> int {
        return channelIdCounter++;
    };
    EXPECT_CALL(mSys, ChannelCreate).WillRepeatedly(Invoke(channelCreateMock));

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1 || callCount == 2)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kHandshake;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        if (callCount == 3)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kConnClosed;
            req.payload.algId = invalidChannelId;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        if (callCount == 4)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kConnClosed;
            req.payload.algId = validChannelId;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        return -1;
    };
    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandleHandshakeMessageChannelCreateFails)
{
    AcceptHandler a{mSys, mAcl};

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kHandshake;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        return -1;
    };
    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ChannelCreate).WillOnce(Return(-1));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandleHandshakeMessageConnectClientInfoFails)
{
    AcceptHandler a{mSys, mAcl};

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kHandshake;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        return -1;
    };
    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mSys, ConnectClientInfo).WillOnce(Return(-1));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

TEST_F(IpcUdsShmAcceptHandler, HandleHandshakeMessageConnectionServerInitFails)
{
    AcceptHandler a{mSys, mAcl};

    int callCount = 0;
    const auto msgReceiveMock =
        [&callCount](int chid, void* msg, size_t bytes, struct _msg_info* info) -> int {
        ++callCount;
        if (callCount == 1)
        {
            Message<IPCHandshakeRequest> req;
            req.type = MessageType::kHandshake;
            memcpy(msg, &req, sizeof(req));
            return 1;
        }
        return -1;
    };
    EXPECT_CALL(mSys, MsgReceive).WillRepeatedly(Invoke(msgReceiveMock));

    EXPECT_CALL(mConn, Init)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));

    a.Run(1, 2, InitCallback, [](Connection::Uptr) {});
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
