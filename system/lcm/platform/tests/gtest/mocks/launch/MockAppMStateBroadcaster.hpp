#ifndef TESTS_GTEST_MOCKS_LAUNCH_MOCK_APPM_STATE_BROADCASTER_HPP
#define TESTS_GTEST_MOCKS_LAUNCH_MOCK_APPM_STATE_BROADCASTER_HPP
#include <gmock/gmock.h>
#include "launch/IAppMStateBroadcaster.hpp"

namespace stm
{
namespace launch
{
class MockAppMStateBroadcaster : public IAppMStateBroadcaster
{
public:
    MOCK_METHOD(void, Broadcast, (ara::sm::AppMStateType state), (override));
};

}  // namespace launch
}  // namespace stm


#endif // TESTS_GTEST_MOCKS_LAUNCH_MOCK_APPM_STATE_BROADCASTER_HPP
