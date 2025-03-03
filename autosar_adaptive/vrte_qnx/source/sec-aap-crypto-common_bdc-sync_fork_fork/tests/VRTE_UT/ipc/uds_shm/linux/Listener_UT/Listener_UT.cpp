/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ListenerImpl.hpp"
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

class IpcUdsShmListener : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
};

TEST_F(IpcUdsShmListener, Init_createSocket_Ok)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Pipe).WillRepeatedly(Invoke([](int pipedes[2]) -> int {
        pipedes[0] = 23;
        pipedes[1] = 24;
        return 0;
    }));

    ASSERT_TRUE(obj.Init());
}

TEST_F(IpcUdsShmListener, Init_createSocket_Deinit_Ok)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Pipe).WillRepeatedly(Invoke([](int pipedes[2]) -> int {
        pipedes[0] = 23;
        pipedes[1] = 24;
        return 0;
    }));

    ASSERT_TRUE(obj.Init());

    ASSERT_TRUE(obj.Deinit());
}

TEST_F(IpcUdsShmListener, Init_Pipe_Fails)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Pipe).WillOnce(Return(-1));

    ASSERT_FALSE(obj.Init());
}

TEST_F(IpcUdsShmListener, Init_Socket_Fails)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Socket).WillOnce(Return(-1));

    ASSERT_FALSE(obj.Init());
}

TEST_F(IpcUdsShmListener, Init_Bind_Fails)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Bind).WillOnce(Return(-1));

    ASSERT_FALSE(obj.Init());
}

TEST_F(IpcUdsShmListener, Init_Listen_Fails)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Listen).WillOnce(Return(-1));

    ASSERT_FALSE(obj.Init());
}

TEST_F(IpcUdsShmListener, Stop_Write)
{
    ListenerImpl obj{mSys,mAcl};

    obj.Start(nullptr, nullptr);
    obj.Stop();
}

TEST_F(IpcUdsShmListener, Stop_Write_Fails)
{
    ListenerImpl obj{mSys,mAcl};

    EXPECT_CALL(mSys, Write).WillOnce(Return(-1));

    obj.Start(nullptr, nullptr);
    obj.Stop();
}

TEST_F(IpcUdsShmListener, StopWithoutStart)
{
    ListenerImpl l{mSys, mAcl};

    ASSERT_TRUE(l.Init());
    l.Stop();
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
