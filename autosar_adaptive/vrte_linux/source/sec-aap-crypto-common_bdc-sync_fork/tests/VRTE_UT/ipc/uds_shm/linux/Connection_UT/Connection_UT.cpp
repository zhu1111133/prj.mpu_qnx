#include <gtest/gtest.h>

#include <array>
#include <cstring>

#include "ConnectionClient.hpp"
#include "ConnectionId.hpp"
#include "ConnectionServer.hpp"
#include "MockPollEventList.hpp"
#include "MockShm.hpp"
#include "MockSyscallerLinux.hpp"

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
using namespace ::testing;

class IpcUdsShmConnectionClient : public ::testing::Test
{
protected:
    NiceMock<MockSyscallerLinux> mSys;
    NiceMock<shm::ut::MockShm> mShm;
    NiceMock<MockPollEventList> mEvents;
};

TEST_F(IpcUdsShmConnectionClient, Ok)
{
    const auto ctxId = CtxID::StreamCipherCtx;
    const auto serviceProvider = crypto_providers::WOLFCRYPT_PROVIDER;
    const auto connectionId = 42;

    ConnectionClient c{mSys, ctxId, serviceProvider, kAlgIdUndefined};

    EXPECT_CALL(mSys, Recv)
        .WillRepeatedly(Invoke([](int, void* buf, size_t n, int flags) -> ssize_t {
            IPCHandshakeResponse r;
            r.connectionId = connectionId;
            memcpy(buf, &r, sizeof(r));
            return sizeof(r);
        }));

    ASSERT_TRUE(c.Init());

    ASSERT_EQ(c.GetConnectionID(), connectionId);
    ASSERT_EQ(c.GetCtxId(), ctxId);
    ASSERT_EQ(c.GetServiceProvider(), serviceProvider);
    ASSERT_NE(c.GetTargetMem(), nullptr);

    PeerCredentials cred{};
    ASSERT_TRUE(c.GetPeerCredentials(cred));

    std::array<uint8_t, 32> bytes{0};

    ASSERT_TRUE(c.Send(bytes.data(), bytes.size()));

    size_t outSize = bytes.size();
    ASSERT_TRUE(c.Recv(bytes.data(), outSize));
}

TEST_F(IpcUdsShmConnectionClient, DeinitShmCloseFails)
{
    ConnectionClient c{mSys,
                       CtxID::StreamCipherCtx,
                       crypto_providers::WOLFCRYPT_PROVIDER,
                       kAlgIdUndefined};

    EXPECT_CALL(mShm, Close).WillRepeatedly(Return(false));
    ASSERT_FALSE(c.Deinit());
}

TEST_F(IpcUdsShmConnectionClient, InitFails)
{
    ConnectionClient c{mSys,
                       CtxID::StreamCipherCtx,
                       crypto_providers::WOLFCRYPT_PROVIDER,
                       kAlgIdUndefined};

    EXPECT_CALL(mSys, Socket).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Socket).WillRepeatedly(Return(0));

    EXPECT_CALL(mSys, Connect).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Connect).WillRepeatedly(Return(0));

    EXPECT_CALL(mSys, Send).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Send).WillRepeatedly(Return(42));

    EXPECT_CALL(mSys, Recv).WillOnce(Return(0));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Recv)
        .WillRepeatedly(Invoke([](int, void* buf, size_t n, int flags) -> ssize_t {
            IPCHandshakeResponse r;
            r.connectionId = 42;
            memcpy(buf, &r, sizeof(r));
            return sizeof(r);
        }));

    EXPECT_CALL(mShm, Open).WillOnce(Return(std::pair<udsshm::shm::Shm, bool>{{}, false}));
    ASSERT_FALSE(c.Init());
}

TEST_F(IpcUdsShmConnectionClient, SendFails)
{
    ConnectionClient c{mSys, CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER};

    std::array<uint8_t, 32> bytes{0};

    EXPECT_CALL(mSys, Send).WillOnce(Return(-1));
    ASSERT_FALSE(c.Send(bytes.data(), bytes.size()));
}

TEST_F(IpcUdsShmConnectionClient, RecvFails)
{
    ConnectionClient c{mSys, CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER};

    std::array<uint8_t, 32> bytes{0};

    size_t outSize = bytes.size();

    EXPECT_CALL(mSys, Recv).WillOnce(Return(0));
    ASSERT_FALSE(c.Recv(bytes.data(), outSize));

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));
    ASSERT_FALSE(c.Recv(bytes.data(), outSize));
}

TEST_F(IpcUdsShmConnectionClient, GetAlgId)
{
    ConnectionClient c{mSys, CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER};
    ASSERT_EQ(c.GetAlgId(), kAlgIdUndefined);
}

class IpcUdsShmConnectionServer : public ::testing::Test
{
protected:
    NiceMock<MockSyscallerLinux> mSys;
    NiceMock<shm::ut::MockShm> mShm;
    NiceMock<MockPollEventList> mEvents;
};

TEST_F(IpcUdsShmConnectionServer, Ok)
{
    ConnectionServer c{mSys, -1, 0, -1};

    ASSERT_TRUE(c.Init());

    ASSERT_NE(c.GetTargetMem(), nullptr);

    PeerCredentials cred{};
    ASSERT_TRUE(c.GetPeerCredentials(cred));

    std::array<uint8_t, 32> bytes{0};

    ASSERT_TRUE(c.Send(bytes.data(), bytes.size()));

    size_t outSize = bytes.size();

    EXPECT_CALL(mSys, Poll)
        .WillRepeatedly(Invoke([](struct pollfd* fds, nfds_t nfds, int timeout) -> int {
            fds[0].revents = 0;
            return 0;
        }));

    ASSERT_TRUE(c.Recv(bytes.data(), outSize));
}

TEST_F(IpcUdsShmConnectionServer, InitFails)
{
    ConnectionServer c{mSys, -1, 0, -1};

    EXPECT_CALL(mSys, Recv).WillOnce(Return(0));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));
    ASSERT_FALSE(c.Init());

    EXPECT_CALL(mSys, Recv).WillRepeatedly(Return(42));

    EXPECT_CALL(mShm, Create).WillOnce(Return(std::pair<udsshm::shm::Shm, bool>{{}, false}));
    ASSERT_FALSE(c.Init());
}

TEST_F(IpcUdsShmConnectionServer, DeinitFails)
{
    ConnectionServer c{mSys, -1, 0, -1};

    EXPECT_CALL(mShm, Destroy).WillRepeatedly(Return(false));
    ASSERT_FALSE(c.Deinit());
}

TEST_F(IpcUdsShmConnectionServer, ExitNotificationFails)
{
    ConnectionServer c{mSys, -1, 0, -1};

    EXPECT_CALL(mSys, Send).WillRepeatedly(Return(-1));
}

TEST_F(IpcUdsShmConnectionServer, RecvFails)
{
    ConnectionServer c{mSys, -1, 0, -1};

    ASSERT_TRUE(c.Init());

    std::array<uint8_t, 32> bytes{0};
    size_t outSize = bytes.size();

    EXPECT_CALL(mSys, Poll).WillOnce(Return(-1));
    ASSERT_FALSE(c.Recv(bytes.data(), outSize));

    EXPECT_CALL(mSys, Poll)
        .WillRepeatedly(Invoke([](struct pollfd* fds, nfds_t nfds, int timeout) -> int {
            fds[0].revents = POLLIN;
            return 0;
        }));

    ASSERT_FALSE(c.Recv(bytes.data(), outSize));

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));
    ASSERT_FALSE(c.Recv(bytes.data(), outSize));
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
