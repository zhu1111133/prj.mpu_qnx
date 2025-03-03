/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include <array>
#include <cstring>

#include "ConnectionId.hpp"
#include "ConnectionServer.hpp"
#include "MockPollEventList.hpp"
#include "MockShm.hpp"
#include "MockSyscallerLinux.hpp"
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
using namespace ::testing;


class IpcUdsShmConnectionServer : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
    NiceMock<shm::ut::MockShm> mShm;
    NiceMock<MockPollEventList> mEvents;
};

TEST_F(IpcUdsShmConnectionServer, Ok)
{
    ConnectionServer c{mSys, mAcl, -1, 0, -1};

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
    ConnectionServer c{mSys, mAcl, -1, 0, -1};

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
    ConnectionServer c{mSys, mAcl, -1, 0, -1};

    EXPECT_CALL(mShm, Destroy).WillRepeatedly(Return(false));
    ASSERT_FALSE(c.Deinit());
}

TEST_F(IpcUdsShmConnectionServer, ExitNotificationFails)
{
    ConnectionServer c{mSys, mAcl, -1, 0, -1};

    EXPECT_CALL(mSys, Send).WillRepeatedly(Return(-1));
}

TEST_F(IpcUdsShmConnectionServer, RecvFails)
{
    ConnectionServer c{mSys, mAcl, -1, 0, -1};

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
