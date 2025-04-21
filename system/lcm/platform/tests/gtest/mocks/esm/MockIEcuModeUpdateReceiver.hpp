#ifndef TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP
#define TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP

#include <gmock/gmock.h>

namespace stm
{
namespace ecu
{
class MockIEcuModeUpdateReceiver : public IEcuModeUpdateReceiver
{
public:
    MOCK_METHOD(void, sysModeUpdated, (), (override));
};
}
}
#endif // TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP

