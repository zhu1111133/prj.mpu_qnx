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

        ON_CALL(*this, Init).WillByDefault(Return(true));
    }

    ~MockConnectionClient()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(bool, Init, (), ());
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
