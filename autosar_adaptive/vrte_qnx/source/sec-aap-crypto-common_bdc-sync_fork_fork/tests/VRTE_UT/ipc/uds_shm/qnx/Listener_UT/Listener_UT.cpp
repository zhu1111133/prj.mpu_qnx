/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gmock/gmock.h>

#include "ListenerImpl.hpp"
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

using namespace ::testing;

class IpcUdsShmListener : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
};

TEST_F(IpcUdsShmListener, Ok)
{
    ListenerImpl l{mSys,mAcl};

    ASSERT_TRUE(l.Init());
    l.Start(nullptr, nullptr);
    l.Stop();
}

TEST_F(IpcUdsShmListener, StopWithoutStart)
{
    ListenerImpl l{mSys,mAcl};

    ASSERT_TRUE(l.Init());
    l.Stop();
}

TEST_F(IpcUdsShmListener, InitCreateChannelFails)
{
    ListenerImpl l{mSys,mAcl};

    EXPECT_CALL(mSys, name_attach).WillOnce(Return(nullptr));
    ASSERT_FALSE(l.Init());
}

TEST_F(IpcUdsShmListener, InitConnectAttachFails)
{
    ListenerImpl l{mSys,mAcl};

    EXPECT_CALL(mSys, ConnectAttach).WillOnce(Return(-1));
    ASSERT_FALSE(l.Init());
}

TEST_F(IpcUdsShmListener, DeinitWithoutInit)
{
    ListenerImpl l{mSys,mAcl};

    ASSERT_TRUE(l.Deinit());
}

TEST_F(IpcUdsShmListener, DeinitConnectDetachFails)
{
    ListenerImpl l{mSys,mAcl};

    ASSERT_TRUE(l.Init());

    EXPECT_CALL(mSys, ConnectDetach).WillOnce(Return(-1));
    ASSERT_TRUE(l.Deinit());
}

TEST_F(IpcUdsShmListener, DeinitNameDetachFails)
{
    ListenerImpl l{mSys,mAcl};

    ASSERT_TRUE(l.Init());

    EXPECT_CALL(mSys, name_detach).WillOnce(Return(-1));
    ASSERT_TRUE(l.Deinit());
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
