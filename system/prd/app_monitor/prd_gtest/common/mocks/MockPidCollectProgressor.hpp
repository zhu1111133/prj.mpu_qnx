#ifndef _MOCK_PID_COLLECT_PROGRESSOR_HPP
#define _MOCK_PID_COLLECT_PROGRESSOR_HPP

#include "gmock/gmock.h"
#include "sm/IPidCollectProgressor.hpp"

namespace prd
{
namespace testing
{
class MockPidCollectProgressor : public IPidCollectProgressor
{
public:
    MOCK_METHOD(void, collect_data, (AppInstId app_id, pid_t pid), (override));
};

}
}

#endif
