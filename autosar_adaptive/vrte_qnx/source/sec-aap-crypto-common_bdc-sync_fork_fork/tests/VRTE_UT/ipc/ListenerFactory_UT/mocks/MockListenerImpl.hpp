/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef UT_IPC_LISTENERFCATORY_UT_MOCKS_MOCKLISTENERIMPL_HPP
#define UT_IPC_LISTENERFCATORY_UT_MOCKS_MOCKLISTENERIMPL_HPP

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

class MockListenerImpl
{
public:
    static MockListenerImpl* mPtr;

    MockListenerImpl()
    {
        mPtr = this;

        ON_CALL(*this, Init).WillByDefault(Return(true));
    }

    ~MockListenerImpl()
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
