#ifndef MOCK_INCLUDE_PM_IPOWER_MANAGER_SHUTDOWN_TRIGGER_HPP
#define MOCK_INCLUDE_PM_IPOWER_MANAGER_SHUTDOWN_TRIGGER_HPP

#include <map>
#include <sstream>

#include <gmock/gmock.h>
#include "pm/IShutdownTrigger.hpp"

namespace stm
{
namespace pm
{


class MockIShutdownTrigger : public IShutdownTrigger
{
public:
    MOCK_METHOD(void ,MachineShutdownNotified,(EPmShutdownType f_requestType),(override));
};

}  // namespace pm
}  // namespace stm
#endif
