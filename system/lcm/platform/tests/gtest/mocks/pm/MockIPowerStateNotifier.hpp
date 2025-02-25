#ifndef TESTS_GTEST_MOCKS_PM_MOCK_IPS_NOTIFIER_HPP
#define TESTS_GTEST_MOCKS_PM_MOCK_IPS_NOTIFIER_HPP

#include <gmock/gmock.h>
#include "pm/IPowerStateObserver.hpp"

namespace stm
{
namespace pm
{

class MockIPowerStateNotifier : public IPowerStateObserver
{
public:
    MOCK_METHOD(void, PowerStateNotify, (StateNotifyType state_notify_type), (override));
};


}
}

#endif // TESTS_GTEST_MOCKS_PM_MOCK_IERROR_REPORTER_HPP
