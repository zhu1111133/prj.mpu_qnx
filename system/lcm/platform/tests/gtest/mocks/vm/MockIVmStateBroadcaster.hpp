#ifndef TESTS_GTEST_MOCKS_VM_MOCK_IVM_STATE_BROADCASTER_HPP
#define TESTS_GTEST_MOCKS_VM_MOCK_IVM_STATE_BROADCASTER_HPP

#include <gmock/gmock.h>
#include "IVmStateBroadcaster.hpp"

namespace stm
{
namespace vm
{
class MockIVmStateBroadcaster : public IVmStateBroadcaster
{
public:
    MOCK_METHOD(void, Broadcast, (ara::sm::VMStateType state), (override));
};

}
}
#endif // TESTS_GTEST_MOCKS_VM_MOCK_IVM_STATE_BROADCASTER_HPP

