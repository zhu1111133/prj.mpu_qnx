#ifndef MOCKS_PM_MOCK_IAPP_INIT_DONE_NOtiFIER_HPP
#define MOCKS_PM_MOCK_IAPP_INIT_DONE_NOtiFIER_HPP

#include <gmock/gmock.h>
#include "pm/IAppInitDoneNotifier.hpp"

namespace stm
{
namespace pm
{

class MockIAppInitDoneNotifier : public IAppInitDoneNotifier
{
public:
    MOCK_METHOD(void, AppInitPhaseFinished, (ecu::SysModeType sys_mode), (override));
};
}
}

#endif // MOCKS_PM_MOCK_IAPP_INIT_DONE_NOtiFIER_HPP

