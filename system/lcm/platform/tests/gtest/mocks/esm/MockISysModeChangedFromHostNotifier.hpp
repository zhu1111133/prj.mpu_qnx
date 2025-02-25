#ifndef TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP
#define TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP

#include <gmock/gmock.h>
#include "IEcuModeUpdateReceiver.hpp"

namespace stm
{
namespace ecu
{
class MockIEcuModeUpdateReceiver : public ISysModeChangedFromHostNotifier
{
public:
    MOCK_METHOD(void, EcuModesUpdated, (), (override));
};
}
}
#endif // TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_UPDATE_RECEIVER_HPP

