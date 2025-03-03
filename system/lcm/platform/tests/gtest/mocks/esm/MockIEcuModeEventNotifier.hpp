#ifndef TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_EVENT_NOTIFIER_HPP
#define TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_EVENT_NOTIFIER_HPP

#include <gmock/gmock.h>
#include "esm/IEcuModeEventNotifier.hpp"

namespace stm
{
namespace ecu
{
class MockIEcuModeEventNotifier : public IEcuModeEventNotifier {
public:
    MOCK_METHOD(void, SyncResult, (bool result, stm::ecu::SysModeType sys_mode), (override));
    MOCK_METHOD(void, SysModeChanged, (stm::ecu::SysModeType sys_mode), (override));
};

}
}
#endif // TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_EVENT_NOTIFIER_HPP

