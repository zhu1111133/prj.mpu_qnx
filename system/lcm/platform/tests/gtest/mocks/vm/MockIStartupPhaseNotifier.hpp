#ifndef TESTS_GTEST_MOCKS_VM_MOCK_ISTARTUP_PHASE_NOTIFIER_HPP
#define TESTS_GTEST_MOCKS_VM_MOCK_ISTARTUP_PHASE_NOTIFIER_HPP

#include <gmock/gmock.h>
#include "IStartupPhaseNotifier.hpp"

namespace stm
{
namespace vm
{
class MockIStartupPhaseNotifier : public IStartupPhaseNotifier
{
public:
    MOCK_METHOD(void, InitDone, (), (override));
};

}
}
#endif // TESTS_GTEST_MOCKS_VM_MOCK_ISTARTUP_PHASE_NOTIFIER_HPP

