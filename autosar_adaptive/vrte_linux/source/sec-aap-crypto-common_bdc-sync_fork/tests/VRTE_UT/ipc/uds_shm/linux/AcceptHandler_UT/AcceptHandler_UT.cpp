#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "AcceptHandler.hpp"
#include "MockConnectionServer.hpp"
#include "MockPollEventList.hpp"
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

namespace
{

void ConnCallback(Connection::Uptr c)
{
}

} // namespace

class IpcUdsShmAcceptHandler : public Test
{
protected:
    void SetUp() override
    {
        mEvents.events.clear();

        // add 2 elements for exit and listen fds, see AcceptHandler::Run
        mEvents.events.push_back({});
        mEvents.events.push_back({});
    }

    NiceMock<MockSyscallerLinux> mSys;
    NiceMock<MockPollEventList> mEvents;
    NiceMock<MockConnectionServer> mConn;
};

TEST_F(IpcUdsShmAcceptHandler, Run_ExitRequested)
{
    AcceptHandler a{mSys};

    // set poll event to POLLIN to signal activity on exit fd
    mEvents[0].revents = POLLIN;

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, Run_PollFails)
{
    AcceptHandler a{mSys};

    EXPECT_CALL(mSys, Poll).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, handleConnection_AcceptFails)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // new connection
    mEvents[1].revents = POLLIN;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    EXPECT_CALL(mSys, Accept).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, handleConnection_CannotCreateClientExitFds)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // new connection
    mEvents[1].revents = POLLIN;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    EXPECT_CALL(mSys, Socketpair).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, handleConnection_ConnectionInitFails)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // new connection
    mEvents[1].revents = POLLIN;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    EXPECT_CALL(mConn, Init).WillOnce(Return(false));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, handleConnection_FailToSendHandshakeResponse)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // new connection
    mEvents[1].revents = POLLIN;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    EXPECT_CALL(mSys, Send).WillOnce(Return(-1)).WillRepeatedly(Return(0));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, handleConnection_Success)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // new connection
    mEvents[1].revents = POLLIN;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, Run_ClientExit_WrongEvent)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;
    mEvents[1].revents = 0;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    // add client fd with wrong event
    mEvents.events.push_back({});
    mEvents[2].revents = POLLOUT;

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, Run_ClientExit_RecvFails)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;
    mEvents[1].revents = 0;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    // add client fd
    mEvents.events.push_back({});
    mEvents[2].revents = POLLIN;
    mEvents[2].fd = -1;

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

TEST_F(IpcUdsShmAcceptHandler, Run_ClientExit_Success)
{
    AcceptHandler a{mSys};

    mEvents[0].revents = 0;

    // first poll ok, second fails to break loop
    EXPECT_CALL(mSys, Poll).WillOnce(Return(0)).WillOnce(Return(-1));

    // new connection
    mEvents[1].revents = POLLIN;

    const int exitFd = 42;
    EXPECT_CALL(mSys, Socketpair)
        .WillOnce(Invoke([](int domain, int type, int protocol, int fds[2]) -> int {
            fds[0] = exitFd;
            return 0;
        }));

    // add client fd
    mEvents.events.push_back({});
    mEvents[2].revents = POLLIN;
    mEvents[2].fd = exitFd;

    EXPECT_CALL(mSys, Recv).WillOnce(Return(-1));

    a.Run(-1, -1, ConnCallback);
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
