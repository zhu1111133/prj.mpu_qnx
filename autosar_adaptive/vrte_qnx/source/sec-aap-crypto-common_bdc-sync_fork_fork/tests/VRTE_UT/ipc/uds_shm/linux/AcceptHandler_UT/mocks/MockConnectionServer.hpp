/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef UT_IPC_UDSSHM_ACCEPTHANDLER_UT_MOCKCONNECTIONSERVER_HPP
#define UT_IPC_UDSSHM_ACCEPTHANDLER_UT_MOCKCONNECTIONSERVER_HPP

#include <gmock/gmock.h>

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

class MockConnectionServer
{
public:
    static MockConnectionServer* mPtr;

    MockConnectionServer()
    {
        mPtr = this;

        ON_CALL(*this, Deinit).WillByDefault(Return(true));
        ON_CALL(*this, waitForIOEvent).WillByDefault(Return(true));
    }

    ~MockConnectionServer()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(core::Result<void>, Init, ());
    MOCK_METHOD(bool, Deinit, ());

    MOCK_METHOD(bool, waitForIOEvent, ());
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
