#ifndef MOCK_PM_MOCK_IPROCESS_INTEGRITY_NOTIFIER_HPP
#define MOCK_PM_MOCK_IPROCESS_INTEGRITY_NOTIFIER_HPP

#include <gmock/gmock.h>
#include "pm/IProcessIntegrityNotifier.hpp"

namespace stm
{
namespace pm
{

class MockIProcessIntegrityNotifier : public IProcessIntegrityNotifier
{
public:
    MOCK_METHOD(void, NotifyProcessIntegrity, (uint8_t state), (override));
};

}  // namespace pm
}  // namespace stm
#endif /* MOCK_PM_MOCK_IPROCESS_INTEGRITY_NOTIFIER_HPP */
