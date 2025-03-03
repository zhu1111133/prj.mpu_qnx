/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef UT_IPC_CONNECTIONFCATORY_UT_MOCKS_MOCKCONNECTIONCLIENT_HPP
#define UT_IPC_CONNECTIONFCATORY_UT_MOCKS_MOCKCONNECTIONCLIENT_HPP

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

class MockConnectionClient
{
public:
    static MockConnectionClient* mPtr;

    MockConnectionClient()
    {
        mPtr = this;
    }

    ~MockConnectionClient()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(core::Result<void>, Init, (), ());
};

extern bool mockConnectionClientNewOperatorWillReturnNull;

// Declare an object of this type to make ConnectClient::new return nullptr
struct MockConnectionClientNewOperatorWillReturnNull
{
    MockConnectionClientNewOperatorWillReturnNull()
    {
        mockConnectionClientNewOperatorWillReturnNull = true;
    }
    ~MockConnectionClientNewOperatorWillReturnNull()
    {
        mockConnectionClientNewOperatorWillReturnNull = false;
    }
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
