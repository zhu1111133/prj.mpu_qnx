/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "ListenerFactory.hpp"
#include "MockListenerImpl.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{
using namespace ::testing;

class IpcListenerFactory : public ::testing::Test
{
protected:
    NiceMock<udsshm::ut::MockListenerImpl> mListener;
};

TEST_F(IpcListenerFactory, UdsShmOk)
{
    auto ptr = ipc::Listen(ListenerType::E_UDS_SHM);
    ASSERT_TRUE(ptr);
}

TEST_F(IpcListenerFactory, UdsShmInitFails)
{
    EXPECT_CALL(mListener, Init).WillOnce(Return(false));
    auto ptr = ipc::Listen(ListenerType::E_UDS_SHM);
    ASSERT_FALSE(ptr);
}

TEST_F(IpcListenerFactory, AraCom)
{
    auto ptr = ipc::Listen(ListenerType::E_ARA_COM);
    ASSERT_FALSE(ptr);
}

TEST_F(IpcListenerFactory, InvalidListener)
{
    auto ptr = ipc::Listen(ListenerType::E_INVALID_LISTENER);
    ASSERT_FALSE(ptr);
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
