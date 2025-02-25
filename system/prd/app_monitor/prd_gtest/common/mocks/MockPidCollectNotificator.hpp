#ifndef _MOCK_PID_COLLECT_NOTIFICATOR_HPP
#define _MOCK_PID_COLLECT_NOTIFICATOR_HPP

#include "gmock/gmock.h"
#include "get_pid/IPidCollector.hpp"

namespace prd
{
namespace testing
{

class MockPidCollectNotificator : public IPidCollectNotificator
{
public:
    MOCK_METHOD(void, first_collect_done, (), (override));
    MOCK_METHOD(void, collect_done, (), (override));
};

}
}

#endif
