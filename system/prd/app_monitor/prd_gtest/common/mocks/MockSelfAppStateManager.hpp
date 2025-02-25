#ifndef _MOCK_SELF_APP_STATE_MANAGER_HPP
#define _MOCK_SELF_APP_STATE_MANAGER_HPP

#include "gmock/gmock.h"
#include "sm/ISelfTerminatedHandler.hpp"

namespace prd
{
namespace testing
{
class MockSelfAppStateManager : public ISelfAppStateManager {
public:
  MOCK_METHOD(void, set_pid_2_execinfo, (AppInstId app_id, pid_t pid), (override));
  MOCK_METHOD(void, report_self_running, (AppInstId app_id, pid_t pid), (override));
};
}
}

#endif
